#ifndef UI_OSCILLOSCOPESETTINGS_H_
#define UI_OSCILLOSCOPESETTINGS_H_

#include "stdint.h"
#include "OscilloscopeSettings.h"

//----------------------------------------------------------------------------------------------------------//
typedef enum{
    OSCILLOSCOPE_TRIGGER_MODE_AUTO,
    OSCILLOSCOPE_TRIGGER_MODE_NORMAL,
    OSCILLOSCOPE_TRIGGER_MODE_SINGLE
} TriggerModeOscilloscope;

typedef enum{
    OSCILLOSCOPE_TRIGGER_EDGE_RISING,
    OSCILLOSCOPE_TRIGGER_EDGE_FALLING,
    OSCILLOSCOPE_TRIGGER_EDGE_RISING_FALLING
} TriggerEdgeOscilloscope;

typedef enum {
    OSCILLOSCOPE_ACQUISITION_STATE_STOPPED,
    OSCILLOSCOPE_ACQUISITION_STATE_RUNNING,
    OSCILLOSCOPE_ACQUISITION_STATE_WAITING_TRIGGER,
    OSCILLOSCOPE_ACQUISITION_STATE_TRIGGERED,
    OSCILLOSCOPE_ACQUISITION_STATE_COMPLETE
} AcquisittionOscilloscope;

//----------------------------------------------------------------------------------------------------------//

void DsoSettingsSetAcquisitionState(AcquisittionOscilloscope state);
AcquisittionOscilloscope DsoSettingsGetAcquisitionState(void);

void DsoSettingsSetVoltPerDiv(uint32_t value);
uint32_t DsoSettingsGetVoltPerDiv(void);

void DsoSettingsSetTimePerDiv(uint32_t value);
uint32_t DsoSettingsGetTimePerDiv(void);

void DsoSettingsSetTriggerEdge(TriggerEdgeOscilloscope value);
TriggerEdgeOscilloscope DsoSettingsGetTriggerEdge(void);

void DsoSettingsSetTriggerMode(TriggerModeOscilloscope value);
TriggerModeOscilloscope DsoSettingsGetTriggerMode(void);

void DsoSettingsSetTriggerLevel(uint32_t value);
uint32_t DsoSettingsGetTriggerLevel(void);

void DsoSettingsSetVoltageStart(uint32_t value);
uint32_t DsoSettingsGetVoltageStart(void);

#endif /* UI_OSCILLOSCOPESETTINGS_H_ */
