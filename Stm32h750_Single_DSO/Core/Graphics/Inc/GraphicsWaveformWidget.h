#ifndef GRAPHICS_INC_GRAPHICSWAVEFORMWIDGET_H_
#define GRAPHICS_INC_GRAPHICSWAVEFORMWIDGET_H_

#include "stdint.h"
#include "Graphics.h"
//----------------------------------------------------------------------------------------------------------//
#define GRAPHICS_WAVEFORM_CONTENT_POS(pos, borderWidth)											(pos + borderWidth)
#define GRAPHICS_WAVEFORM_CONTENT_SIZE(parentSize, borderSize)									(parentSize - 2 * borderSize)
#define GRAPHICS_WAVEFORM_DIVISION_SIZE															1
#define GRAPHICS_WAVEFORM_ONE_PIXEL																1
#define GRAPHICS_WAVEFORM_POINT_LINE_SIZE														1
//----------------------------------------------------------------------------------------------------------//
typedef struct{
	GraphicsPoint *points;
	uint16_t pointCount;
	uint16_t pointDisplay;
	uint32_t pointColor;
} GraphicsWaveformPoints;

typedef struct{
	uint16_t x;
	uint16_t y;
	uint16_t width;
	uint16_t height;
	uint32_t background;
	uint16_t divisionXLine;
	uint16_t divisionYLine;
	uint32_t divisionLineColor;
	uint16_t borderWidth;
	uint32_t borderColor;
	GraphicsWaveformPoints *pointLines;
} GraphicsWaveformWidget;
//----------------------------------------------------------------------------------------------------------//
void GraphicsWaveformUpdate(GraphicsWaveformWidget *waveform, GraphicsPoint *new, uint16_t size);
void GraphicsWaveformSetParameter(GraphicsWaveformWidget *waveform, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t background, uint16_t divisionXLine, uint16_t divisionYLine, uint32_t divisionLineColor, uint16_t borderWidth, uint32_t borderColor);
void GraphicsDrawWaveformWidget(GraphicsWaveformWidget *waveform);
void GraphicsWaveformPushPoint(GraphicsWaveformWidget *waveform, GraphicsPoint *points, uint16_t size);
#endif /* GRAPHICS_INC_GRAPHICSWAVEFORMWIDGET_H_ */
