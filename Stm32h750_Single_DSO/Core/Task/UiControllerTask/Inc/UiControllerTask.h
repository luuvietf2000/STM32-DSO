#ifndef TASK_UICONTROLLERTASK_INC_UICONTROLLERTASK_H_
#define TASK_UICONTROLLERTASK_INC_UICONTROLLERTASK_H_

#include "UiControllerTaskQueue.h"
#include "KeyBoardTask.h"
//----------------------------------------------------------------------------------------------------------//
typedef enum{
	UI_CONTROLLER_EVENT_KEYBOARD_NONE										= KEY_BOARD_VR_NONE,
	UI_CONTROLLER_EVENT_KEYBOARD_LEFT,
	UI_CONTROLLER_EVENT_KEYBOARD_RIGHT,
	UI_CONTROLLER_EVENT_KEYBOARD_UP,
	UI_CONTROLLER_EVENT_KEYBOARD_DOWN,
	UI_CONTROLLER_EVENT_KEYBOARD_ENTER,
	UI_CONTROLLER_EVENT_UPDATE
} UiControllerEvent;

typedef enum {
    UI_CONTROLLER_UPDATE_DISABLE,
    UI_CONTROLLER_UPDATE_ENABLE
} UiControllerUpdateEnable;
//----------------------------------------------------------------------------------------------------------//

void UiControllerTaskInit();
void UiControllerTaskHandle(UiControllerMsg *msg);
void UiControllerSetEventCallback(void (*callback)(UiControllerEvent event));
void UiControllerUpdateEnableState(UiControllerUpdateEnable state);
#endif /* TASK_UICONTROLLERTASK_INC_UICONTROLLERTASK_H_ */
