#ifndef TASK_KEYBOARDTASK_INC_KEYBOARDTASK_H_
#define TASK_KEYBOARDTASK_INC_KEYBOARDTASK_H_

#include "FreeRTOS.h"
#include "KeyBoardConf.h"
#include "stm32h7xx_hal.h"

//---------------------------------------------------------------------------//
#define KEY_BOARD_TIME_FOREVERT												portMAX_DELAY
#define KEY_BOARD_TIME_NONE													0

#define KEY_BOARD_JOYSTICK_ADC_MIN_THRESHOLD           						(KEY_BOARD_JOYSTICK_ADC_CENTER - KEY_BOARD_JOYSTICK_ADC_DEAD_ZONE)
#define KEY_BOARD_JOYSTICK_ADC_MAX_THRESHOLD           						(KEY_BOARD_JOYSTICK_ADC_CENTER + KEY_BOARD_JOYSTICK_ADC_DEAD_ZONE)
//---------------------------------------------------------------------------//

typedef enum{
	KEY_BOARD_VR_NONE,
	KEY_BOARD_VR_LEFT,
	KEY_BOARD_VR_RIGHT,
	KEY_BOARD_VR_DOWN,
	KEY_BOARD_VR_UP,
	KEY_BOARD_SWITCH_ENTER
} KeyBoardInputState;

//---------------------------------------------------------------------------//

typedef struct{
	KeyBoardInputState key;
	GPIO_TypeDef *port;
	uint16_t pin;
	uint8_t pressDurationCount;
	GPIO_PinState state;
} KeyBoardSwitchConfig;

//---------------------------------------------------------------------------//
void KeyBoardInit();
void xKeyBoardTaskHandle();
void KeyBoardAddSwitchConfig(KeyBoardSwitchConfig *config, uint16_t size);
void KeyBoardSetKeyEventCallback(void (*callback) (KeyBoardInputState key));
#endif /* TASK_KEYBOARDTASK_INC_KEYBOARDTASK_H_ */
