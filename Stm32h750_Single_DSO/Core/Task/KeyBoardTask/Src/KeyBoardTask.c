#include "KeyBoardTask.h"
#include "semphr.h"
#include "Acquisittion.h"
#include "Timer.h"
//---------------------------------------------------------------------------//
static StaticSemaphore_t staticSemaphore;
static SemaphoreHandle_t semaphore;
static volatile uint8_t *joystickPtr = NULL;
static volatile uint16_t joystickSize = 0;

static uint8_t joystickSampleCount = 0;
static KeyBoardInputState joystickDirectionOld = KEY_BOARD_VR_NONE;

static KeyBoardSwitchConfig switchConfig[KEY_BOARD_SWITCH_LENGTH];
static void (*KeyBoardKeyEventCallback) (KeyBoardInputState key);
//---------------------------------------------------------------------------//
static void JoystickSampleHalfReadyCallback(uint8_t *ptr, uint16_t size);
static void KeyBoardLock(uint32_t tick);
static void KeyBoardUnlockFromIsr();
static void JoystickConvertToKeyState();
static void JoystickConvertToSwitchState();
static KeyBoardInputState JoystickConvertAxis(uint8_t value, uint32_t noneThreshold, uint32_t lowerThreshold, uint32_t highThreshold);
static KeyBoardInputState KeyBoardIsJoystickDiagonal(KeyBoardInputState one, KeyBoardInputState two);
static void KeyBoardHasPendingRequest(KeyBoardInputState key);
//---------------------------------------------------------------------------//

void KeyBoardSetKeyEventCallback(void (*callback) (KeyBoardInputState key)){
	KeyBoardKeyEventCallback = callback;
}

static void KeyBoardHasPendingRequest(KeyBoardInputState key){
	if(KeyBoardKeyEventCallback == NULL || key == KEY_BOARD_VR_NONE)
		return;
	KeyBoardKeyEventCallback(key);
}

static void JoystickSampleHalfReadyCallback(uint8_t *ptr, uint16_t size){
	joystickPtr = ptr;
	joystickSize = size;
	KeyBoardUnlockFromIsr();
}

static void KeyBoardLock(uint32_t tick){
	xSemaphoreTake(semaphore, tick);
}

static void KeyBoardUnlockFromIsr(){
    BaseType_t higherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(
        semaphore,
        &higherPriorityTaskWoken
    );

    portYIELD_FROM_ISR(higherPriorityTaskWoken);
}

void KeyBoardInit(){
	semaphore = xSemaphoreCreateBinaryStatic(&staticSemaphore);
	//Register the callback for joystick sample processing.
	JoystickSamplerSetupCallback(JoystickSampleHalfReadyCallback);
	JoystickSamplerStart();
	TimerTriggerJoystickStart();
}

void xKeyBoardTaskHandle(){
	KeyBoardLock(KEY_BOARD_TIME_FOREVERT);
	JoystickConvertToKeyState();
	JoystickConvertToSwitchState();
}

static KeyBoardInputState JoystickConvertAxis(uint8_t value, uint32_t noneThreshold, uint32_t lowerThreshold, uint32_t highThreshold){
	if(value < KEY_BOARD_JOYSTICK_ADC_MIN_THRESHOLD)
		return lowerThreshold;
	else if(value > KEY_BOARD_JOYSTICK_ADC_MAX_THRESHOLD)
		return highThreshold;
	return noneThreshold;
}

static KeyBoardInputState KeyBoardIsJoystickDiagonal(KeyBoardInputState one, KeyBoardInputState two){
	if(one != KEY_BOARD_VR_NONE && two == KEY_BOARD_VR_NONE)
		return one;
	else if(one == KEY_BOARD_VR_NONE && two != KEY_BOARD_VR_NONE)
		return two;
	return KEY_BOARD_VR_NONE;
}

static void JoystickConvertToKeyState(){
	KeyBoardInputState one, two, filteredDirection;
	for(uint16_t i = 0; i < joystickSize; i += 2){
		one = JoystickConvertAxis(joystickPtr[i + KEY_BOARD_JOYSTICK_VRX_DIRECTION_RANK], KEY_BOARD_VR_NONE, KEY_BOARD_VR_LEFT, KEY_BOARD_VR_RIGHT);
		two = JoystickConvertAxis(joystickPtr[i + KEY_BOARD_JOYSTICK_VRY_DIRECTION_RANK], KEY_BOARD_VR_NONE, KEY_BOARD_VR_DOWN, KEY_BOARD_VR_UP);
		filteredDirection = KeyBoardIsJoystickDiagonal(one, two);
		if(filteredDirection == KEY_BOARD_VR_NONE){
			joystickSampleCount = 0;
			joystickDirectionOld = KEY_BOARD_VR_NONE;
			continue;
		}
		if(filteredDirection != joystickDirectionOld){
			joystickDirectionOld = filteredDirection;
			joystickSampleCount = 0;
		} else{
			joystickSampleCount++;
			if(joystickSampleCount >= KEY_BOARD_JOYSTICK_DIRECTION_CONFIRM_COUNT){
				joystickSampleCount -= KEY_BOARD_JOYSTICK_DIRECTION_CONFIRM_COUNT;
				KeyBoardHasPendingRequest(joystickDirectionOld);
			}
		}
	}
}

void KeyBoardAddSwitchConfig(KeyBoardSwitchConfig *config, uint16_t size){
	for(uint16_t i = 0; i < size; i++)
		switchConfig[i] = config[i];
}

static void JoystickConvertToSwitchState(){
	GPIO_PinState state;
	KeyBoardSwitchConfig *config;
	for(uint16_t i = 0; i < KEY_BOARD_SWITCH_LENGTH; i++){
		config = switchConfig + i;
		state = HAL_GPIO_ReadPin(config->port, config->pin);
		if(state == KEY_BOARD_SWITCH_ACTIVE){
			if(state == config->state && config->pressDurationCount >= KEY_BOARD_SWITCH_CONFIRM_COUNT){
				config->pressDurationCount -= KEY_BOARD_SWITCH_CONFIRM_COUNT;
				KeyBoardHasPendingRequest(config->key);
			} else if(state != config->state){
				config->pressDurationCount = 0;
				config->state = KEY_BOARD_SWITCH_ACTIVE;
			}
			config->pressDurationCount++;
		} else{
			config->pressDurationCount = 0;
			config->state = KEY_BOARD_SWITCH_INACTIVE;
		}
	}
}
