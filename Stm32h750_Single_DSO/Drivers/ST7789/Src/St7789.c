#include "St7789.h"
#include "cmsis_os2.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdlib.h>
#include "semphr.h"

//-----------------------------------------------------------------------------------------------------//
static St7789Config config;
static StaticSemaphore_t semaphoreBuffer;
static SemaphoreHandle_t semaphore;
//-----------------------------------------------------------------------------------------------------//
static void St7789SetAddress(uint8_t cmd, uint16_t start, uint16_t end);
static HAL_StatusTypeDef St7789WriteCommand(uint8_t command);
//-----------------------------------------------------------------------------------------------------//

/**
 * @brief Sets the start and end addresses for the specified display axis.
 *
 * @param cmd ST7789 address command (column or row).
 * @param start Starting address.
 * @param end Ending address.
 *
 * @note Address parameters are transmitted in big-endian byte order.
 */

static void St7789SetAddress(uint8_t cmd, uint16_t start, uint16_t end){
	const uint8_t mask = 0xFF;
	const uint8_t shift = 0x08;

	uint8_t parameter[] = {
		ST7789_GET_FIELD(start, shift, mask),
		ST7789_GET_FIELD(start, 0, mask),
		ST7789_GET_FIELD(end, shift, mask),
		ST7789_GET_FIELD(end, 0, mask)
	};
	St7789WriteCommand(cmd);
	#if (ST7789_D_CACHE_MODE == ST7789_USING_D_CACHE)
		HAL_SPI_Transmit(config.spi, parameter, 4, portMAX_DELAY);
	#else
		SCB_CleanInvalidateDCache_by_Addr((uint32_t*) parameter, sizeof(parameter));
		St7789WriteData(parameter, sizeof(parameter));
	#endif
}

/**
 * @brief Transmits a command to the ST7789 controller via SPI.
 *
 * @param command Command byte to transmit.
 *
 * @return HAL status of the SPI transmission.
 */

static HAL_StatusTypeDef St7789WriteCommand(uint8_t command){
	ST7789_PIN_LOW(config.dc);
	HAL_StatusTypeDef result = HAL_SPI_Transmit(config.spi, &command, sizeof(uint8_t), portMAX_DELAY);
	ST7789_PIN_HIGH(config.dc);
	return result;
}

/**
 * @brief Transmits data to the ST7789 controller using SPI DMA.
 *
 * @param data Pointer to the data buffer.
 * @param size Number of bytes to transmit.
 *
 * @return HAL status of the SPI DMA transmission.
 *
 * @note Blocks the calling task until the DMA transfer is complete.
 */

HAL_StatusTypeDef St7789WriteData(uint8_t *data, uint32_t size){
	HAL_StatusTypeDef result = HAL_SPI_Transmit_DMA(config.spi, data, size);
    if (result != HAL_OK){
        return result;
    }
    xSemaphoreTake(semaphore, portMAX_DELAY);
	return result;
}

/**
 * @brief Handles the SPI transmission complete interrupt and notifies the waiting task.
 *
 * @param hspi Pointer to the SPI handle that triggered the callback.
 *
 * @note Releases the semaphore to unblock the task waiting for DMA completion.
 */

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi){
	if(hspi == config.spi){
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
		xSemaphoreGiveFromISR(semaphore, &xHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}
}

/**
 * @brief Resets the ST7789 controller using the hardware reset pin.
 */

void St7789RstHardware(){
	ST7789_PIN_LOW(config.rst);
	HAL_Delay(ST7789_RST_HARDWARE_TIME);
	ST7789_PIN_HIGH(config.rst);
	HAL_Delay(ST7789_RST_HARDWARE_TIME);
}

/**
 * @brief Resets the ST7789 controller using the software reset command.
 */

void St7789RstSoftware(){
	St7789WriteCommand(ST7789_CMD_SWRESET);
	HAL_Delay(ST7789_RST_SOFTWARE_TIME);
}

/**
 * @brief Configures the ST7789 interface pixel format.
 *
 * @param control Color format for the control interface.
 * @param rgb Color format for the RGB interface.
 *
 * @note Combines both color format settings into the COLMOD register.
 */

void St7789SetInterfacePixelFormat(St7789ControlInterfaceColorFormat control, St7789RgbInterfaceColorFormat rgb){
	uint8_t parameter = 0;
	parameter |= ST7789_FIELD(control, ST7789_CONTROL_INTERFACE_COLOR_FORMAT_S, ST7789_CONTROL_INTERFACE_COLOR_FORMAT_M);
	parameter |= ST7789_FIELD(rgb, ST7789_RGB_INTERFACE_COLOR_FORMAT_S, ST7789_RGB_INTERFACE_COLOR_FORMAT_M);
	St7789WriteCommand(ST7789_CMD_COLMOD);
	#if (ST7789_D_CACHE_MODE == ST7789_USING_D_CACHE)
		HAL_SPI_Transmit(config.spi, &parameter, 1, portMAX_DELAY);
	#else
		SCB_CleanInvalidateDCache_by_Addr((uint32_t*) &parameter, 1);
		St7789WriteData(&parameter, 1);
	#endif
}

/**
 * @brief Enables or disables the ST7789 sleep mode.
 *
 * @param mode Sleep mode selection (sleep in or sleep out).
 *
 * @note Waits for the specified delay after sending the sleep command.
 */

void St7789SetSleepMode(St7789SleepMode mode){
	switch(mode){
		case ST7789_SLEEP_MODE_IN:
			St7789WriteCommand(ST7789_CMD_SLPIN);
			break;
		case ST7789_SLEEP_MODE_OUT:
			St7789WriteCommand(ST7789_CMD_SLPOUT);
			break;
	}
	HAL_Delay(ST7789_SLEEP_MODE_DELAY_TIME);
}

/**
 * @brief Initializes the ST7789 display controller.
 *
 * @param _config Pointer to the ST7789 configuration structure.
 *
 * @note Creates the SPI DMA synchronization semaphore and applies
 *       the display configuration.
 * @note Performs hardware reset and configures the pixel format,
 *       sleep mode, memory access control, and display operation mode.
 */

void St7789Init(St7789Config *_config){
	semaphore = xSemaphoreCreateBinaryStatic(&semaphoreBuffer);

	config = *_config;

	St7789RstHardware();

	St7789SetInterfacePixelFormat(config.format, RGB_INTERFACE_262K);

	St7789WriteCommand(ST7789_CMD_INVOFF);

	St7789SetSleepMode(ST7789_SLEEP_MODE_OUT);

	St7789SetMemoryDataAccessControl();

	St7789WriteCommand(ST7789_CMD_NORON);

	St7789WriteCommand(St7789_CMD_DISON);
}

/**
 * @brief Configures the ST7789 memory data access control and display orientation.
 *
 * @note Adjusts the display dimensions according to the configured rotation.
 * @note Sets the memory access control register (MADCTL).
 */

void St7789SetMemoryDataAccessControl(){
	// color format: RGB
	// refresh: top -> bot, left -> right
	uint16_t pixel;
	switch (config.rotate) {
		case ST7789_DISPLAY_NORMAL:
		case ST7789_DISPLAY_INVERTED:
			break;
		case ST7789_DISPLAY_RIGHT:
		case ST7789_DISPLAY_LEFT:
			pixel = config.size.row;
			config.size.row = config.size.column;
			config.size.column = pixel;
			break;
	}
	St7789WriteCommand(ST7789_CMD_MADCPL);
	#if (ST7789_D_CACHE_MODE == ST7789_USING_D_CACHE)
		HAL_SPI_Transmit(config.spi, &config.rotate, 1, portMAX_DELAY);
	#else
		SCB_CleanInvalidateDCache_by_Addr((uint32_t*) &config.rotate, 1);
		St7789WriteData(&config.rotate, 1);
	#endif
}

/**
 * @brief Sets the column address range for the ST7789 display.
 *
 * @param start Starting column address.
 * @param end Ending column address (exclusive).
 */

void St7789SetColumnAddress(uint16_t start, uint16_t end){
	St7789SetAddress(ST7789_CMD_CASET, start, end - ST7789_PIXEL);
}


/**
 * @brief Sets the row address range for the ST7789 display.
 *
 * @param start Starting row address.
 * @param end Ending row address (exclusive).
 */

void St7789SetRowAddress(uint16_t start, uint16_t end){
	St7789SetAddress(ST7789_CMD_RASET, start, end - ST7789_PIXEL);
}

/**
 * @brief Starts transferring pixel data to the ST7789 display memory.
 *
 * @note Sends the RAMWR command to the display controller.
 */

void St7789RequestStartTransferData(){
	St7789WriteCommand(ST7789_CMD_RAMWR);
}

/**
 * @brief Converts RGB color components into 18-bit color format.
 *
 * @param ptr Pointer to the destination buffer.
 * @param rgb Pointer to the source RGB color structure.
 * @param shift Pointer to the bit shift value applied to each color component.
 *
 * @note Each 8-bit RGB component is converted to 6-bit color depth.
 */

void St7789ConvertFor18bit(uint8_t *ptr, St7789RgbColor *rgb, const uint8_t *shift){
	for(St7789ColorDeffault i = 0; i < ST7789_COLOR_DEFFAULT_SIZE_BYTE; i++){
		uint8_t color = ST7789_CONVERT_8BIT_TO_NBIT(ST7789_6_BIT_COLOR, rgb->color[i]) << *shift;
		*(ptr + i) = color;
	}
}

/**
 * @brief Converts RGB color components into 16-bit RGB565 format.
 *
 * @param ptr Pointer to the destination buffer.
 * @param rgb Pointer to the source RGB color structure.
 *
 * @note Converts the 8-bit RGB components into 5-bit red, 6-bit green,
 *       and 5-bit blue components, then packs them into two bytes.
 */

void St7789ConvertFor16bit(uint8_t *ptr, St7789RgbColor *rgb){
	uint8_t greenAfterConvert = ST7789_CONVERT_8BIT_TO_NBIT(ST7789_6_BIT_COLOR, rgb->color[ST7789_GREEN_COLOR_DEFFAULT]);
	*(ptr) = ST7789_CONVERT_8BIT_TO_NBIT(ST7789_5_BIT_COLOR, rgb->color[ST7789_RED_COLOR_DEFFAULT]) << ST7789_RGB_COLOR_MODE_16_BIT_RED_SHIFT |
			ST7789_GET_FIELD(greenAfterConvert, ST7789_RGB_COLOR_MODE_16_BIT_GREEN_SHIFT_PART_HIGH, ST7789_RGB_COLOR_MODE_16_BIT_GREEN_MASK_PART_HIGH);
	*(ptr + 1) = ST7789_CONVERT_8BIT_TO_NBIT(ST7789_5_BIT_COLOR, rgb->color[ST7789_BLUE_COLOR_DEFFAULT]) << ST7789_RGB_COLOR_MODE_16_BIT_BLUE_SHIFT |
			(ST7789_GET_FIELD(greenAfterConvert, ST7789_RGB_COLOR_MODE_16_BIT_GREEN_SHIFT_PART_LOW, ST7789_RGB_COLOR_MODE_16_BIT_GREEN_MASK_PART_HIGH) << ST7789_RGB_COLOR_MODE_16_BIT_GREEN_SHIFT_BYTE_LOW);
}




