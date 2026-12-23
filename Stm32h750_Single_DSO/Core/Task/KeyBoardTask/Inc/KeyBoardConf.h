#ifndef TASK_KEYBOARDTASK_INC_KEYBOARDCONF_H_
#define TASK_KEYBOARDTASK_INC_KEYBOARDCONF_H_

//---------------------------------------------------------------------------//
#define KEY_BOARD_JOYSTICK_ADC_CENTER                  						128U
#define KEY_BOARD_JOYSTICK_ADC_DEAD_ZONE               						32U
#define KEY_BOARD_JOYSTICK_DIRECTION_CONFIRM_COUNT							150
#define KEY_BOARD_SWITCH_CONFIRM_COUNT										15
#define KEY_BOARD_JOYSTICK_VRX_DIRECTION_RANK								0
#define KEY_BOARD_JOYSTICK_VRY_DIRECTION_RANK								1
#define KEY_BOARD_SWITCH_LENGTH												1
#define KEY_BOARD_SWITCH_ACTIVE												KEY_BOARD_SWITCH_ACTIVE_LOW
#define KEY_BOARD_SWITCH_ACTIVE_LOW											GPIO_PIN_RESET
#define KEY_BOARD_SWITCH_ACTIVE_HIGH										GPIO_PIN_SET
#define KEY_BOARD_SWITCH_INACTIVE           								((GPIO_PinState)!KEY_BOARD_SWITCH_ACTIVE)
//---------------------------------------------------------------------------//

#endif /* TASK_KEYBOARDTASK_INC_KEYBOARDCONF_H_ */
