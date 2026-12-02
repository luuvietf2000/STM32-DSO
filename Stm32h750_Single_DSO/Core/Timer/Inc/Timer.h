#ifndef TIMER_INC_TIMER_H_
#define TIMER_INC_TIMER_H_

#include "stm32h7xx_hal.h"

//----------------------------------------------------------------------------------------------------------//
void TimerUpdateUiInit(TIM_HandleTypeDef *_timer);
HAL_StatusTypeDef TimerUpdateUiStart(void);
HAL_StatusTypeDef TimerUpdateUiStop(void);
void TimerSetUpdateUiCallback(void (*callback)(TIM_HandleTypeDef *htim));
//-------------------------------------------------//
void TimerTriggerAdcInit(TIM_HandleTypeDef *_timer);
HAL_StatusTypeDef TimerTriggerAdcStart(void);
HAL_StatusTypeDef TimerTriggerAdcStop(void);
//-------------------------------------------------//
void TimerTriggerJoystickInit(TIM_HandleTypeDef *_timer);
HAL_StatusTypeDef TimerTriggerJoystickStart(void);
HAL_StatusTypeDef TimerTriggerJoystickStop(void);
//----------------------------------------------------------------------------------------------------------//
#endif /* TIMER_INC_TIMER_H_ */
