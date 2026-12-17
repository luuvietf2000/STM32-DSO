#include <Setting/Content/MenuContent.h>
#include "Setting/Divider/Divider.h"
#include "Setting/Title/Title.h"
#include "GraphicsTextMenuWidget.h"
#include "GraphicsDigitSectorWidget.h"
#include "Controller.h"


//----------------------------------------------------------------------------------------------------------//
static void MenuContentOnItemSelected(uint16_t index);
static void MenuContentVolPerDivController(UiControllerEvent event);
static void MenuContentVolPerDivInit();
static void MenuContentOnItemSelected(uint16_t index);
static void MenuContentTimePerDivInit();
static void MenuContentTimePerDivController(UiControllerEvent event);
static void MenuContentTimePerDivInit();
static void MenuContentTimePerDivController(UiControllerEvent event);
static void MenuContentTriggerModeInit();
static void MenuContentTriggerModeController(UiControllerEvent event);
static void MenuContentTriggerEdgeInit();
static void MenuContentTriggerEdgeController(UiControllerEvent event);
static void MenuContentVoltageStartInit();
static void MenuContentVoltageStartController(UiControllerEvent event);
static void MenuContentTriggerLevelInit();
static void MenuContentTriggerLevelController(UiControllerEvent event);
static void MenuContentConnectSignal();
static void MenuContentTriggerLevelOnExit(uint32_t value);
static void MenuContentVoltageStartOnExit(uint32_t value);
static void MenuContentController(UiControllerEvent event);
static void MenuContentInit();
//----------------------------------------------------------------------------------------------------------//
static void (*menuExitCallback) ();
//----------------------------------------------------------------------------------------------------------//
void MenuContentSetExitCallback(void (*callback)()){
	menuExitCallback = callback;
}

void MenuContentSetup(){
	MenuContentConnectSignal();
}

void MenuContentShow(){
	TitleInit(MENU_CONTENT_CONTENT_DEFFAULT);
	DividerInit();
	MenuContentInit();
}

static void MenuContentConnectSignal(){
	menuContent.onItemSelected = MenuContentOnItemSelected;
	menuContentTriggerLevel.onExitCallback = MenuContentTriggerLevelOnExit;
	menuContentVoltageStart.onExitCallback = MenuContentVoltageStartOnExit;
}

static void MenuContentInit(){
	TitleUpdate(MENU_CONTENT_CONTENT_DEFFAULT);
	GraphicsTextMenuDraw(&menuContent);
	ControllerSetCallback(MenuContentController);
}

static void MenuContentController(UiControllerEvent event){
	ControllerGraphicsTextMenuWidget(&menuContent, menuExitCallback, event);
}

static void MenuContentTriggerLevelOnExit(uint32_t value){
	MenuContentInit();
}

static void MenuContentVoltageStartOnExit(uint32_t value){
	MenuContentInit();
}

static void MenuContentVolPerDivController(UiControllerEvent event){
	ControllerGraphicsTextMenuWidget(&menuContentVolPerDiv, MenuContentInit, event);
}

static void MenuContentVolPerDivInit(){
	TitleUpdate(MENU_CONTENT_CONTENT_VOLT_DIV);
	GraphicsTextMenuDraw(&menuContentVolPerDiv);
	ControllerSetCallback(MenuContentVolPerDivController);
}

static void MenuContentTimePerDivController(UiControllerEvent event){
	ControllerGraphicsTextMenuWidget(&menuContentTimePerDiv, MenuContentInit, event);
}

static void MenuContentTimePerDivInit(){
	TitleUpdate(MENU_CONTENT_CONTENT_TIME_DIV);
	GraphicsTextMenuDraw(&menuContentTimePerDiv);
	ControllerSetCallback(MenuContentTimePerDivController);
}

static void MenuContentTriggerModeController(UiControllerEvent event){
	ControllerGraphicsTextMenuWidget(&menuContentTriggerMode, MenuContentInit, event);
}

static void MenuContentTriggerModeInit(){
	TitleUpdate(MENU_CONTENT_CONTENT_TRIGGER_MODE);
	GraphicsTextMenuDraw(&menuContentTriggerMode);
	ControllerSetCallback(MenuContentTriggerModeController);
}

static void MenuContentTriggerEdgeController(UiControllerEvent event){
	ControllerGraphicsTextMenuWidget(&menuContentTriggerEdge, MenuContentInit, event);
}

static void MenuContentTriggerEdgeInit(){
	TitleUpdate(MENU_CONTENT_CONTENT_TRIGGER_EDGE);
	GraphicsTextMenuDraw(&menuContentTriggerEdge);
	ControllerSetCallback(MenuContentTriggerEdgeController);
}

static void MenuContentTriggerLevelController(UiControllerEvent event){
	ControllerGraphicsDigitSectorWidget(&menuContentTriggerLevel, event);
}

static void MenuContentTriggerLevelInit(){
	TitleUpdate(MENU_CONTENT_CONTENT_TRIGGER_LEVEL);
	GraphicsDrawDigitSectorWidget(&menuContentTriggerLevel);
	ControllerSetCallback(MenuContentTriggerLevelController);
}

static void MenuContentVoltageStartController(UiControllerEvent event){
	ControllerGraphicsDigitSectorWidget(&menuContentVoltageStart, event);
}

static void MenuContentVoltageStartInit(){
	TitleUpdate(MENU_CONTENT_CONTENT_VOLTAGE_START);
	GraphicsDrawDigitSectorWidget(&menuContentVoltageStart);
	ControllerSetCallback(MenuContentVoltageStartController);
}

static void MenuContentOnItemSelected(uint16_t index){
	switch(index){
		case 0:
			MenuContentVolPerDivInit();
			break;
		case 1:
			MenuContentTimePerDivInit();
			break;
		case 2:
			MenuContentTriggerModeInit();
			break;
		case 3:
			MenuContentTriggerEdgeInit();
			break;
		case 4:
			MenuContentTriggerLevelInit();
			break;
		case 5:
			MenuContentVoltageStartInit();
			break;
		default:
			break;
	}
}
