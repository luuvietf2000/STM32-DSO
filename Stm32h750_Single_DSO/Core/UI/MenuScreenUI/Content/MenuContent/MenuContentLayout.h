#ifndef UI_MENUSCREENUI_CONTENT_MENUCONTENT_MENUCONTENTLAYOUT_H_
#define UI_MENUSCREENUI_CONTENT_MENUCONTENT_MENUCONTENTLAYOUT_H_

#include "MenuScreenLayout.h"
#include "GraphicsTextMenuWidget.h"
#include "Graphics.h"

//----------------------------------------------------------------------------------------------------------//
#define MENU_CONTENT_X																	MENU_SCREEN_CONTENT_X
#define MENU_CONTENT_Y																	MENU_SCREEN_CONTENT_Y
#define MENU_CONTENT_WIDTH																MENU_SCREEN_CONTENT_WIDTH
#define MENU_CONTENT_HEIGHT																MENU_SCREEN_CONTENT_HEIGHT
#define MENU_CONTENT_SPACING															3
#define MENU_CONTENT_PADDING															5
#define MENU_CONTENT_BACKGROUND															MENU_SCREEN_BACKGROUND
#define MENU_CONTENT_HIGHLIGHT_COLOR													0xFF4D6D
#define MENU_CONTENT_SELECTED_STATE														GRAPHICS_MENU_ITEM_UNSELECTED
#define MENU_CONTENT_ITEM_DISPLAY														6

//----------------------------------------------------------------------------------------------------------//

#define MENU_CONTENT_TEXT_STYLE_X                     									0
#define MENU_CONTENT_TEXT_STYLE_Y                    									0
#define MENU_CONTENT_TEXT_STYLE_WIDTH                 									MENU_CONTENT_WIDTH
#define MENU_CONTENT_TEXT_STYLE_HEIGHT                									MENU_SCREEN_CONTENT_HEIGHT

#define MENU_CONTENT_TEXT_STYLE_BUFFER_SIDE           									GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_FLASH
#define MENU_CONTENT_TEXT_STYLE_ALIGNMENT             									GRAPHICS_ALIGNMENT_MIDDLE_LEFT

#define MENU_CONTENT_TEXT_STYLE_COLOR                 									0xFFFFFF
#define MENU_CONTENT_TEXT_STYLE_BACKGROUND            									0x000000
#define MENU_CONTENT_TEXT_STYLE_FONT_PIXEL            									2
//----------------------------------------------------------------------------------------------------------//

#endif /* UI_MENUSCREENUI_CONTENT_MENUCONTENT_MENUCONTENTLAYOUT_H_ */
