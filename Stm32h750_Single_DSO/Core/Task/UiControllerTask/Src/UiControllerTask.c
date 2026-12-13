#include "UiControllerTask.h"
#include "UiControllerTaskWaveformQueue.h"
#include "Benchmark.h"
#include "KeyBoardTask.h"
#include "Timer.h"

//----------------------------------------------------------------------------------------------------------//
static void (*keyBoardCallback)(KeyBoardInputState key);
static void (*UpdateCallback)();
//----------------------------------------------------------------------------------------------------------//
static void UiControllerKeyBoardMsgQueueHandle(UiControllerMsg *msg);
static void UiControllerUpdateMsgQueueHandle(UiControllerMsg *msg);
//----------------------------------------------------------------------------------------------------------//
void UiControllerTaskHandle(UiControllerMsg *msg){
	switch(msg->type){
		case UI_CONTROLLER_MSG_KEYBOARD_CONTROL:
			break;
		case UI_CONTROLLER_MSG_UPDATE:
			break;
		default:
			break;
	}
}

void UiControllerTaskInit(){
	TimerSetUpdateUiCallback(UiControllerPushUpdateMsgIsrContext);
	KeyBoardSetKeyEventCallback(UiControllerPushKeyBoardControlMsg);
}

void UiControllerSetKeyBoardCallback(void (*callback)(KeyBoardInputState key)){
	keyBoardCallback = callback;
}

void UiControllerUpdateCallback(void (*callback)()){
	UpdateCallback = callback;
}

static void UiControllerKeyBoardMsgQueueHandle(UiControllerMsg *msg){
	if(keyBoardCallback == NULL)
		return;
	keyBoardCallback(msg->param.keyBoardControlKey.key);
}
static void UiControllerUpdateMsgQueueHandle(UiControllerMsg *msg){
	if(UpdateCallback == NULL)
		return;
	UpdateCallback();
}

