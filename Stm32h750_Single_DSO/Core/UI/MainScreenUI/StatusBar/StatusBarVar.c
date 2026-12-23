#include "StatusBarVar.h"

//-----------------------------------------------------------------------------------------------------------------//

static char voltagePerDivisionTextContent[VOLTAGE_PER_DIVISION_TEXT_SIZE_CONTENT];
static char timePerDivisionTextContent[TIME_PER_DIVISION_TEXT_SIZE_CONTENT];
static char acquisittionTextContent[ACQUISITION_TEXT_SIZE_CONTENT];
static char voltageTextContent[VOLTAGE_START_TEXT_SIZE_CONTENT];
static char triggerModeContent[TRIGGER_MODE_TEXT_SIZE_CONTENT];
static char triggerEdgeContent[TRIGGER_EDGE_TEXT_SIZE_CONTENT];
static char triggerLevelContent[TRIGGER_LEVEL_TEXT_SIZE_CONTENT];

const GraphicsTextWidget voltagePerDivisionText = {
	.alignment = VOLTAGE_PER_DIVISION_TEXT_WIDGET_ALIGNMENT,
	.x = VOLTAGE_PER_DIVISION_TEXT_WIDGET_X,
	.y = VOLTAGE_PER_DIVISION_TEXT_WIDGET_Y,
	.width = VOLTAGE_PER_DIVISION_TEXT_WIDGET_WIDTH,
	.height = VOLTAGE_PER_DIVISION_TEXT_WIDGET_HEIGHT,
	.background = VOLTAGE_PER_DIVISION_TEXT_WIDGET_BACKGROUND_COLOR,
	.textColor = VOLTAGE_PER_DIVISION_TEXT_WIDGET_FONT_COLOR,
	.fontPixel = VOLTAGE_PER_DIVISION_TEXT_WIDGET_FONT_SIZE,
	.content = voltagePerDivisionTextContent,
	.bufferSize = VOLTAGE_PER_DIVISION_TEXT_SIZE_CONTENT,
	.bufferSide = GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM

};

const GraphicsTextWidget timePerDivisionText = {
    .alignment = TIME_PER_DIVISION_TEXT_WIDGET_ALIGNMENT,
    .x = TIME_PER_DIVISION_TEXT_WIDGET_X,
    .y = TIME_PER_DIVISION_TEXT_WIDGET_Y,
    .width = TIME_PER_DIVISION_TEXT_WIDGET_WIDTH,
    .height = TIME_PER_DIVISION_TEXT_WIDGET_HEIGHT,
    .background = TIME_PER_DIVISION_TEXT_WIDGET_BACKGROUND_COLOR,
    .textColor = TIME_PER_DIVISION_TEXT_WIDGET_FONT_COLOR,
    .fontPixel = TIME_PER_DIVISION_TEXT_WIDGET_FONT_SIZE,
    .content = timePerDivisionTextContent,
    .bufferSize = TIME_PER_DIVISION_TEXT_SIZE_CONTENT,
    .bufferSide = GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM
};

const GraphicsTextWidget acquisittionStatusText = {
    .alignment = ACQUISITTION_STATUS_TEXT_WIDGET_ALIGNMENT,
    .x = ACQUISITTION_STATUS_TEXT_WIDGET_X,
    .y = ACQUISITTION_STATUS_TEXT_WIDGET_Y,
    .width = ACQUISITTION_STATUS_TEXT_WIDGET_WIDTH,
    .height = ACQUISITTION_STATUS_TEXT_WIDGET_HEIGHT,
    .background = ACQUISITTION_STATUS_TEXT_WIDGET_BACKGROUND_COLOR,
    .textColor = ACQUISITTION_STATUS_TEXT_WIDGET_FONT_COLOR,
    .fontPixel = ACQUISITTION_STATUS_TEXT_WIDGET_FONT_SIZE,
    .content = acquisittionTextContent,
    .bufferSize = ACQUISITION_TEXT_SIZE_CONTENT,
    .bufferSide = GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM
};

const GraphicsTextWidget voltageStartText = {
    .alignment = VOLTAGE_START_TEXT_WIDGET_ALIGNMENT,
    .x = VOLTAGE_START_TEXT_WIDGET_X,
    .y = VOLTAGE_START_TEXT_WIDGET_Y,
    .width = VOLTAGE_START_TEXT_WIDGET_WIDTH,
    .height = VOLTAGE_START_TEXT_WIDGET_HEIGHT,
    .background = VOLTAGE_START_TEXT_WIDGET_BACKGROUND_COLOR,
    .textColor = VOLTAGE_START_TEXT_WIDGET_FONT_COLOR,
    .fontPixel = VOLTAGE_START_TEXT_WIDGET_FONT_SIZE,
    .content = voltageTextContent,
    .bufferSize = VOLTAGE_START_TEXT_SIZE_CONTENT,
    .bufferSide = GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM
};

const GraphicsTextWidget triggerModeText = {
    .alignment = TRIGGER_MODE_TEXT_WIDGET_ALIGNMENT,
    .x = TRIGGER_MODE_TEXT_WIDGET_X,
    .y = TRIGGER_MODE_TEXT_WIDGET_Y,
    .width = TRIGGER_MODE_TEXT_WIDGET_WIDTH,
    .height = TRIGGER_MODE_TEXT_WIDGET_HEIGHT,
    .background = TRIGGER_MODE_TEXT_WIDGET_BACKGROUND_COLOR,
    .textColor = TRIGGER_MODE_TEXT_WIDGET_FONT_COLOR,
    .fontPixel = TRIGGER_MODE_TEXT_WIDGET_FONT_SIZE,
    .content = triggerModeContent,
    .bufferSize = TRIGGER_MODE_TEXT_SIZE_CONTENT,
    .bufferSide = GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM
};

const GraphicsTextWidget triggerEdgeText = {
    .alignment = TRIGGER_EDGE_TEXT_WIDGET_ALIGNMENT,
    .x = TRIGGER_EDGE_TEXT_WIDGET_X,
    .y = TRIGGER_EDGE_TEXT_WIDGET_Y,
    .width = TRIGGER_EDGE_TEXT_WIDGET_WIDTH,
    .height = TRIGGER_EDGE_TEXT_WIDGET_HEIGHT,
    .background = TRIGGER_EDGE_TEXT_WIDGET_BACKGROUND_COLOR,
    .textColor = TRIGGER_EDGE_TEXT_WIDGET_FONT_COLOR,
    .fontPixel = TRIGGER_EDGE_TEXT_WIDGET_FONT_SIZE,
    .content = triggerEdgeContent,
    .bufferSize = TRIGGER_EDGE_TEXT_SIZE_CONTENT,
    .bufferSide = GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM
};

const GraphicsTextWidget triggerLevelText = {
    .alignment = TRIGGER_LEVEL_TEXT_WIDGET_ALIGNMENT,
    .x = TRIGGER_LEVEL_TEXT_WIDGET_X,
    .y = TRIGGER_LEVEL_TEXT_WIDGET_Y,
    .width = TRIGGER_LEVEL_TEXT_WIDGET_WIDTH,
    .height = TRIGGER_LEVEL_TEXT_WIDGET_HEIGHT,
    .background = TRIGGER_LEVEL_TEXT_WIDGET_BACKGROUND_COLOR,
    .textColor = TRIGGER_LEVEL_TEXT_WIDGET_FONT_COLOR,
    .fontPixel = TRIGGER_LEVEL_TEXT_WIDGET_FONT_SIZE,
    .content = triggerLevelContent,
    .bufferSize = TRIGGER_LEVEL_TEXT_SIZE_CONTENT,
    .bufferSide = GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM
};
//-----------------------------------------------------------------------------------------------------------------//

