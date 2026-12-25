#ifndef UI_MENUSCREENUI_SETTING_CONTENT_MENUCONTENTLAYOUT_H_
#define UI_MENUSCREENUI_SETTING_CONTENT_MENUCONTENTLAYOUT_H_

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
#define MENU_CONTENT_HIGHLIGHT_COLOR													0x38516B
#define MENU_CONTENT_SELECTED_STATE														GRAPHICS_MENU_ITEM_UNSELECTED
#define MENU_CONTENT_ITEM_DISPLAY														6
#define MENU_CONTENT_LAST_SELECTED_COLOR												0xde37e6
//----------------------------------------------------------------------------------------------------------//

#define MENU_CONTENT_TEXT_STYLE_X                     									0
#define MENU_CONTENT_TEXT_STYLE_Y                    									0
#define MENU_CONTENT_TEXT_STYLE_WIDTH                 									MENU_CONTENT_WIDTH
#define MENU_CONTENT_TEXT_STYLE_HEIGHT                									MENU_SCREEN_CONTENT_HEIGHT

#define MENU_CONTENT_TEXT_STYLE_BUFFER_SIDE           									GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_FLASH
#define MENU_CONTENT_TEXT_STYLE_ALIGNMENT             									GRAPHICS_ALIGNMENT_MIDDLE_LEFT

#define MENU_CONTENT_TEXT_STYLE_COLOR                 									0xF2F6FA
#define MENU_CONTENT_TEXT_STYLE_BACKGROUND            									MENU_SCREEN_BACKGROUND
#define MENU_CONTENT_TEXT_STYLE_FONT_PIXEL            									2
//----------------------------------------------------------------------------------------------------------//
#define MENU_CONTENT_VOLT_PER_DIV_SELECTED_STATE										GRAPHICS_MENU_ITEM_SELECTED
//----------------------------------------------------------------------------------------------------------//
#define MENU_CONTENT_VOLTAGE_START_X                                      				MENU_SCREEN_CONTENT_X
#define MENU_CONTENT_VOLTAGE_START_Y                                      				MENU_SCREEN_CONTENT_Y
#define MENU_CONTENT_VOLTAGE_START_WIDTH                                 				MENU_SCREEN_CONTENT_WIDTH
#define MENU_CONTENT_VOLTAGE_START_HEIGHT                                 				MENU_SCREEN_CONTENT_HEIGHT
#define MENU_CONTENT_VOLTAGE_START_BACKGROUND                             				MENU_CONTENT_BACKGROUND

#define MENU_CONTENT_VOLTAGE_START_ITEM_DISPLAY                           				4
#define MENU_CONTENT_VOLTAGE_START_PADDING                                 				5

#define MENU_CONTENT_VOLTAGE_START_STYLE_WIDTH                             				70
#define MENU_CONTENT_VOLTAGE_START_STYLE_HEIGHT                            				140
#define MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_COLOR                      				0x526575
#define MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_WIDTH                      				3
#define MENU_CONTENT_VOLTAGE_START_STYLE_FONT_PIXEL                        				3

#define MENU_CONTENT_VOLTAGE_START_STYLE_INCREMENT_SIZE                   				4
#define MENU_CONTENT_VOLTAGE_START_STYLE_INCREMENT_COLOR                   				0x35D07F

#define MENU_CONTENT_VOLTAGE_START_STYLE_DECREMENT_SIZE                   				4
#define MENU_CONTENT_VOLTAGE_START_STYLE_DECREMENT_COLOR                   				0xFF9F43

#define MENU_CONTENT_VOLTAGE_START_STYLE_BACKGROUND                        				0x1C2935
#define MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_HIGHLIGHT_COLOR             			0x8A2BE2
#define MENU_CONTENT_VOLTAGE_START_STYLE_TEXT_COLOR                        				0xF2F6FA

#define MENU_CONTENT_VOLTAGE_START_STYLE_PADDING_LEFT_RIGHT                				10
#define MENU_CONTENT_VOLTAGE_START_STYLE_PADDING_TOP_BOTTOM               				10
#define MENU_CONTENT_VOLTAGE_START_STYLE_SPACING                           				5

#define MENU_CONTENT_VOLTAGE_START_MAX                                     				50000
#define MENU_CONTENT_VOLTAGE_START_MIN                                     				1


#endif /* UI_MENUSCREENUI_SETTING_CONTENT_MENUCONTENTLAYOUT_H_ */
