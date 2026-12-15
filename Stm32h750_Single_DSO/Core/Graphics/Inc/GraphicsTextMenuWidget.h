#ifndef GRAPHICS_INC_GRAPHICSTEXTMENUWIDGET_H_
#define GRAPHICS_INC_GRAPHICSTEXTMENUWIDGET_H_

#include "GraphicsRectangleWidget.h"
#include "GraphicsTextWidget.h"
//----------------------------------------------------------------------------------------------------------//
typedef enum {
    GRAPHICS_TEXT_MENU_ITEM_AVAILABLE,
    GRAPHICS_TEXT_MENU_ITEM_UNAVAILABLE
} GraphicsTextMenuRenderState;

typedef enum {
    GRAPHICS_MENU_ITEM_UNSELECTED,
    GRAPHICS_MENU_ITEM_SELECTED
} GraphicsMenuItemSelectionState;
//----------------------------------------------------------------------------------------------------------//
typedef struct{
	char *text;
} GraphicsTextMenuItem;

typedef struct{
	GraphicsTextMenuItem *content;
	uint16_t size;
	uint16_t indexStart;
	uint16_t indexEnd;
	uint16_t selectedIndex;
	uint16_t lastSelectedIndex;
} GraphicsTextMenuItems;

typedef struct{
	uint16_t x;
	uint16_t y;
	uint16_t width;
	uint16_t height;
	uint16_t spacing;
	uint16_t padding;
	uint32_t background;
	uint32_t highlightColor;
	uint32_t lastSelectedColor;
	GraphicsTextWidget textStyle;
	GraphicsMenuItemSelectionState selectionState;
	uint16_t itemsDisplay;
	GraphicsTextMenuItems items;
	void (*onItemSelected) (uint16_t index);
} GraphicsTextMenuWidget;
//----------------------------------------------------------------------------------------------------------//
void GraphicsTextMenuDraw(GraphicsTextMenuWidget *textMenuConfig);
void GraphicsTextMenuNext(GraphicsTextMenuWidget *textMenuConfig);
void GraphicsTextMenuPrevious(GraphicsTextMenuWidget *textMenuConfig);
void GraphicsTextMenuSelected(GraphicsTextMenuWidget *textMenuConfig);
#endif /* GRAPHICS_INC_GRAPHICSTEXTMENUWIDGET_H_ */
