#include "GraphicsRectangleWidget.h"
#include "Graphics.h"

//----------------------------------------------------------------------------------------------------------//

//----------------------------------------------------------------------------------------------------------//

/**
 * @brief Draws the border of the specified rectangle widget.
 *
 * @param rectangle Pointer to the rectangle widget configuration.
 *
 * @note The border is drawn on the top, left, bottom, and right sides.
 * @note No border is drawn if the border width is zero.
 */

void GraphicsDrawRectangleBorder(GraphicsRectangleWidget *rectangle){
	if(rectangle->borderWidth != 0){
		// border top
		GraphicsDrawRectangle(
			rectangle->x,
			rectangle->y,
			rectangle->width,
			rectangle->borderWidth,
			rectangle->borderColor
		);

		// border left
		GraphicsDrawRectangle(
		    rectangle->x,
		    rectangle->y + rectangle->borderWidth,
		    rectangle->borderWidth,
		    rectangle->height - 2 * rectangle->borderWidth,
		    rectangle->borderColor
		);

		// border bottom
		GraphicsDrawRectangle(
		    rectangle->x,
		    rectangle->y + rectangle->height - rectangle->borderWidth,
		    rectangle->width,
		    rectangle->borderWidth,
		    rectangle->borderColor
		);

		// border right
		GraphicsDrawRectangle(
		    rectangle->x + rectangle->width - rectangle->borderWidth,
		    rectangle->y + rectangle->borderWidth,
		    rectangle->borderWidth,
		    rectangle->height - 2 * rectangle->borderWidth,
		    rectangle->borderColor
		);
	}
}

/**
 * @brief Draws the rectangle widget with its border and fill color.
 *
 * @param rectangle Pointer to the rectangle widget configuration.
 *
 * @note The inner area is filled with the specified color.
 */

void GraphicsDrawRectangleWidget(GraphicsRectangleWidget *rectangle){
	GraphicsDrawRectangleBorder(rectangle);
	GraphicsDrawRectangle(
		rectangle->x + rectangle->borderWidth,
		rectangle->y + rectangle->borderWidth,
		rectangle->width - 2 * rectangle->borderWidth,
		rectangle->height - 2 * rectangle->borderWidth,
		rectangle->color
	);
}

/**
 * @brief Sets the parameters of the rectangle widget.
 *
 * @param rectangle Pointer to the rectangle widget configuration.
 * @param x X-coordinate of the rectangle.
 * @param y Y-coordinate of the rectangle.
 * @param width Rectangle width in pixels.
 * @param height Rectangle height in pixels.
 * @param color Rectangle fill color.
 * @param borderColor Rectangle border color.
 * @param borderWidth Rectangle border width in pixels.
 */

void GraphicsRectangleSetParameter(GraphicsRectangleWidget *rectangle, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color, uint32_t borderColor, uint16_t borderWidth){
    rectangle->x = x;
    rectangle->y = y;
    rectangle->width = width;
    rectangle->height = height;
    rectangle->color = color;
    rectangle->borderColor = borderColor;
    rectangle->borderWidth = borderWidth;
}
