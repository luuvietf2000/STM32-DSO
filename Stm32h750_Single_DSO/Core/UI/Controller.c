#include "Controller.h"
#include "GraphicsTextMenuWidget.h"

//----------------------------------------------------------------------------------------------------------/
void ControllerSetOnItemSelectedGraphicsTextMenu(GraphicsTextMenuWidget *textMenuConfig, void (*callback)(uint16_t index)){
	textMenuConfig->onItemSelected = callback;
}

void ControllerGraphicsTextMenuWidget(GraphicsTextMenuWidget *textMenuConfig, UiControllerEvent event){
	switch (event) {
		case UI_CONTROLLER_EVENT_KEYBOARD_DOWN:
			GraphicsTextMenuNext(textMenuConfig);
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_UP:
			GraphicsTextMenuPrevious(textMenuConfig);
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_ENTER:
			GraphicsTextMenuSelected(textMenuConfig);
			break;
		default:
			break;
	}
}
