#include <Setting/Content/MenuContent.h>
#include "Screen.h"
#include "MenuScreen.h"
#include "MainScreen.h"

//----------------------------------------------------------------------------------------------------------//
static void OscilloscopeSettingDone();
static void MainScreeExit();
//----------------------------------------------------------------------------------------------------------//

void ScreenInit(){
	MenuContentSetup();
	MenuContentSetExitCallback(OscilloscopeSettingDone);
	MainScreenSetExitCallback(MainScreeExit);
}

void ScreenShow(){
	MainScrrenInit();
}

static void MainScreeExit(){
	MenuBackgroundInit();
	MenuContentShow();
}

static void OscilloscopeSettingDone(){
	MenuBackgroundInit();
	MainScrrenInit();
}
