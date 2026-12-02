#ifndef ACQUISITTIONS_INC_ACQUISITTION_H_
#define ACQUISITTIONS_INC_ACQUISITTION_H_

#include "stdint.h"
#include "stm32h7xx_hal.h"
//---------------------------------------------------------------------------//
void SignalSamplerInit(ADC_HandleTypeDef *_adc);
void SignalSamplerSetupCallback(void (*functionCallback)(uint16_t *ptr, uint32_t size));
HAL_StatusTypeDef SignalSamplerStart();
void SignalSamplerStop();
//-------------------------------------------------//
void JoystickSamplerInit(ADC_HandleTypeDef *_adc);
void JoystickSamplerSetupCallback(void (*functionCallback)(uint8_t *ptr, uint16_t size));
HAL_StatusTypeDef JoystickSamplerStart();
void JoystickSamplerStop();
//---------------------------------------------------------------------------//

#endif /* ACQUISITTIONS_INC_ACQUISITTION_H_ */
