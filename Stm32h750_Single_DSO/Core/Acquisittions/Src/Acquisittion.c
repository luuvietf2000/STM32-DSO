#include "Acquisittion.h"
#include "stm32h7xx_hal.h"

#include "AcquisittionConf.h"
//---------------------------------------------------------------------------//

#define ACQUISITTION_PARTITION_COUNT                         				2

#define ACQUISITTION_SIGNAL_SAMPLER_PARTITION_SIZE           				\
		(ACQUISITTION_SIGNAL_SAMPLER_BUFFER_LENGTH / ACQUISITTION_PARTITION_COUNT)

#define ACQUISITTION_JOYSTICK_SAMPLER_PARTITION_SIZE         				\
		(ACQUISITTION_JOYSTICK_SAMPLER_BUFFER_LENGTH / ACQUISITTION_PARTITION_COUNT)

#define ACQUISITTION_FIRST_HALF_INDEX                        				0
#define ACQUISITTION_SECOND_HALF_INDEX                        				1

//---------------------------------------------------------------------------//

/**
 * @brief Signal sampler resources.
 * Includes ADC handle, DMA buffer and user callback.
 */
static ADC_HandleTypeDef *signalSamplerAdc;

__attribute__((section(".dma_buffer"), aligned(32)))
static uint16_t signalSamplerBuffer[ACQUISITTION_SIGNAL_SAMPLER_BUFFER_LENGTH];

static void (*signalSamplerCallback)(uint16_t *ptr, uint32_t size) = NULL;

//------------------------------------------//

/**
 * @brief Joystick sampler resources.
 * Includes ADC handle, DMA buffer and user callback.
 */
static ADC_HandleTypeDef *joystickSamplerAdc;

__attribute__((section(".dma_buffer")))
static uint8_t joystickSamplerBuffer[ACQUISITTION_JOYSTICK_SAMPLER_BUFFER_LENGTH];

static void (*joystickSamplerCallback)(uint8_t *ptr, uint16_t size) = NULL;

//---------------------------------------------------------------------------//

static void AcquisittionTriggerCallback(ADC_HandleTypeDef *hadc, uint8_t partition);

//---------------------------------------------------------------------------//

/**
 * @brief Signal Sampler API
 */

void SignalSamplerInit(ADC_HandleTypeDef *_adc){
    signalSamplerAdc = _adc;
}

void SignalSamplerSetupCallback(void (*functionCallback)(uint16_t *ptr, uint32_t size)){
    signalSamplerCallback = functionCallback;
}

HAL_StatusTypeDef SignalSamplerStart(){
    return HAL_ADC_Start_DMA(
        signalSamplerAdc,
        (uint32_t*)signalSamplerBuffer,
        ACQUISITTION_SIGNAL_SAMPLER_BUFFER_LENGTH
    );
}

void SignalSamplerStop(){
    HAL_ADC_Stop_DMA(signalSamplerAdc);
}

//------------------------------------------//

/**
 * @brief Joystick Sampler API
 */

void JoystickSamplerInit(ADC_HandleTypeDef *_adc){
    joystickSamplerAdc = _adc;
}

void JoystickSamplerSetupCallback(void (*functionCallback)(uint8_t *ptr, uint16_t size)){
    joystickSamplerCallback = functionCallback;
}

HAL_StatusTypeDef JoystickSamplerStart(){
    return HAL_ADC_Start_DMA(
        joystickSamplerAdc,
        (uint32_t*)joystickSamplerBuffer,
        ACQUISITTION_JOYSTICK_SAMPLER_BUFFER_LENGTH
    );
}

void JoystickSamplerStop(){
    HAL_ADC_Stop_DMA(joystickSamplerAdc);
}

//------------------------------------------//

/**
 * @brief Trigger when ADC conversion reaches half-transfer or transfer-complete.
 *
 * Calls the corresponding sampler callback when half of the DMA buffer
 * or the entire DMA buffer has been filled.
 */

static void AcquisittionTriggerCallback(ADC_HandleTypeDef *hadc, uint8_t partition){
    if(hadc == signalSamplerAdc){
        if(signalSamplerCallback == NULL)
        	return;
        uint32_t offset = partition * ACQUISITTION_SIGNAL_SAMPLER_PARTITION_SIZE;
		signalSamplerCallback(
			signalSamplerBuffer + offset,
			ACQUISITTION_SIGNAL_SAMPLER_PARTITION_SIZE
		);
    }
    else if(hadc == joystickSamplerAdc){
        if(joystickSamplerCallback == NULL)
        	return;
        uint32_t offset = partition * ACQUISITTION_JOYSTICK_SAMPLER_PARTITION_SIZE;
		joystickSamplerCallback(
			joystickSamplerBuffer + offset,
			ACQUISITTION_JOYSTICK_SAMPLER_PARTITION_SIZE
		);
    }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc){
	AcquisittionTriggerCallback(hadc, ACQUISITTION_SECOND_HALF_INDEX);
}

void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *hadc){
	AcquisittionTriggerCallback(hadc, ACQUISITTION_FIRST_HALF_INDEX);
}

//---------------------------------------------------------------------------//
