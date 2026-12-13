#ifndef GRAPHICS_INC_GRAPHICSRECTANGLEWIDGET_H_
#define GRAPHICS_INC_GRAPHICSRECTANGLEWIDGET_H_

#include "stdint.h"

//----------------------------------------------------------------------------------------------------------//
typedef struct{
	uint16_t x;
	uint16_t y;
	uint16_t width;
	uint16_t height;
	uint32_t color;
	uint32_t borderColor;
	uint16_t borderWidth;
} GraphicsRectangleWidget;
//----------------------------------------------------------------------------------------------------------//
void GraphicsDrawRectangleWidget(GraphicsRectangleWidget *rectangle);
void GraphicsDrawRectangleBorder(GraphicsRectangleWidget *rectangle);
void GraphicsRectangleSetParameter(GraphicsRectangleWidget *rectangle, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color, uint32_t borderColor, uint16_t borderWidth);
#endif /* GRAPHICS_INC_GRAPHICSRECTANGLEWIDGET_H_ */
