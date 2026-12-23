#include "UiControllerTask.h"
#include "UiControllerTaskWaveformQueue.h"
#include "Benchmark.h"
#include "KeyBoardTask.h"
#include "Timer.h"

//----------------------------------------------------------------------------------------------------------//
static void (*eventCallback)(UiControllerEvent event);
static UiControllerUpdateEnable updateEnableState;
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
	updateEnableState = UI_CONTROLLER_UPDATE_DISABLE;
	TimerSetUpdateUiCallback(UiControllerPushUpdateMsgIsrContext);
	KeyBoardSetKeyEventCallback(UiControllerPushKeyBoardControlMsg);
}

void UiControllerUpdateEnableState(UiControllerUpdateEnable state){
    if(state == UI_CONTROLLER_UPDATE_DISABLE && updateEnableState != UI_CONTROLLER_UPDATE_DISABLE){
        TimerUpdateUiStop();
        updateEnableState = UI_CONTROLLER_UPDATE_DISABLE;
    }else if(state == UI_CONTROLLER_UPDATE_ENABLE && updateEnableState != UI_CONTROLLER_UPDATE_ENABLE){
        TimerUpdateUiStart();
        updateEnableState = UI_CONTROLLER_UPDATE_ENABLE;
    }
}

void UiControllerSetEventCallback(void (*callback)(UiControllerEvent event)){
	eventCallback = callback;
}

static void UiControllerInvokeEventCallback(UiControllerEvent event){
	if(eventCallback == NULL)
		return;
	eventCallback(event);
}


