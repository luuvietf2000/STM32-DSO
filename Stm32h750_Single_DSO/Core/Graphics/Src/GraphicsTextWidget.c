#include "GraphicsTextWidget.h"
#include "AsciiDeffaultFont.h"
#include "string.h"
#include "GraphicsRectangleWidget.h"
//----------------------------------------------------------------------------------------------------------//
#define GRAPHICS_TEXT_CALCULATO_POSITIVE_DIFFERENCE(one, two)											(one > two ? one - two : 0)
//----------------------------------------------------------------------------------------------------------//
static void CalculatorTextDisplaySize(GraphicsTextWidget *text, uint16_t length, uint16_t *columnDisplay, uint16_t *rowDisplay);
static void ConvertBitMask8bit(uint8_t *data, char* content, GraphicsTextWidget *text, uint16_t rowCurrent, uint16_t columnDisplay, uint16_t rowDisplay);
static void GraphicsRenderTextContent(GraphicsTextWidget *text, char *content, uint32_t bgColor, uint16_t xDisplay, uint16_t yDisplay, uint16_t columnDisplay, uint16_t rowDisplay);
static void GraphicsCalculateTextDisplayPosition(GraphicsTextWidget *text, uint16_t length, uint16_t *xDisplay, uint16_t *yDisplay, uint16_t *columnDisplay, uint16_t *rowDisplay);
//----------------------------------------------------------------------------------------------------------//

/**
 * @brief Draws the text widget content.
 *
 * @param text Pointer to the text widget configuration.
 *
 * @note If the content buffer is located in RAM, the text length is
 *       limited by the configured buffer size.
 * @note If the content pointer is NULL, the function returns without drawing.
 */

void GraphicsDrawTextWidget(GraphicsTextWidget *text){
	uint16_t xDisplay, yDisplay;
	uint16_t columnDisplay, rowDisplay;
	if(text->content == NULL)
		return;
	uint16_t length = strlen(text->content);
	if(text->bufferSide == GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM)
		length = GRAPHICS_GET_MIN(length, text->bufferSize);
	GraphicsCalculateTextDisplayPosition(
		text,
		length,
		&xDisplay,
		&yDisplay,
		&columnDisplay,
		&rowDisplay
	);
	GraphicsRenderTextContent(
		text,
		text->content,
		text->background,
		xDisplay,
		yDisplay,
		columnDisplay,
		rowDisplay
	);
}

/**
 * @brief Calculates the text display position and visible dimensions.
 *
 * @param text Pointer to the text widget configuration.
 * @param length Length of the text content.
 * @param xDisplay Pointer to the calculated X display position.
 * @param yDisplay Pointer to the calculated Y display position.
 * @param columnDisplay Pointer to the calculated display column count.
 * @param rowDisplay Pointer to the calculated display row count.
 *
 * @note The display dimensions are calculated based on the text length
 *       and widget dimensions.
 * @note The display position is adjusted according to the configured alignment.
 */

static void GraphicsCalculateTextDisplayPosition(GraphicsTextWidget *text, uint16_t length, uint16_t *xDisplay, uint16_t *yDisplay, uint16_t *columnDisplay, uint16_t *rowDisplay){
    CalculatorTextDisplaySize(text, length, columnDisplay, rowDisplay);
    GraphicsSetAlignment(
    	text->alignment,
		text->width,
		text->height,
        *columnDisplay,
		*rowDisplay,
		text->x,
		text->y,
		xDisplay,
		yDisplay
	);
}

/**
 * @brief Renders text content block by block into the RAM buffer.
 *
 * @param text Pointer to the text widget configuration.
 * @param content Pointer to the text content buffer.
 * @param bgColor Background color of the text.
 * @param xDisplay X-coordinate of the display area.
 * @param yDisplay Y-coordinate of the display area.
 * @param columnDisplay Width of the display area in pixels.
 * @param rowDisplay Height of the display area in pixels.
 *
 * @note The text content is rendered in blocks according to the available
 *       graphics buffer size.
 * @note Each rendered block is converted into pixel data and stored in RAM
 *       before being transferred to the display.
 */

static void GraphicsRenderTextContent(GraphicsTextWidget *text, char *content, uint32_t bgColor, uint16_t xDisplay, uint16_t yDisplay, uint16_t columnDisplay, uint16_t rowDisplay){
    if(rowDisplay == 0U || columnDisplay == 0U)
        return;

    GraphicsSetAreaRequest(
        xDisplay, xDisplay + columnDisplay,
        yDisplay, yDisplay + rowDisplay
    );
    GraphicsSetMode(GRAPHICS_DMA2D_MODE_BLEND_BG);
    uint32_t preferredSize = GRAPHICS_GET_PIXEL_BYTE(
        GRAPHICS_GET_PIXEL(columnDisplay, rowDisplay)
    );

    uint32_t fallbackSize = GRAPHICS_GET_MIN(
        GRAPHICS_GET_PIXEL_BYTE(columnDisplay),
        GRAPHICS_BUFFER_SIZE
    );
    uint8_t *buffer = graphicsBuffer;
    uint8_t *data = NULL;
    uint32_t remainingSize = preferredSize;
    uint32_t size;
    uint16_t rowCurrent;
    while(remainingSize > 0U){
        size = GraphicsGetPointerMemory(
            &data,
            remainingSize,
            fallbackSize
        );
        rowCurrent = (preferredSize - remainingSize) / fallbackSize;
        ConvertBitMask8bit(
            buffer,
            content,
            text,
            rowCurrent,
            columnDisplay,
            rowCurrent + size / fallbackSize
        );

        GraphicsConvertColors(
            text->textColor,
            bgColor,
            buffer,
            data,
            size / GRAPHICS_PIXEL_PER_BYTE,
            1U
        );

        GraphicsTransfer(
            data,
            size,
            GRAPHICS_TEXT_TRANSFER_COUNT
        );
        remainingSize -= size;
    }
}

/**
 * @brief Updates the text widget content and copies it into RAM.
 *
 * @param text Pointer to the text widget configuration.
 * @param content Pointer to the new text content.
 *
 * @note The existing content is updated on the display.
 * @note The content buffer is modified only if it is located in RAM.
 * @note The copied content length is limited by the configured buffer size.
 */

void GraphicsTextWidgetSetText(GraphicsTextWidget *text, char *content){
	GraphicsTextWidgetUpdateContent(text, text->content, content, text->background);
	if(text->bufferSide != GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM)
		return;
	uint16_t len = strlen(text->content);
	len = GRAPHICS_GET_MIN(len, text->bufferSize - 1);
	memcpy(text->content, content, len);
	text->content[len + 1] = '\0';
}

/**
 * @brief Updates the text widget content on the display.
 *
 * @param text Pointer to the text widget configuration.
 * @param textOld Pointer to the previous text content.
 * @param textNew Pointer to the new text content.
 * @param newBgColor Background color of the new text content.
 *
 * @note The previous and new display boundaries are calculated to
 *       determine the regions that need to be cleared.
 * @note Excess display regions are cleared when the new text content
 *       occupies a smaller display area than the previous content.
 * @note The new text content is rendered within the updated display area.
 */

void GraphicsTextWidgetUpdateContent(GraphicsTextWidget *text, char *textOld, char *textNew, uint32_t newBgColor){
	uint16_t row, column;
	uint16_t columnDisplayNew, rowDisplayNew;
	uint16_t xDisplayNew, yDisplayNew;

	uint16_t lengthNew = strlen(textNew);
	uint16_t lengthOld = strlen(textOld);
	uint16_t lengthMax = GRAPHICS_GET_MAX(lengthNew, lengthOld);
	uint16_t xDisplay, yDisplay;
	GraphicsCalculateTextDisplayPosition(text, lengthMax, &xDisplay, &yDisplay, &column, &row);
	GraphicsCalculateTextDisplayPosition(text, lengthNew, &xDisplayNew, &yDisplayNew, &columnDisplayNew, &rowDisplayNew);

	if(columnDisplayNew < column){
		GraphicsRectangleWidget rectangle;
		if(xDisplay < xDisplayNew){
			GraphicsRectangleSetParameter(
				&rectangle,
				xDisplay,
				yDisplay,
				xDisplayNew - xDisplay,
				row,
				text->background,
				0x00,
				0
			);
			GraphicsDrawRectangleWidget(&rectangle);
		}
		if(xDisplayNew + columnDisplayNew < xDisplay + column){
			GraphicsRectangleSetParameter(
				&rectangle,
				xDisplayNew + columnDisplayNew,
				yDisplay,
				(xDisplay + column) - (xDisplayNew + columnDisplayNew),
				row,
				text->background,
				0x00,
				0
			);
			GraphicsDrawRectangleWidget(&rectangle);
		}
	}

	GraphicsRenderTextContent(
		text,
		textNew,
		newBgColor,
		xDisplayNew,
		yDisplayNew,
		columnDisplayNew,
		rowDisplayNew
	);

}

/**
 * @brief Converts text bitmap data into an 8-bit pixel mask.
 *
 * @param data Pointer to the output pixel mask buffer in RAM.
 * @param content Pointer to the text content buffer.
 * @param text Pointer to the text widget configuration.
 * @param rowCurrent Starting display row for conversion.
 * @param columnDisplay Width of the display area in pixels.
 * @param rowDisplay Ending display row for conversion.
 *
 * @note Each text character is converted from the font bitmap
 *       into an 8-bit pixel mask.
 * @note The output mask represents foreground and background
 *       pixels according to the configured font pixel size.
 */

static void ConvertBitMask8bit(uint8_t *data, char* content, GraphicsTextWidget *text, uint16_t rowCurrent, uint16_t columnDisplay, uint16_t rowDisplay){
	uint16_t pos = 0;
	uint16_t indexContent, indexBitMap, indexColumnBitMap, columnBitMap, shift;
	uint32_t indexData = 0;
	for(; rowCurrent < rowDisplay; rowCurrent++){
		shift = rowCurrent / text->fontPixel;
		for(uint32_t column = 0; column < columnDisplay; column ++){
			pos = (column / text->fontPixel) % GRAPHICS_TEXT_COLUMN_SIZE_DEFFAULT;
			if(pos >= GRAPHICS_TEXT_FONT_COLUMN_SIZE)
				data[indexData] = GRAPHICS_BIT_MASK_8_BIT_MIN;
			else {
				indexContent = column / text->fontPixel / GRAPHICS_TEXT_COLUMN_SIZE_DEFFAULT;
				indexBitMap = content[indexContent] * GRAPHICS_TEXT_FONT_COLUMN_SIZE;
				indexColumnBitMap = indexBitMap + pos;
				columnBitMap = GRAPHICS_ACSII(indexColumnBitMap);
				data[indexData] = GRAPHICS_GET_BIT(columnBitMap, shift, GRAPHICS_TEXT_MASK) == GRAPHICS_TEXT_MASK ? GRAPHICS_BIT_MASK_8_BIT_MAX : GRAPHICS_BIT_MASK_8_BIT_MIN;
			}
			indexData++;
		}
	}
}

/**
 * @brief Calculates the display dimensions of the text content.
 *
 * @param text Pointer to the text widget configuration.
 * @param length Length of the text content.
 * @param columnDisplay Pointer to the calculated display width in pixels.
 * @param rowDisplay Pointer to the calculated display height in pixels.
 *
 * @note The display dimensions are limited by the widget boundaries
 *       and the configured font pixel size.
 * @note The text content is restricted to a single display row.
 */

static void CalculatorTextDisplaySize(GraphicsTextWidget *text, uint16_t length, uint16_t *columnDisplay, uint16_t *rowDisplay){

	// Get length char display max
	*columnDisplay = text->width / GRAPHICS_TEXT_COLUMN_SIZE_DEFFAULT / text->fontPixel;
	*rowDisplay =  text->height / GRAPHICS_TEXT_ROW_SIZE_DEFFAULT / text->fontPixel;

	// Get length char display on tft
	length = length < *columnDisplay ? length : *columnDisplay;
	length = *rowDisplay > 0 ? length : 0;

	// Get column and row display size
	*columnDisplay = length * (GRAPHICS_TEXT_COLUMN_SIZE_DEFFAULT * text->fontPixel);
	*rowDisplay = (GRAPHICS_TEXT_ROW_SIZE_DEFFAULT * text->fontPixel);
}
