#include "StatusBar.h"
#include "GraphicsTextWidget.h"
#include <stdio.h>
#include <string.h>

//-----------------------------------------------------------------------------------------------------------------//

static const char *const acquisittionText[] = {
    ACQUISITTION_STATUS_TEXT_STOPPED_CONTENT,
    ACQUISITTION_STATUS_TEXT_RUNNING_CONTENT,
    ACQUISITTION_STATUS_TEXT_WAITING_TRIGGER_CONTENT,
    ACQUISITTION_STATUS_TEXT_TRIGGERED_CONTENT,
    ACQUISITTION_STATUS_TEXT_COMPLETE_CONTENT
};

static const char *const triggerModeTextState[] = {
    TRIGGER_MODE_TEXT_MODE_AUTO,
    TRIGGER_MODE_TEXT_MODE_NORMAL,
    TRIGGER_MODE_TEXT_MODE_SINGLE
};

static const char *const triggerEdgeTextState[] = {
    TRIGGER_EDGE_TEXT_MODE_RISING,
    TRIGGER_EDGE_TEXT_MODE_FALLING,
    TRIGGER_EDGE_TEXT_MODE_BOTH
};

//-----------------------------------------------------------------------------------------------------------------//

static void GetContentValuePerDiv(uint32_t value, char *buffer, uint16_t size, const char *uintText, const char *miniUintText);
static void GetContentVoltagePerDiv(uint32_t value);
static const char *GetContentAcquisittionStatus(AcquisittionOscilloscope state);
static const char *GetContentTriggerMode(TriggerModeOscilloscope state);
static const char *GetContentTriggerEdge(TriggerEdgeOscilloscope state);
static void DrawTextWidget(GraphicsTextWidget *widget, const char *text);
static void GetContentTimePerDiv(uint32_t value);

//-----------------------------------------------------------------------------------------------------------------//

void DrawTriggerLevelWidget(uint32_t level){
    char *buffer = triggerLevelText.content;
    strcpy(buffer, TRIGGER_LEVEL_TEXT_CONTENT_START);
    GetContentValuePerDiv(level, buffer + strlen(buffer), TRIGGER_LEVEL_TEXT_SIZE_CONTENT - strlen(buffer), TRIGGER_LEVEL_TEXT_CONTENT_VOLTAGE_UINT, TRIGGER_LEVEL_TEXT_CONTENT_MINI_VOLTAGE_UINT);
    GraphicsDrawTextWidget((GraphicsTextWidget*) &triggerLevelText);
}

void DrawTriggerEdgeWidget(TriggerEdgeOscilloscope state){
    const char *content = GetContentTriggerEdge(state);
    DrawTextWidget((GraphicsTextWidget*) &triggerEdgeText, content);
}

void UpdateAcquisittionStatusWidget(AcquisittionOscilloscope state){
    const char *text = GetContentAcquisittionStatus(state);
    GraphicsTextWidgetSetText((GraphicsTextWidget*) &acquisittionStatusText, text);
}

void DrawAcquisittionStatusWidget(AcquisittionOscilloscope state){
    const char *text = GetContentAcquisittionStatus(state);
    DrawTextWidget((GraphicsTextWidget*) &acquisittionStatusText, text);
}

void DrawTriggerModeWidget(TriggerModeOscilloscope state){
    const char *content = GetContentTriggerMode(state);
    DrawTextWidget((GraphicsTextWidget*) &triggerModeText, content);
}

static void DrawTextWidget(GraphicsTextWidget *widget, const char *text){
    snprintf(widget->content, widget->bufferSize, "%s", text);
    GraphicsDrawTextWidget(widget);
}

static const char *GetContentTriggerEdge(TriggerEdgeOscilloscope state){
    return triggerEdgeTextState[state];
}

static const char *GetContentTriggerMode(TriggerModeOscilloscope state){
    return triggerModeTextState[state];
}

static const char *GetContentAcquisittionStatus(AcquisittionOscilloscope state){
    return acquisittionText[state];
}

void DrawVoltageStartWidget(uint32_t value){
    char *buffer = voltageStartText.content;
    strcpy(buffer, VOLTAGE_START_TEXT_CONTENT_START);
    GetContentValuePerDiv(value, buffer + strlen(buffer), VOLTAGE_START_TEXT_SIZE_CONTENT - strlen(buffer), VOLTAGE_START_TEXT_CONTENT_VOLTAGE_UINT, VOLTAGE_START_TEXT_CONTENT_MINI_VOLTAGE_UINT);
    GraphicsDrawTextWidget((GraphicsTextWidget*) &voltageStartText);
}

void DrawTimePerDivWidget(uint32_t value){
    GetContentTimePerDiv(value);
    GraphicsDrawTextWidget((GraphicsTextWidget*) &timePerDivisionText);
}

static void GetContentTimePerDiv(uint32_t value){
    GetContentValuePerDiv(value, timePerDivisionText.content, TIME_PER_DIVISION_TEXT_SIZE_CONTENT, TIME_PER_DIVISION_TEXT_MINI_SECOND_UINT, TIME_PER_DIVISION_TEXT_MICRO_SECOND_UINT);
}

void DrawVoltagePerDivWidget(uint32_t value){
    GetContentVoltagePerDiv(value);
    GraphicsDrawTextWidget((GraphicsTextWidget*) &voltagePerDivisionText);
}

static void GetContentVoltagePerDiv(uint32_t value){
    GetContentValuePerDiv(value, voltagePerDivisionText.content, VOLTAGE_PER_DIVISION_TEXT_SIZE_CONTENT, VOLTAGE_PER_DIVISION_TEXT_VOLTAGE_UINT, VOLTAGE_PER_DIVISION_TEXT_MINI_VOLTAGE_UINT);
}

static void GetContentValuePerDiv(uint32_t value, char *buffer, uint16_t size, const char *uintText, const char *miniUintText){
    uint32_t displayValue;
    if(value < STATUS_BAR_LEVEL_UNIT){
        displayValue = value;
        snprintf(buffer, size, "%03lu%s", (unsigned long)displayValue, miniUintText);
    }else if(value % STATUS_BAR_LEVEL_UNIT == 0){
        displayValue = value / STATUS_BAR_LEVEL_UNIT;
        snprintf(buffer, size, "%03lu%s", (unsigned long)displayValue, uintText);
    }else{
        float displayFloat = (float)value / STATUS_BAR_LEVEL_UNIT;
        snprintf(buffer, size, "%04.2f%s", (double)displayFloat, uintText);
    }
}
