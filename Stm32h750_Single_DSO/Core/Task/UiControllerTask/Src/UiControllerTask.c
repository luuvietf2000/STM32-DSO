#include "UiControllerTask.h"
#include "UiControllerTaskWaveformQueue.h"
#include "Benchmark.h"
#include "KeyBoardTask.h"
#include "Timer.h"

//----------------------------------------------------------------------------------------------------------//
static void (*eventCallback)(UiControllerEvent event);
//----------------------------------------------------------------------------------------------------------//
static void UiControllerInvokeEventCallback(UiControllerEvent event);
//----------------------------------------------------------------------------------------------------------//
void UiControllerTaskHandle(UiControllerMsg *msg){
	switch(msg->type){
		case UI_CONTROLLER_MSG_KEYBOARD_CONTROL:
			UiControllerInvokeEventCallback((UiControllerEvent) msg->param.keyBoardControlKey.key);
			break;
		case UI_CONTROLLER_MSG_UPDATE:
			UiControllerInvokeEventCallback(UI_CONTROLLER_EVENT_UPDATE);
			break;
		default:
			break;
	}
}


void UiControllerTaskInit(){
	TimerSetUpdateUiCallback(UiControllerPushUpdateMsgIsrContext);
	KeyBoardSetKeyEventCallback(UiControllerPushKeyBoardControlMsg);
	UiControllerQueueInit();
}


void UiControllerSetEventCallback(void (*callback)(UiControllerEvent event)){
	eventCallback = callback;
}

static void UiControllerInvokeEventCallback(UiControllerEvent event){
	if(eventCallback == NULL)
		return;
	eventCallback(event);
}


