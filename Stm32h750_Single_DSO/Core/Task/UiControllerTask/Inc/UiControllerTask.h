#ifndef TASK_UICONTROLLERTASK_INC_UICONTROLLERTASK_H_
#define TASK_UICONTROLLERTASK_INC_UICONTROLLERTASK_H_

#include "UiControllerTaskQueue.h"
//----------------------------------------------------------------------------------------------------------//

//----------------------------------------------------------------------------------------------------------//
void UiControllerTaskInit();
void UiControllerTaskHandle(UiControllerMsg *msg);
void UiControllerSetKeyBoardCallback(void (*callback)(KeyBoardInputState key));
void UiControllerUpdateCallback(void (*callback)());
#endif /* TASK_UICONTROLLERTASK_INC_UICONTROLLERTASK_H_ */
