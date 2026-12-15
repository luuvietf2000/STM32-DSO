#ifndef UI_MENUSCREENUI_MENUSCREENLAYOUT_H_
#define UI_MENUSCREENUI_MENUSCREENLAYOUT_H_

#include "LayoutMacro.h"
//----------------------------------------------------------------------------------------------------------//
#define MENU_SCREEN_X																						0
#define MENU_SCREEN_Y																						0
#define MENU_SCREEN_WIDTH																					320
#define MENU_SCREEN_HEIGHT																					240
#define MENU_SCREEN_BACKGROUND																				0x00
//----------------------------------------------------------------------------------------------------------//
#define MENU_SCREEN_TITLE_X																					MENU_SCREEN_X
#define MENU_SCREEN_TITLE_Y																					MENU_SCREEN_Y
#define MENU_SCREEN_TITLE_WIDTH																				MENU_SCREEN_WIDTH
#define MENU_SCREEN_TITLE_HEIGHT																			50
//----------------------------------------------------------------------------------------------------------//
#define MENU_SCREEN_DIVIDER_X																				MENU_SCREEN_X
#define MENU_SCREEN_DIVIDER_Y																				LAYOUT_CACULATOR_POS_Y(MENU_SCREEN_TITLE_Y, MENU_SCREEN_TITLE_HEIGHT)
#define MENU_SCREEN_DIVIDER_WIDTH																			MENU_SCREEN_WIDTH
#define MENU_SCREEN_DIVIDER_HEIGHT																			8
//----------------------------------------------------------------------------------------------------------//
#define MENU_SCREEN_CONTENT_X																				MENU_SCREEN_X
#define MENU_SCREEN_CONTENT_Y																				LAYOUT_CACULATOR_POS_Y(MENU_SCREEN_DIVIDER_Y, MENU_SCREEN_DIVIDER_HEIGHT)
#define MENU_SCREEN_CONTENT_WIDTH																			MENU_SCREEN_WIDTH
#define MENU_SCREEN_CONTENT_HEIGHT																			(MENU_SCREEN_HEIGHT - MENU_SCREEN_CONTENT_Y)
//----------------------------------------------------------------------------------------------------------//

#endif /* UI_MENUSCREENUI_MENUSCREENLAYOUT_H_ */
