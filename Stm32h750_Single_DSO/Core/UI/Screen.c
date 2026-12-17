#include <Setting/Content/MenuContent.h>
#include "Screen.h"
#include "MenuScreen.h"

//----------------------------------------------------------------------------------------------------------//
static void ScreentSettingDone();
//----------------------------------------------------------------------------------------------------------//

void ScreenInit(){
	MenuContentSetup();
	MenuContentSetExitCallback(ScreentSettingDone);
	MenuBackgroundInit();
}

void ScreenShow(){
	MenuContentShow();
}

static void ScreentSettingDone(){

}
