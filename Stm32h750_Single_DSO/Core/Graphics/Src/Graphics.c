#include "Graphics.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "stm32h7xx_hal.h"
#include "string.h"
#include "stdio.h"
#include "cmsis_os2.h"
//----------------------------------------------------------------------------------------------------------//
#define GRAPHICS_LEFT(parent, child)										0
#define GRAPHICS_CENTER(parent, child)										((parent - child) / 2)
#define GRAPHICS_RIGHT(parent, child)										(parent - child)
//----------------------------------------------------------------------------------------------------------//
static void Dma2dTransferCompleteCallback(DMA2D_HandleTypeDef *ptr);
static void GraphicsSleepTask();
static void GraphicsSetDma2dModeBlendBg(GraphicsDma2dClutMode mode);
static void GraphicsSetDma2dModeFill();
static uint32_t GraphicsConvertRgb565(uint32_t color);
static void GraphicsSetDma2dOutputSwapByte(GraphicsDma2dOutputSwapByte state);
//----------------------------------------------------------------------------------------------------------//
__attribute__((section(".dma_buffer")))
uint8_t graphicsBuffer[GRAPHICS_BUFFER_SIZE];
static DMA2D_HandleTypeDef *graphicsDma2d;
static StaticSemaphore_t semaphoreBuffer;
static SemaphoreHandle_t graphicsSemaphore;

static uint32_t indexAlloc;
static void (*setAreaCallback) (uint16_t columnStart, uint16_t columnEnd, uint16_t rowStart, uint16_t rowEnd);
static uint8_t* (*getPointerMemoryCallback) (uint32_t preferredSize, uint32_t fallbackSize, uint32_t *index, uint32_t *size);
static void (*transferCallback) (uint8_t *data, uint32_t dataSize, uint32_t index, uint32_t transferCount);
//----------------------------------------------------------------------------------------------------------//

/**
 * @brief Registers the display area configuration callback.
 *
 * @param callback Pointer to the display area configuration callback.
 */
void GraphicsSetAreaCallback(void (*callback)(uint16_t columnStart, uint16_t columnEnd, uint16_t rowStart, uint16_t rowEnd)){
    setAreaCallback = callback;
}

/**
 * @brief Registers the memory allocation callback.
 *
 * @param callback Pointer to the memory allocation callback.
 */
void GraphicsSetMemoryAllocCallback(uint8_t *(*callback)(uint32_t preferredSize, uint32_t fallbackSize, uint32_t *index, uint32_t *size)){
    getPointerMemoryCallback = callback;
}

/**
 * @brief Registers the data transfer callback.
 *
 * @param callback Pointer to the data transfer callback.
 */
void GraphicsSetTransferCallback(void (*callback)(uint8_t *data, uint32_t dataSize, uint32_t index, uint32_t transferCount)){
    transferCallback = callback;
}

/**
 * @brief Requests the display area configuration through the registered callback.
 *
 * @param columnStart Starting column of the display area.
 * @param columnEnd Ending column of the display area.
 * @param rowStart Starting row of the display area.
 * @param rowEnd Ending row of the display area.
 */

void GraphicsSetAreaRequest(uint16_t columnStart, uint16_t columnEnd, uint16_t rowStart, uint16_t rowEnd){
	setAreaCallback(columnStart, columnEnd, rowStart, rowEnd);
}

/**
 * @brief Gets a memory buffer through the registered allocation callback.
 *
 * @param data Pointer to the allocated memory buffer.
 * @param preferredSize Preferred buffer size in bytes.
 * @param fallbackSize Fallback buffer size in bytes.
 *
 * @return Actual allocated buffer size in bytes.
 */

uint32_t GraphicsGetPointerMemory(uint8_t **data, uint32_t preferredSize, uint32_t fallbackSize){
	uint32_t size;
	*data = getPointerMemoryCallback(preferredSize, fallbackSize, &indexAlloc, &size);
	return size;
}

/**
 * @brief Transfers data to the display through the registered callback.
 *
 * @param data Pointer to the data buffer.
 * @param dataSize Size of the data to transfer in bytes.
 * @param transferCount Number of transfer operations.
 */

void GraphicsTransfer(uint8_t *data, uint32_t dataSize, uint32_t transferCount){
	transferCallback(data, dataSize, indexAlloc, transferCount);
}

/**
 * @brief Sets the DMA2D output offset in pixels.
 */

void GraphicsDma2dSetOffsetPixel(uint32_t size){
	CLEAR_BIT(graphicsDma2d->Instance->CR, DMA2D_CR_LOM);
	MODIFY_REG(graphicsDma2d->Instance->OOR, DMA2D_OOR_LO, size);
}

/**
 * @brief Enables or disables byte swapping for DMA2D output.
 *
 * @param state Output byte swap configuration.
 */

static void GraphicsSetDma2dOutputSwapByte(GraphicsDma2dOutputSwapByte state){
    if(state == GRAPHICS_DMA2D_OUTPUT_SWAP_BYTE_ENABLE)
        SET_BIT(graphicsDma2d->Instance->OPFCCR, DMA2D_OPFCCR_SB);
    else
        CLEAR_BIT(graphicsDma2d->Instance->OPFCCR, DMA2D_OPFCCR_SB);
}

/**
 * @brief Calculates the power of a base raised to an exponent.
 */

uint32_t GraphicsMathPow(uint32_t base, uint32_t exponent){
    uint32_t result = 1U;
    for(uint32_t i = 0; i < exponent; i++)
        result *= base;
    return result;
}

/**
 * @brief Converts RGB888 color to RGB565 format and swaps the output bytes.
 */

static uint32_t GraphicsConvertRgb565(uint32_t color){
	uint32_t red = color & GRAPHICS_RGB888_RED;
	uint32_t green = color & GRAPHICS_RGB888_GREEN;
	uint32_t blue = color & GRAPHICS_RGB888_BLUE;
    uint16_t rgb565 = GRAPHICS_CONVERT_COLOR(red, green, blue);
	return GRAPHICS_SWAP_BYTE(rgb565);
}

/**
 * @brief Starts DMA2D color fill mode for the specified output area.
 */

void GraphicsDma2dFillModeStart(uint16_t height, uint16_t width, uint8_t *address, uint32_t color){
	  MODIFY_REG(graphicsDma2d->Instance->NLR, (DMA2D_NLR_NL | DMA2D_NLR_PL), (height | (width << DMA2D_NLR_PL_Pos)));
	  WRITE_REG(graphicsDma2d->Instance->OMAR, (uint32_t) address);
	  WRITE_REG(
		  graphicsDma2d->Instance->OCOLR,
		  GraphicsConvertRgb565(color)
	  );
	__HAL_DMA2D_ENABLE_IT(graphicsDma2d, DMA2D_IT_TC | DMA2D_IT_TE | DMA2D_IT_CE);
	__HAL_DMA2D_ENABLE(graphicsDma2d);
	GraphicsSleepTask();
}

/**
 * @brief Loads color entries into the DMA2D background CLUT.
 */

void GraphicsSetManualClutBg(uint32_t *color, uint32_t size){
    volatile uint32_t *clut = (volatile uint32_t *)graphicsDma2d->Instance->BGCLUT;
    for (uint32_t i = 0; i < size; i++){
        clut[i] = color[i];
    }
}

/**
 * @brief Configures the DMA2D operating mode.
 *
 * @param mode DMA2D mode selection.
 */

void GraphicsSetMode(GraphicsDma2dMode mode){
	switch(mode){
		case GRAPHICS_DMA2D_MODE_FILL_COLOR:
			GraphicsSetDma2dModeFill();
			break;
		case GRAPHICS_DMA2D_MODE_BLEND_BG:
			GraphicsSetDma2dModeBlendBg(GRAPHICS_DMA2D_NOT_USING_CLUT);
			break;
		case GRAPHICS_DMA2D_MODE_BLEND_CLUT_BG:
			GraphicsSetDma2dModeBlendBg(GRAPHICS_DMA2D_USING_CLUT);
			break;
		default:
			break;
	}
}

/**
 * @brief Draws a filled rectangle with the specified color.
 *
 * @param x X-coordinate of the rectangle.
 * @param y Y-coordinate of the rectangle.
 * @param width Rectangle width in pixels.
 * @param height Rectangle height in pixels.
 * @param color Rectangle fill color.
 */

void GraphicsDrawRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color){
	if(width == 0 || height == 0)
		return;
	GraphicsSetMode(GRAPHICS_DMA2D_MODE_FILL_COLOR);
	GraphicsSetAreaRequest(
		x,
		x + width,
		y,
		y + height
	);
	uint32_t prefecrredSize = GRAPHICS_GET_PIXEL_BYTE(GRAPHICS_GET_PIXEL(width, height));
	uint32_t fallbackSize = GRAPHICS_GET_MAX(width, height) * GRAPHICS_PIXEL_PER_BYTE;
	uint8_t *data = NULL;
	uint32_t size = GraphicsGetPointerMemory(&data, prefecrredSize, fallbackSize);
	GraphicsDma2dFillModeStart(GRAPHICS_ONE_PIXEL, size / GRAPHICS_PIXEL_PER_BYTE, data, color);
	uint32_t transferCount = prefecrredSize / size;
	GraphicsTransfer(data, size, transferCount);
}

/**
 * @brief Configures DMA2D in register-to-memory (R2M) fill mode.
 *
 * @note Sets the output color format to RGB565 and disables byte swapping.
 */

static void GraphicsSetDma2dModeFill(){
	graphicsDma2d->Init.Mode = DMA2D_R2M;
	GraphicsSetDma2dOutputSwapByte(GRAPHICS_DMA2D_OUTPUT_SWAP_BYTE_DISABLE);
	MODIFY_REG(graphicsDma2d->Instance->CR, DMA2D_CR_MODE, DMA2D_R2M);
	graphicsDma2d->Init.ColorMode = DMA2D_OUTPUT_RGB565;
	MODIFY_REG(graphicsDma2d->Instance->OPFCCR, DMA2D_OPFCCR_CM, DMA2D_OUTPUT_RGB565);
	graphicsDma2d->Init.LineOffsetMode = 0;
	MODIFY_REG(graphicsDma2d->Instance->OOR, DMA2D_OOR_LO, 0);
}

/**
 * @brief Configures DMA2D in blending mode with background.
 *
 * @param mode Foreground CLUT configuration mode.
 *
 * @note Sets the output color format to RGB565 and enables byte swapping.
 */

static void GraphicsSetDma2dModeBlendBg(GraphicsDma2dClutMode mode){
	graphicsDma2d->Init.Mode = DMA2D_M2M_BLEND_BG;
	GraphicsSetDma2dOutputSwapByte(GRAPHICS_DMA2D_OUTPUT_SWAP_BYTE_ENABLE);
	MODIFY_REG(graphicsDma2d->Instance->CR, DMA2D_CR_MODE, DMA2D_M2M_BLEND_BG);
	MODIFY_REG(graphicsDma2d->Instance->OPFCCR, DMA2D_OPFCCR_CM, DMA2D_OUTPUT_RGB565);
	MODIFY_REG(graphicsDma2d->Instance->FGPFCCR, DMA2D_FGPFCCR_CM | DMA2D_FGPFCCR_AM, mode | DMA2D_NO_MODIF_ALPHA);
	MODIFY_REG(graphicsDma2d->Instance->FGOR, DMA2D_FGOR_LO, 0);
}

/**
 * @brief Calculates the child position based on the specified alignment.
 *
 * @param alignment Alignment configuration.
 * @param columnParent Parent width in pixels.
 * @param rowParent Parent height in pixels.
 * @param columnChild Child width in pixels.
 * @param rowChild Child height in pixels.
 * @param xSet Horizontal offset.
 * @param ySet Vertical offset.
 * @param xDisplay Pointer to the calculated X-coordinate.
 * @param yDisplay Pointer to the calculated Y-coordinate.
 */

void GraphicsSetAlignment(GraphicsAlignment alignment, uint16_t columnParent, uint16_t rowParent, uint16_t columnChild, uint16_t rowChild, uint16_t xSet, uint16_t ySet, uint16_t *xDisplay, uint16_t *yDisplay){
	uint16_t x, y;
	switch (alignment) {
		case GRAPHICS_ALIGNMENT_TOP_LEFT:
			x = GRAPHICS_LEFT(columnParent, columnChild);
			y = GRAPHICS_LEFT(rowParent, rowChild);
			break;
		case GRAPHICS_ALIGNMENT_TOP_CENTER:
			x = GRAPHICS_CENTER(columnParent, columnChild);
			y = GRAPHICS_LEFT(rowParent, rowChild);
			break;
		case GRAPHICS_ALIGNMENT_TOP_RIGHT:
			x = GRAPHICS_RIGHT(columnParent, columnChild);
			y = GRAPHICS_LEFT(rowParent, rowChild);
			break;
		case GRAPHICS_ALIGNMENT_MIDDLE_LEFT:
			x = GRAPHICS_LEFT(columnParent, columnChild);
			y = GRAPHICS_CENTER(rowParent, rowChild);
			break;
		case GRAPHICS_ALIGNMENT_CENTER:
			x = GRAPHICS_CENTER(columnParent, columnChild);
			y = GRAPHICS_CENTER(rowParent, rowChild);
			break;
		case GRAPHICS_ALIGNMENT_MIDDLE_RIGHT:
			x = GRAPHICS_RIGHT(columnParent, columnChild);
			y = GRAPHICS_CENTER(rowParent, rowChild);
			break;
		case GRAPHICS_ALIGNMENT_BOTTOM_LEFT:
			x = GRAPHICS_LEFT(columnParent, columnChild);
			y = GRAPHICS_RIGHT(rowParent, rowChild);
			break;
		case GRAPHICS_ALIGNMENT_BOTTOM_CENTER:
			x = GRAPHICS_CENTER(columnParent, columnChild);
			y = GRAPHICS_RIGHT(rowParent, rowChild);
			break;
		case GRAPHICS_ALIGNMENT_BOTTOM_RIGHT:
			x = GRAPHICS_RIGHT(columnParent, columnChild);
			y = GRAPHICS_RIGHT(rowParent, rowChild);
			break;
		default:
			x = 0;
			y = 0;
			break;
	}
	*xDisplay = x + xSet;
	*yDisplay = y + ySet;
}

/**
 * @brief Converts a bitmask into pixel data using foreground and background colors.
 *
 * @param foreground Foreground color.
 * @param background Background color.
 * @param bitMask Pointer to the input bitmask buffer.
 * @param destination Pointer to the output pixel buffer.
 * @param width Number of pixels per row.
 * @param height Number of rows.
 */

void GraphicsConvertColors(uint32_t foreground, uint32_t background, uint8_t *bitMask, uint8_t *destination, uint32_t width, uint32_t height){
	WRITE_REG(graphicsDma2d->Instance->FGCOLR, foreground);
	WRITE_REG(graphicsDma2d->Instance->BGCOLR, background);
	MODIFY_REG(graphicsDma2d->Instance->NLR, (DMA2D_NLR_NL | DMA2D_NLR_PL), (height | (width << DMA2D_NLR_PL_Pos)));
	WRITE_REG(graphicsDma2d->Instance->OMAR, (uint32_t) destination);
	WRITE_REG(graphicsDma2d->Instance->FGMAR, (uint32_t) bitMask);
	__HAL_DMA2D_ENABLE_IT(graphicsDma2d, DMA2D_IT_TC | DMA2D_IT_TE | DMA2D_IT_CE);
	__HAL_DMA2D_ENABLE(graphicsDma2d);
	GraphicsSleepTask();
}

/**
 * @brief Initializes the graphics module with the DMA2D handle and semaphore.
 *
 * @param dma2d Pointer to the DMA2D handle.
 */

void GraphicsInit(DMA2D_HandleTypeDef *dma2d){
	graphicsDma2d = dma2d;
	graphicsSemaphore = xSemaphoreCreateBinaryStatic(&semaphoreBuffer);
	graphicsDma2d->XferCpltCallback = Dma2dTransferCompleteCallback;
}

/**
 * @brief Handles the DMA2D transfer complete interrupt and notifies the waiting task.
 *
 * @param ptr Pointer to the DMA2D handle that triggered the callback.
 */

static void Dma2dTransferCompleteCallback(DMA2D_HandleTypeDef *ptr){
	if(graphicsDma2d == ptr){
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
		xSemaphoreGiveFromISR(graphicsSemaphore, &xHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}
}

/**
 * @brief Blocks the calling task until the DMA2D transfer is complete.
 */

static void GraphicsSleepTask(){
	xSemaphoreTake(graphicsSemaphore, portMAX_DELAY);
}

