#include "UiControllerTaskQueue.h"
#include "UiControllerTaskConf.h"
#include "UiControllerTaskWaveformQueue.h"

//----------------------------------------------------------------------------------------------------------//
static UiControllerMsg pool[UI_CONTROLLER_TASK_QUEUE_LENGTH];
static QueueHandle_t ready;
static QueueHandle_t free;
//----------------------------------------------------------------------------------------------------------//
static BaseType_t UiControllerFreeQueuePush(UiControllerMsg *msg, TickType_t tick);
static BaseType_t UiControllerFreeQueuePop(UiControllerMsg **msg, TickType_t tick);
static BaseType_t UiControllerReadyQueuePush(UiControllerMsg *msg, TickType_t tick);
static BaseType_t UiControllerReadyQueuePop(UiControllerMsg **msg, TickType_t tick);
static BaseType_t UiControllerFreeQueuePopIsrContext(UiControllerMsg **msg, BaseType_t *priority);
static BaseType_t UiControllerReadyQueuePushIsrContent(UiControllerMsg *msg, BaseType_t *priority);
//----------------------------------------------------------------------------------------------------------//
void UiControllerQueueInit(){
    ready = xQueueCreate(UI_CONTROLLER_TASK_QUEUE_LENGTH, sizeof(UiControllerMsg*));
    free = xQueueCreate(UI_CONTROLLER_TASK_QUEUE_LENGTH, sizeof(UiControllerMsg*));
    for (size_t i = 0; i < UI_CONTROLLER_TASK_QUEUE_LENGTH; i++){
        UiControllerFreeQueuePush(&pool[i], 0);
    }
}

void UiControllerPushUpdateMsgIsrContext(){
    UiControllerMsg *msg;
    BaseType_t priority = pdFALSE;
    if(UiControllerFreeQueuePopIsrContext(&msg, &priority) != pdPASS)
    	return;
    msg->type = UI_CONTROLLER_MSG_UPDATE;
    UiControllerReadyQueuePushIsrContent(msg, &priority);
    portYIELD_FROM_ISR(priority);

}

void UiControllerPushKeyBoardControlMsg(KeyBoardInputState key){
	UiControllerContent param = {
		.keyBoardControlKey = {
			.key = key
		}
	};
	UiControllerMsgSend(&param, UI_CONTROLLER_MSG_KEYBOARD_CONTROL, UI_CONTROLLER_TASK_TIME_FOREVER);
}

void UiControllerMsgRead(void (*callback)(UiControllerMsg *msg), TickType_t tick){
    UiControllerMsg *msg;
    if(UiControllerReadyQueuePop(&msg, tick) != pdPASS)
    	return;
    callback(msg);
    UiControllerFreeQueuePush(msg, tick);
}

void UiControllerMsgSend(UiControllerContent *arg, UiControllerMsgType type, TickType_t tick){
    UiControllerMsg *msg;
    if(UiControllerFreeQueuePop(&msg, tick) != pdPASS)
    	return;
    msg->type = type;
    msg->param = *arg;
    UiControllerReadyQueuePush(msg, tick);
}

static BaseType_t  UiControllerFreeQueuePush(UiControllerMsg *msg, TickType_t tick){
	return xQueueSend(free, &msg, tick);
}

static BaseType_t  UiControllerFreeQueuePop(UiControllerMsg **msg, TickType_t tick){
	return xQueueReceive(free, msg, tick);
}

static BaseType_t  UiControllerReadyQueuePush(UiControllerMsg *msg, TickType_t tick){
	return xQueueSend(ready, &msg, tick);
}

static BaseType_t  UiControllerReadyQueuePop(UiControllerMsg **msg, TickType_t tick){
    return xQueueReceive(ready, msg, tick);
}

static BaseType_t UiControllerFreeQueuePopIsrContext(UiControllerMsg **msg, BaseType_t *priority){
	return xQueueReceiveFromISR(free, msg, priority);
}

static BaseType_t UiControllerReadyQueuePushIsrContent(UiControllerMsg *msg, BaseType_t *priority){
	return xQueueSendFromISR(ready, &msg, priority);
}
