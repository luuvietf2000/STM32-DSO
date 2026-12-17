#ifndef UI_MENUSCREENUI_TITLE_TITLELAYOUT_H_
#define UI_MENUSCREENUI_TITLE_TITLELAYOUT_H_

#include "MenuScreenLayout.h"
#include "Graphics.h"
#include "LayoutMacro.h"

//----------------------------------------------------------------------------------------------------------//
#define MENU_TITLE_PADDING_LEFT_RIGHT																		3
#define MENU_TITLE_PADDING_TOP_BOTTOM																		4
#define MENU_TITLE_TEXT_X																					LAYOUT_CACULATOR_POS_X(MENU_SCREEN_TITLE_X, MENU_TITLE_PADDING_LEFT_RIGHT)
#define MENU_TITLE_TEXT_Y																					LAYOUT_CACULATOR_POS_X(MENU_SCREEN_TITLE_Y, MENU_TITLE_PADDING_TOP_BOTTOM)
#define MENU_TITLE_TEXT_WIDTH																				LAYOUT_CACULATOR_SIZE(MENU_SCREEN_TITLE_WIDTH, MENU_TITLE_PADDING_LEFT_RIGHT)
#define MENU_TITLE_TEXT_HEGHT																				LAYOUT_CACULATOR_SIZE(MENU_SCREEN_TITLE_HEIGHT, MENU_TITLE_PADDING_TOP_BOTTOM)
#define MENU_TITLE_ALIGNMENT																				GRAPHICS_ALIGNMENT_MIDDLE_LEFT
#define MENU_TITLE_TEXT_COLOR																				GRAPHICS_SET_COLOR(0, 0xFF, 0xFF)
#define MENU_TITLE_TEXT_BACKGROUND																			GRAPHICS_SET_COLOR(0, 0, 0)
#define MENU_TITLE_FONT_PIXEL																				5
//----------------------------------------------------------------------------------------------------------//

#endif /* UI_MENUSCREENUI_TITLE_TITLELAYOUT_H_ */
