#include "Controller.h"
#include "GraphicsTextMenuWidget.h"

#include "UiControllerTask.h"

//----------------------------------------------------------------------------------------------------------/
void ControllerSetCallback(void (*callback)(UiControllerEvent key)){
	UiControllerSetEventCallback(callback);
}

void ControllerSetOnItemSelectedGraphicsTextMenu(GraphicsTextMenuWidget *textMenuConfig, void (*callback)(uint16_t index)){
	textMenuConfig->onItemSelected = callback;
}

void ControllerGraphicsTextMenuWidget(GraphicsTextMenuWidget *textMenuConfig, void (*leftCallback)(), UiControllerEvent event){
	switch (event) {
		case UI_CONTROLLER_EVENT_KEYBOARD_DOWN:
			GraphicsTextMenuNext(textMenuConfig);
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_UP:
			GraphicsTextMenuPrevious(textMenuConfig);
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_LEFT:
			leftCallback();
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_ENTER:
			GraphicsTextMenuSelected(textMenuConfig);
			break;
		default:
			break;
	}
}

void ControllerGraphicsDigitSectorWidget(GraphicsDigitSectorWidget *digitSector, UiControllerEvent event){
	switch (event) {
		case UI_CONTROLLER_EVENT_KEYBOARD_DOWN:
			GraphicsDigitSectorDecrement(digitSector);
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_UP:
			GraphicsDigitSectorIncrement(digitSector);
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_LEFT:
			GraphicsDigitSectorPevious(digitSector);
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_RIGHT:
			GraphicsDigitSectorNext(digitSector);
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_ENTER:
			GraphicsExitDigitSector(digitSector);
			break;
		default:
			break;
	}
}
