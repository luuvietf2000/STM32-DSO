#ifndef UI_MENUSCREENUI_MUNUSCREEN_C_
#define UI_MENUSCREENUI_MUNUSCREEN_C_

#include "MenuScreen.h"
#include "GraphicsRectangleWidget.h"
#include "MenuScreenLayout.h"
//----------------------------------------------------------------------------------------------------------//

//----------------------------------------------------------------------------------------------------------//

void MenuBackgroundInit(){
	GraphicsRectangleWidget menuBgScreen = {
	    .x = MENU_SCREEN_X,
	    .y = MENU_SCREEN_Y,
	    .width = MENU_SCREEN_WIDTH,
	    .height = MENU_SCREEN_HEIGHT,
	    .color = MENU_SCREEN_BACKGROUND,
	    .borderColor = 0,
	    .borderWidth = 0
	};
	GraphicsDrawRectangleWidget(&menuBgScreen);
}


#endif /* UI_MENUSCREENUI_MUNUSCREEN_C_ */
