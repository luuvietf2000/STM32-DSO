#include "GraphicsWaveformWidget.h"
#include "GraphicsRectangleWidget.h"
#include "Graphics.h"
//----------------------------------------------------------------------------------------------------------//
static void GraphicsWaveformAddPoint(GraphicsWaveformWidget *waveform, uint16_t x, uint16_t contentX, uint16_t contentY, uint16_t start, uint16_t end);
static void GraphicsWaveformUpdatePoint(GraphicsWaveformWidget *waveform, GraphicsPoint *new, GraphicsPoint *old, uint16_t contentX, uint16_t contentY, uint16_t x);
static void GraphicWaveformDrawBackground(GraphicsWaveformWidget *waveform);
static void GraphicsWaveformCaculatorContentSize(GraphicsWaveformWidget *waveform, uint16_t *contentX, uint16_t *contentWidth, uint16_t *contentY, uint16_t *contentHeight);
static void GraphicsWaveformDrawDivisionYLine(GraphicsWaveformWidget *waveform, uint32_t contentX, uint32_t contentWidth, uint32_t contentY, uint32_t contentHeight);
static void GraphicsWaveformDrawDivisionXLine(GraphicsWaveformWidget *waveform, uint32_t contentX, uint32_t contentWidth, uint32_t contentY, uint32_t contentHeight);
//----------------------------------------------------------------------------------------------------------//

/**
 * @brief Draws the waveform widget background and grid divisions.
 *
 * @param waveform Pointer to the waveform widget configuration.
 *
 * @note Draws the horizontal and vertical division lines if enabled.
 * @note Resets the displayed point count after drawing.
 */

void GraphicsDrawWaveformWidget(GraphicsWaveformWidget *waveform){
	GraphicWaveformDrawBackground(waveform);
	uint16_t contentX, contentY, contentWidth, contentHeight;
	GraphicsSetMode(GRAPHICS_DMA2D_MODE_FILL_COLOR);
	GraphicsWaveformCaculatorContentSize(waveform, &contentX, &contentWidth, &contentY, &contentHeight);
	if(waveform->divisionXLine != 0){
		GraphicsWaveformDrawDivisionXLine(waveform, contentX, contentWidth, contentY, contentHeight);
	}

	if(waveform->divisionYLine != 0){
		GraphicsWaveformDrawDivisionYLine(waveform, contentX, contentWidth, contentY, contentHeight);
	}

	waveform->pointLines->pointDisplay = 0;
}

/**
 * @brief Calculates the position and dimensions of the waveform content area.
 *
 * @param waveform Pointer to the waveform widget configuration.
 * @param contentX Pointer to the calculated content X coordinate.
 * @param contentWidth Pointer to the calculated content width.
 * @param contentY Pointer to the calculated content Y coordinate.
 * @param contentHeight Pointer to the calculated content height.
 *
 * @note Adjusts the content area based on the configured border width.
 */

static void GraphicsWaveformCaculatorContentSize(GraphicsWaveformWidget *waveform, uint16_t *contentX, uint16_t *contentWidth, uint16_t *contentY, uint16_t *contentHeight){
	*contentX = GRAPHICS_WAVEFORM_CONTENT_POS(waveform->x, waveform->borderWidth);
	*contentY = GRAPHICS_WAVEFORM_CONTENT_POS(waveform->y, waveform->borderWidth);
	*contentWidth = GRAPHICS_WAVEFORM_CONTENT_SIZE(waveform->width, waveform->borderWidth);
	*contentHeight = GRAPHICS_WAVEFORM_CONTENT_SIZE(waveform->height, waveform->borderWidth);
}

/**
 * @brief Draws the horizontal division lines across the waveform content area.
 *
 * @param waveform Pointer to the waveform widget configuration.
 * @param contentX X coordinate of the waveform content area.
 * @param contentWidth Width of the waveform content area.
 * @param contentY Y coordinate of the waveform content area.
 * @param contentHeight Height of the waveform content area.
 *
 * @note Draws division lines at the configured vertical interval.
 */

static void GraphicsWaveformDrawDivisionYLine(GraphicsWaveformWidget *waveform, uint32_t contentX, uint32_t contentWidth, uint32_t contentY, uint32_t contentHeight){
	GraphicsRectangleWidget rec;
	uint32_t row, lines;
	// Draw Division Y Lines
	lines = contentHeight / waveform->divisionYLine;
	lines -= (contentHeight % waveform->divisionYLine ? 0 : 1);
	for(uint32_t line = 0; line < lines; line++){
		row = contentY + waveform->divisionYLine * (line + 1);
		GraphicsRectangleSetParameter(
			&rec,
			contentX,
			row,
			contentWidth,
			GRAPHICS_WAVEFORM_DIVISION_SIZE,
			waveform->divisionLineColor,
			0,
			0
		);
		GraphicsDrawRectangleWidget(&rec);
	}
}

/**
 * @brief Draws the vertical division lines across the waveform content area.
 *
 * @param waveform Pointer to the waveform widget configuration.
 * @param contentX X coordinate of the waveform content area.
 * @param contentWidth Width of the waveform content area.
 * @param contentY Y coordinate of the waveform content area.
 * @param contentHeight Height of the waveform content area.
 *
 * @note Draws division lines at the configured horizontal interval.
 */

static void GraphicsWaveformDrawDivisionXLine(GraphicsWaveformWidget *waveform, uint32_t contentX, uint32_t contentWidth, uint32_t contentY, uint32_t contentHeight){
	GraphicsRectangleWidget rec;
	uint32_t column, lines;
	// Draw Division X Lines
	lines = contentWidth / waveform->divisionXLine;
	lines -= (contentWidth % waveform->divisionXLine ? 0 : 1);
	for(uint32_t line = 0; line < lines; line++){
		column = contentX + waveform->divisionXLine * (line + 1);
		GraphicsRectangleSetParameter(
			&rec,
			column,
			contentY,
			GRAPHICS_WAVEFORM_DIVISION_SIZE,
			contentHeight,
			waveform->divisionLineColor,
			0,
			0
		);
		GraphicsDrawRectangleWidget(&rec);
	}
}

/**
 * @brief Draws the waveform widget background and border.
 *
 * @param waveform Pointer to the waveform widget configuration.
 *
 * @note Uses the configured position, dimensions, background color, and border parameters.
 */

static void GraphicWaveformDrawBackground(GraphicsWaveformWidget *waveform){
	GraphicsRectangleWidget rec;
	GraphicsRectangleSetParameter(
		&rec,
		waveform->x,
		waveform->y,
		waveform->width,
		waveform->height,
		waveform->background,
		waveform->borderColor,
		waveform->borderWidth
	);
	GraphicsDrawRectangleWidget(&rec);
}

/**
 * @brief Draws a waveform point line and stores its vertical range.
 *
 * @param waveform Pointer to the waveform widget configuration.
 * @param x Horizontal offset of the point within the content area.
 * @param contentX X coordinate of the waveform content area.
 * @param contentY Y coordinate of the waveform content area.
 * @param start Starting vertical offset of the point line.
 * @param end Ending vertical offset of the point line.
 *
 * @note Draws the point line using the configured point color and stores its start and end positions.
 */

static void GraphicsWaveformAddPoint(GraphicsWaveformWidget *waveform, uint16_t x, uint16_t contentX, uint16_t contentY, uint16_t start, uint16_t end){
    GraphicsRectangleWidget rec;
    GraphicsRectangleSetParameter(
        &rec,
        contentX + x,
        contentY + start,
        GRAPHICS_WAVEFORM_POINT_LINE_SIZE,
        end - start,
        waveform->pointLines->pointColor,
        0,
        0
    );
    GraphicsDrawRectangleWidget(&rec);
    GraphicsPoint *point = waveform->pointLines->points + waveform->pointLines->pointDisplay;
    point->start = start;
    point->end = end;
}

/**
 * @brief Updates the waveform display with a new set of points.
 *
 * @param waveform Pointer to the waveform widget configuration.
 * @param new Pointer to the new waveform point data.
 * @param size Number of points to update.
 *
 * @note Updates existing point lines or draws new ones as needed.
 * @note Limits the update size to the configured point count and updates the displayed point count.
 */

void GraphicsWaveformUpdate(GraphicsWaveformWidget *waveform, GraphicsPoint *new, uint16_t size){
	uint16_t contentX, contentY, contentWidth, contentHeight;
	GraphicsWaveformCaculatorContentSize(waveform, &contentX, &contentWidth, &contentY, &contentHeight);
	GraphicsPoint *ptr = waveform->pointLines->points;
	size = GRAPHICS_GET_MIN(size, waveform->pointLines->pointCount);
	GraphicsSetMode(GRAPHICS_DMA2D_MODE_FILL_COLOR);
	for(uint32_t i = 0; i < size; i++){
		if(i < waveform->pointLines->pointDisplay){
			GraphicsWaveformUpdatePoint(
				waveform,
				new + i,
				ptr + i,
				contentX,
				contentY,
				i
			);
		} else{
			GraphicsWaveformAddPoint(waveform, i, contentX, contentY, (new + i)->start, (new + i)->end);
		}
		*(ptr + i) = *(new + i);
	}
	waveform->pointLines->pointDisplay = size;
}

/**
 * @brief Appends new points to the waveform display, shifting existing points when full.
 *
 * @param waveform Pointer to the waveform widget configuration.
 * @param points Pointer to the new waveform point data.
 * @param size Number of points to push.
 *
 * @note Draws new points while display capacity remains available.
 * @note When the display is full, shifts existing points and redraws the waveform with the new data.
 * @note Does nothing if the input size is zero or exceeds the configured point count.
 */

void GraphicsWaveformPushPoint(GraphicsWaveformWidget *waveform, GraphicsPoint *points, uint16_t size){
	uint16_t contentX, contentY, contentWidth, contentHeight;
	GraphicsWaveformCaculatorContentSize(waveform, &contentX, &contentWidth, &contentY, &contentHeight);
	if(size == 0 || size > waveform->pointLines->pointCount)
		return;
	GraphicsSetMode(GRAPHICS_DMA2D_MODE_FILL_COLOR);
	if(waveform->pointLines->pointDisplay < waveform->pointLines->pointCount){
		for(uint32_t i = 0; (i < size) && (waveform->pointLines->pointDisplay < waveform->pointLines->pointCount); i++){
			GraphicsWaveformAddPoint(
				waveform,
				waveform->pointLines->pointDisplay,
				contentX,
				contentY,
				(points + i)->start,
				(points + i)->end
			);
			*(waveform->pointLines->points + waveform->pointLines->pointDisplay) = *(points + i);
			waveform->pointLines->pointDisplay++;
		}
	} else{
		GraphicsPoint *ptr;
		uint32_t index = (waveform->pointLines->pointCount - size);
		for(uint32_t i = 0; i < index; i++){
			ptr = waveform->pointLines->points + i;
			GraphicsWaveformUpdatePoint(
				waveform,
				ptr + size,
				ptr,
				contentX,
				contentY,
				i
			);
			*ptr = *(ptr + size);
		}

		for(uint32_t i = 0; i < size; i++){
			ptr = waveform->pointLines->points + index + i;
			GraphicsWaveformUpdatePoint(
				waveform,
				points + i,
				ptr,
				contentX,
				contentY,
				index + i
			);
			*ptr = *(points + i);
		}
	}
}

/**
 * @brief Updates a waveform point by redrawing the affected display area.
 *
 * @param waveform Pointer to the waveform widget configuration.
 * @param new Pointer to the new waveform point data.
 * @param old Pointer to the previous waveform point data.
 * @param contentX X coordinate of the waveform content area.
 * @param contentY Y coordinate of the waveform content area.
 * @param x Horizontal index of the point within the waveform.
 *
 * @note Draws the union of the old and new point regions, fills the area according to the division lines,
 *       then draws the new point region.
 */

static void GraphicsWaveformUpdatePoint(GraphicsWaveformWidget *waveform, GraphicsPoint *new, GraphicsPoint *old, uint16_t contentX, uint16_t contentY, uint16_t x){
	uint32_t yStart = GRAPHICS_GET_MIN(new->start, old->start);
	uint32_t yEnd = GRAPHICS_GET_MAX(new->end, old->end);
	uint8_t *data = NULL;
	uint32_t prefecrredSize = GRAPHICS_GET_PIXEL_BYTE(GRAPHICS_GET_PIXEL(GRAPHICS_WAVEFORM_POINT_LINE_SIZE, yEnd - yStart));
	uint32_t pixelStart;
	GraphicsSetAreaRequest(
		contentX + x,
		contentX + x + GRAPHICS_WAVEFORM_POINT_LINE_SIZE,
		contentY + yStart,
		contentY + yEnd
	);
	GraphicsGetPointerMemory(&data, prefecrredSize, prefecrredSize);
	if(yStart != new->start || yEnd != new->end){
		uint32_t isDivisionX = x % waveform->divisionXLine;
		uint32_t color = (isDivisionX == 0 && x != 0 ) ? waveform->divisionLineColor : waveform->background;
		GraphicsDma2dFillModeStart(GRAPHICS_WAVEFORM_ONE_PIXEL, prefecrredSize / GRAPHICS_PIXEL_PER_BYTE, data, color);
		uint32_t first = ((yStart + waveform->divisionYLine - GRAPHICS_WAVEFORM_ONE_PIXEL) / waveform->divisionYLine) * waveform->divisionYLine;
		if((isDivisionX != 0 || x == 0) && first < yEnd){
			if(first == 0)
				first += waveform->divisionYLine;
			if(first < yEnd){
				uint32_t lines = (yEnd - GRAPHICS_WAVEFORM_ONE_PIXEL - first) / waveform->divisionYLine + 1;
				pixelStart = first - yStart;
				GraphicsDma2dSetOffsetPixel(waveform->divisionYLine - GRAPHICS_WAVEFORM_ONE_PIXEL);
				GraphicsDma2dFillModeStart(lines, GRAPHICS_WAVEFORM_ONE_PIXEL, data + GRAPHICS_GET_PIXEL_BYTE(pixelStart), waveform->divisionLineColor);
			}
		}
	}
	uint32_t pixelNewSize = new->end - new->start;
	pixelStart =  new->start - yStart;
	GraphicsDma2dFillModeStart(GRAPHICS_WAVEFORM_ONE_PIXEL, pixelNewSize, data + GRAPHICS_GET_PIXEL_BYTE(pixelStart), waveform->pointLines->pointColor);
	GraphicsTransfer(data, prefecrredSize, GRAPHICS_WAVEFORM_POINT_LINE_SIZE);
}

/**
 * @brief Sets the position, dimensions, and display parameters of the waveform widget.
 *
 * @param waveform Pointer to the waveform widget configuration.
 * @param x X coordinate of the widget.
 * @param y Y coordinate of the widget.
 * @param width Width of the widget.
 * @param height Height of the widget.
 * @param background Background color.
 * @param divisionXLine Horizontal spacing between vertical division lines.
 * @param divisionYLine Vertical spacing between horizontal division lines.
 * @param divisionLineColor Color of the division lines.
 * @param borderWidth Width of the widget border.
 * @param borderColor Color of the widget border.
 */

void GraphicsWaveformSetParameter(GraphicsWaveformWidget *waveform, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t background, uint16_t divisionXLine, uint16_t divisionYLine, uint32_t divisionLineColor, uint16_t borderWidth, uint32_t borderColor){
    waveform->x = x;
    waveform->y = y;
    waveform->width = width;
    waveform->height = height;
    waveform->background = background;
    waveform->divisionXLine = divisionXLine;
    waveform->divisionYLine = divisionYLine;
    waveform->divisionLineColor = divisionLineColor;
    waveform->borderWidth = borderWidth;
    waveform->borderColor = borderColor;
}
