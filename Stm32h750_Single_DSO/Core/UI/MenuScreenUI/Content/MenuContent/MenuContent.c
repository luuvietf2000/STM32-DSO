#include "MenuContent.h"
#include "GraphicsTextMenuWidget.h"
#include "Controller.h"

//----------------------------------------------------------------------------------------------------------//
static void MenuContentOnItemSelected(uint16_t index);
//----------------------------------------------------------------------------------------------------------//

void MenuContentInit(){
	GraphicsTextMenuDraw(&menuContent);
}

void MenuContentController(UiControllerEvent event){
	menuContent.onItemSelected = MenuContentOnItemSelected;
	ControllerGraphicsTextMenuWidget(&menuContent, event);
}

static void MenuContentVolPerDivInit(){
	GraphicsTextMenuDraw(&menuContentVolPerDiv);
}

static void MenuContentOnItemSelected(uint16_t index){
	switch(index){
		case 0:
			MenuContentVolPerDivInit();
			break;
		default:
			break;
	}
}
