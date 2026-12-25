#include "MeasurementBar.h"
#include "stdio.h"

//-----------------------------------------------------------------------------------------------------//
static void SetVoltageDisplay(uint32_t value, char* buffer, uint16_t size, const char* keyworkStart);
static void UpdateVoltageWidget(uint32_t value, const GraphicsTextWidget *widget, uint32_t size, const char *contentStart);
static void DrawVoltageWidget(uint32_t value, const GraphicsTextWidget *widget, uint32_t size, const char *contentStart);
//-----------------------------------------------------------------------------------------------------//

void SetVoltageMinWidget(uint32_t value){
	UpdateVoltageWidget(value, &voltageMinText, VOLTAGE_MIN_TEXT_SIZE_CONTENT, VOLTAGE_MIN_TEXT_START_CONTENT);
}

void SetVoltageMaxWidget(uint32_t value){
	UpdateVoltageWidget(value, &voltageMaxText, VOLTAGE_MAX_TEXT_SIZE_CONTENT, VOLTAGE_MAX_TEXT_START_CONTENT);
}

void DrawVoltageMaxWidget(uint32_t value){
	DrawVoltageWidget(value, &voltageMaxText, VOLTAGE_MAX_TEXT_SIZE_CONTENT, VOLTAGE_MAX_TEXT_START_CONTENT);
}

void DrawVolateMinWidget(uint32_t value){
	DrawVoltageWidget(value, &voltageMinText, VOLTAGE_MIN_TEXT_SIZE_CONTENT, VOLTAGE_MIN_TEXT_START_CONTENT);
}

static void UpdateVoltageWidget(uint32_t value, const GraphicsTextWidget *widget, uint32_t size, const char *contentStart){
	char content[VOLTAGE_MAX_TEXT_SIZE_CONTENT];
	SetVoltageDisplay(
		value,
		content,
		size,
		contentStart
	);
	GraphicsTextWidgetSetText((GraphicsTextWidget*) widget, content);
}

static void DrawVoltageWidget(uint32_t value, const GraphicsTextWidget *widget, uint32_t size, const char *contentStart){
	SetVoltageDisplay(
		value,
		widget->content,
		size,
		contentStart
	);
	GraphicsDrawTextWidget((GraphicsTextWidget*) widget);
}

static void SetVoltageDisplay(uint32_t value, char* buffer, uint16_t size, const char* keyworkStart){
	if(value < VOLTAGE_LEVEL_UNIT){
		snprintf(buffer, size, "%s%03lu%s", keyworkStart, value, VOLTAGE_TEXT_CONTENT_MINI_VOLTAGE_UINT);
	} else{
		float valueDisplay = (float) value / VOLTAGE_LEVEL_UNIT;
		snprintf(buffer, size, "%s%04.2f%s", keyworkStart, valueDisplay, VOLTAGE_TEXT_CONTENT_VOLTAGE_UINT);
	}
}

