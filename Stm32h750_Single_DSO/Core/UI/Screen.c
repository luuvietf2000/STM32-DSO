#include "UiControllerTask.h"
#include "Screen.h"
#include "Title/Title.h"
#include "MenuScreen.h"
#include "Divider/Divider.h"
#include "Content/MenuContent/MenuContent.h"

//----------------------------------------------------------------------------------------------------------//

//----------------------------------------------------------------------------------------------------------//

void ScreenControllerSetCallback(void (*callback)(UiControllerEvent key)){
	UiControllerSetEventCallback(callback);
}

void ScreentInit(){
	MenuBackgroundInit();
	TitleInit(SCREEN_TITLE_CONTENT_DEFFAULT);
	DividerInit();
	MenuContentInit();
	ScreenControllerSetCallback(MenuContentController);
}
