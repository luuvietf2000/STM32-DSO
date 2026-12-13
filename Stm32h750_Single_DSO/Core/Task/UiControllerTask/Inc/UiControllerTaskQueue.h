#ifndef TASK_UICONTROLLERTASK_INC_UICONTROLLERTASKQUEUE_H_
#define TASK_UICONTROLLERTASK_INC_UICONTROLLERTASKQUEUE_H_

#include "MainScreen.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "KeyBoardTask.h"
//----------------------------------------------------------------------------------------------------------//
#define UI_CONTROLLER_TASK_TIME_FOREVER															portMAX_DELAY
#define UI_CONTROLLER_TASK_TIME_NONE															0
//----------------------------------------------------------------------------------------------------------//

typedef enum{
	UI_CONTROLLER_MSG_KEYBOARD_CONTROL,
	UI_CONTROLLER_MSG_UPDATE
} UiControllerMsgType;
//----------------------------------------------------------------------------------------------------------//

typedef struct{
	KeyBoardInputState key;
} UiControllerKeyBoardControlContent;

typedef union{
	UiControllerKeyBoardControlContent keyBoardControlKey;
} UiControllerContent;

typedef struct{
	UiControllerMsgType type;
	UiControllerContent param;
} UiControllerMsg;
//----------------------------------------------------------------------------------------------------------//
void UiControllerQueueInit();
void UiControllerPushUpdateMsgIsrContext();
void UiControllerPushKeyBoardControlMsg(KeyBoardInputState key);
void UiControllerMsgSend(UiControllerContent *arg, UiControllerMsgType type, TickType_t tick);
void UiControllerMsgRead(void (*callback)(UiControllerMsg *msg), TickType_t tick);
#endif /* TASK_UICONTROLLERTASK_INC_UICONTROLLERTASKQUEUE_H_ */
