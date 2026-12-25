#include "MainScreen.h"
#include "GraphicsRectangleWidget.h"
#include "OscilloscopeSettings.h"
#include "Controller.h"
#include "Waveform/WaveformConfig.h"
#include "Dso_Core_Acquisittion_Buffer.h"
#include "Timer.h"
#include "Acquisittion.h"
//----------------------------------------------------------------------------------------------------------//

//----------------------------------------------------------------------------------------------------------//
static const GraphicsRectangleWidget background = {
	.x = MAIN_SCREEN_X,
	.y = MAIN_SCREEN_Y,
	.width = MAIN_SCREEN_WIDTH,
	.height = MAIN_SCREEN_HEIGHT,
	.borderWidth = MAIN_SCREEN_OUTLINE,
	.borderColor = MAIN_SCREEN_BACKGROUND_COLOR,
	.color = MAIN_SCREEN_BACKGROUND_COLOR
};
static void (*screenExitCallback) ();
static GraphicsPoint waveformPoint[WAVEFORM_CONTENT_LENGHT];
static uint32_t voltageMax;
static uint32_t voltageMin;
//----------------------------------------------------------------------------------------------------------//
static void WaveformShow();
static void UpdateMeasurementBarWidget(uint32_t *currentValue, uint32_t newValue, void (*callback) (uint32_t value));
static void MainScreenRunningController(UiControllerEvent event);
static void MainScreenStoppedController(UiControllerEvent event);
static void MainScreenRunningToStoppedHandler();
static void MainScreenStoppedToRunningHandler();
static void MainScreenParameterSetup();
static void WaveformRequestUpdate();
static void MainScreenSetAcquisitionState(AcquisittionOscilloscope state, UiControllerUpdateEnable updateState, void (*callback)(UiControllerEvent event));
//----------------------------------------------------------------------------------------------------------//

void MainScreenSetExitCallback(void (*callback)(void)){
    screenExitCallback = callback;
}

static void MeasurementBarShow(){
	voltageMax = VOLTAGE_MAX_DEFFAULT;
	voltageMin = VOLTAGE_MIN_DEFFAULT;
	DrawVoltageMaxWidget(voltageMax);
	DrawVolateMinWidget(voltageMin);
}

static void StatusBarShow(){
	DrawVoltagePerDivWidget(DsoSettingsGetVoltPerDiv());
	DrawTimePerDivWidget(DsoSettingsGetTimePerDiv());
	DrawVoltageStartWidget(DsoSettingsGetVoltageStart());
	DrawTriggerModeWidget(DsoSettingsGetTriggerMode());
	DrawAcquisittionStatusWidget(DsoSettingsGetAcquisitionState());
	DrawTriggerEdgeWidget(DsoSettingsGetTriggerEdge());
	DrawTriggerLevelWidget(DsoSettingsGetTriggerLevel());
}

static void MainScreenSetAcquisitionState(AcquisittionOscilloscope state, UiControllerUpdateEnable updateState, void (*callback)(UiControllerEvent event)){
    DsoSettingsSetAcquisitionState(state);
    UpdateAcquisittionStatusWidget(state);
    UiControllerUpdateEnableState(updateState);
    ControllerSetCallback(callback);
}

static void MainScreenRunningToStoppedHandler(void){
	MainScreenSetAcquisitionState(
		OSCILLOSCOPE_ACQUISITION_STATE_STOPPED,
		UI_CONTROLLER_UPDATE_DISABLE,
		MainScreenStoppedController
	);
}
static void MainScreenStoppedToRunningHandler(void){
    MainScreenSetAcquisitionState(
    	OSCILLOSCOPE_ACQUISITION_STATE_RUNNING,
		UI_CONTROLLER_UPDATE_ENABLE,
		MainScreenRunningController
	);
}

static void UpdateMeasurementBarWidget(uint32_t *currentValue, uint32_t newValue, void (*callback) (uint32_t value)){
    if (*currentValue == newValue)
        return;
    *currentValue = newValue;
    callback(newValue);
}
static void WaveformRequestUpdate(){
	uint32_t max, min;
	DsoCoreProcessAcquisitionBufferChunk(waveformPoint, &max, &min);
	if(DSO_CORE_PROCESS_ACQUISITION_BUFFER_CHUNK_FAILED)
		return;
	WaveformUpdate(waveformPoint, WAVEFORM_CONTENT_LENGHT);
	UpdateMeasurementBarWidget(&voltageMax, max, SetVoltageMaxWidget);
	UpdateMeasurementBarWidget(&voltageMin, min, SetVoltageMinWidget);
}

static void MainScreenRunningController(UiControllerEvent event){
	switch(event){
		case UI_CONTROLLER_EVENT_KEYBOARD_LEFT:
			screenExitCallback();
			break;
		case UI_CONTROLLER_EVENT_KEYBOARD_ENTER:
			MainScreenRunningToStoppedHandler();
			break;
		case UI_CONTROLLER_EVENT_UPDATE:
			WaveformRequestUpdate();
			break;
		default:
			break;
	}
}

static void MainScreenStoppedController(UiControllerEvent event){
	switch(event){
		case UI_CONTROLLER_EVENT_KEYBOARD_ENTER:
			MainScreenStoppedToRunningHandler();
			break;
		default:
			break;
	}
}

static void MainScreenParameterSetup(){
	DsoSettingsSetAcquisitionState(OSCILLOSCOPE_ACQUISITION_STATE_RUNNING);
}

static void WaveformShow(){
	WaveformInit();
	uint32_t start = DsoSettingsGetVoltageStart();
	uint32_t voltage = DsoSettingsGetVoltPerDiv();
	DsoCoreAcquisittionSetLimitVoltage(
		DSO_CORE_ACQUISITTION_GET_VALUE_MAX(start, voltage),
		start
	);
}

void MainScrrenInit(){
	MainScreenParameterSetup();
	GraphicsDrawRectangleWidget((GraphicsRectangleWidget*) &background);
	WaveformShow();
	StatusBarShow();
	MeasurementBarShow();
	ControllerSetCallback(MainScreenRunningController);
	UiControllerUpdateEnableState(UI_CONTROLLER_UPDATE_ENABLE);
	SignalSamplerStart();
	TimerTriggerAdcStart();
}
