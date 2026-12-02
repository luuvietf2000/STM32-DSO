#include "Timer.h"

//----------------------------------------------------------------------------------------------------------//

/**
 * @brief Timer handles used for UI update, ADC triggering and joystick triggering.
 */
static TIM_HandleTypeDef *timerUpdateUi;
static TIM_HandleTypeDef *timerTriggerAdc;
static TIM_HandleTypeDef *timerTriggerJoystick;

/**
 * @brief Callback function invoked when the UI update timer period elapses.
 */
static void (*timerUpdateUiCallback)(TIM_HandleTypeDef *htim);
//----------------------------------------------------------------------------------------------------------//

/**
 * @brief UI Update Timer API
 */

void TimerUpdateUiInit(TIM_HandleTypeDef *_timer){
    timerUpdateUi = _timer;
}

HAL_StatusTypeDef TimerUpdateUiStart(void){
    return HAL_TIM_Base_Start_IT(timerUpdateUi);
}

HAL_StatusTypeDef TimerUpdateUiStop(void){
    return HAL_TIM_Base_Stop_IT(timerUpdateUi);
}

void TimerSetUpdateUiCallback(void (*callback)(TIM_HandleTypeDef *htim)){
    timerUpdateUiCallback = callback;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    if(htim == timerUpdateUi){
        if(timerUpdateUiCallback == NULL)
        	return;
        timerUpdateUiCallback(htim);
    }
}

//--------------------------------------------------------------------------//

/**
 * @brief ADC Trigger Timer API
 */

void TimerTriggerAdcInit(TIM_HandleTypeDef *_timer){
    timerTriggerAdc = _timer;
}

HAL_StatusTypeDef TimerTriggerAdcStart(void){
    return HAL_TIM_Base_Start(timerTriggerAdc);
}

HAL_StatusTypeDef TimerTriggerAdcStop(void){
    return HAL_TIM_Base_Stop(timerTriggerAdc);
}

//--------------------------------------------------------------------------//

/**
 * @brief Joystick Trigger Timer API
 */

void TimerTriggerJoystickInit(TIM_HandleTypeDef *_timer){
    timerTriggerJoystick = _timer;
}

HAL_StatusTypeDef TimerTriggerJoystickStart(void){
    return HAL_TIM_Base_Start(timerTriggerJoystick);
}

HAL_StatusTypeDef TimerTriggerJoystickStop(void){
    return HAL_TIM_Base_Stop(timerTriggerJoystick);
}

//----------------------------------------------------------------------------------------------------------//
