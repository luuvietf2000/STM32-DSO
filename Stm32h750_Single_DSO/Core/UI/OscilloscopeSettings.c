#include "OscilloscopeSettings.h"
#include "UiConfig.h"

//----------------------------------------------------------------------------------------------------------//
static uint32_t voltPerDivValue;
static uint32_t timePerDivValue;
static TriggerEdgeOscilloscope triggerEdgeValue;
static TriggerModeOscilloscope triggerModeValue;
static uint32_t triggerLevel;
static uint32_t voltageStart;
static AcquisittionOscilloscope acquisitionState;
//----------------------------------------------------------------------------------------------------------//

/* Acquisittion State */
void DsoSettingsSetAcquisitionState(AcquisittionOscilloscope state) {
    acquisitionState = state;
}

AcquisittionOscilloscope DsoSettingsGetAcquisitionState(void) {
    return acquisitionState;
}

/* Voltage Per Division */
void DsoSettingsSetVoltPerDiv(uint32_t value) {
    voltPerDivValue = value;
}

uint32_t DsoSettingsGetVoltPerDiv(void) {
    return voltPerDivValue;
}

/* Time Per Division */
void DsoSettingsSetTimePerDiv(uint32_t value) {
    timePerDivValue = value;
}

uint32_t DsoSettingsGetTimePerDiv(void) {
    return timePerDivValue;
}

/* Trigger Edge */
void DsoSettingsSetTriggerEdge(TriggerEdgeOscilloscope value) {
    triggerEdgeValue = value;
}

TriggerEdgeOscilloscope DsoSettingsGetTriggerEdge(void) {
    return triggerEdgeValue;
}

/* Trigger Mode */
void DsoSettingsSetTriggerMode(TriggerModeOscilloscope value) {
    triggerModeValue = value;
}

TriggerModeOscilloscope DsoSettingsGetTriggerMode(void) {
    return triggerModeValue;
}

/* Voltage Level */
void DsoSettingsSetTriggerLevel(uint32_t value) {
    triggerLevel = value;
}

uint32_t DsoSettingsGetTriggerLevel(void) {
    return triggerLevel;
}

/* Voltage Start */
void DsoSettingsSetVoltageStart(uint32_t value) {
    voltageStart = value;
}

uint32_t DsoSettingsGetVoltageStart(void) {
    return voltageStart;
}
