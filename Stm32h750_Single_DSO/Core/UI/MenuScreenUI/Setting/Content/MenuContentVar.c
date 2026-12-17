#include <Setting/Content/MenuContentLayout.h>
#include <Setting/Content/MenuContentVar.h>
#include "GraphicsDigitSectorWidget.h"

//----------------------------------------------------------------------------------------------------------//
static const GraphicsTextMenuItem menuContentItems[] = {
    {.text = "Volt/Div"},
    {.text = "Time/Div"},
    {.text = "Trigger Mode"},
    {.text = "Trigger Edge"},
    {.text = "Trigger Level"},
    {.text = "Voltage Start"}
};

GraphicsTextMenuWidget menuContent = {
    .x = MENU_CONTENT_X,
    .y = MENU_CONTENT_Y,
    .width = MENU_CONTENT_WIDTH,
    .height = MENU_CONTENT_HEIGHT,
    .spacing = MENU_CONTENT_SPACING,
    .padding = MENU_CONTENT_PADDING,
    .background = MENU_CONTENT_BACKGROUND,
    .highlightColor = MENU_CONTENT_HIGHLIGHT_COLOR,
    .lastSelectedColor = MENU_CONTENT_HIGHLIGHT_COLOR,

    .textStyle = {
        .x = MENU_CONTENT_TEXT_STYLE_X,
        .y = MENU_CONTENT_TEXT_STYLE_Y,
        .width = MENU_CONTENT_TEXT_STYLE_WIDTH,
        .height = MENU_CONTENT_TEXT_STYLE_HEIGHT,
        .content = NULL,
        .bufferSize = 0,
        .bufferSide = MENU_CONTENT_TEXT_STYLE_BUFFER_SIDE,
        .alignment = MENU_CONTENT_TEXT_STYLE_ALIGNMENT,
        .textColor = MENU_CONTENT_TEXT_STYLE_COLOR,
        .background = MENU_CONTENT_TEXT_STYLE_BACKGROUND,
        .fontPixel = MENU_CONTENT_TEXT_STYLE_FONT_PIXEL
    },

    .selectionState = MENU_CONTENT_SELECTED_STATE,
    .itemsDisplay = MENU_CONTENT_ITEM_DISPLAY,
    .items = {
        .content = (GraphicsTextMenuItem*) menuContentItems,
        .size = sizeof(menuContentItems) / sizeof(menuContentItems[0])
    }
};
//-----------------------------------------------------------------//

static const GraphicsTextMenuItem voltPerDivItems[] = {
    {.text = "20 mV/Div"},
    {.text = "50 mV/Div"},
    {.text = "100 mV/Div"},
    {.text = "200 mV/Div"},
    {.text = "500 mV/Div"}
};

GraphicsTextMenuWidget menuContentVolPerDiv = {
    .x = MENU_CONTENT_X,
    .y = MENU_CONTENT_Y,
    .width = MENU_CONTENT_WIDTH,
    .height = MENU_CONTENT_HEIGHT,
    .spacing = MENU_CONTENT_SPACING,
    .padding = MENU_CONTENT_PADDING,
    .background = MENU_CONTENT_BACKGROUND,
    .highlightColor = MENU_CONTENT_HIGHLIGHT_COLOR,
    .lastSelectedColor = MENU_CONTENT_HIGHLIGHT_COLOR,

    .textStyle = {
        .x = MENU_CONTENT_TEXT_STYLE_X,
        .y = MENU_CONTENT_TEXT_STYLE_Y,
        .width = MENU_CONTENT_TEXT_STYLE_WIDTH,
        .height = MENU_CONTENT_TEXT_STYLE_HEIGHT,
        .content = NULL,
        .bufferSize = 0,
        .bufferSide = MENU_CONTENT_TEXT_STYLE_BUFFER_SIDE,
        .alignment = MENU_CONTENT_TEXT_STYLE_ALIGNMENT,
        .textColor = MENU_CONTENT_TEXT_STYLE_COLOR,
        .background = MENU_CONTENT_TEXT_STYLE_BACKGROUND,
        .fontPixel = MENU_CONTENT_TEXT_STYLE_FONT_PIXEL
    },

    .selectionState = MENU_CONTENT_VOLT_PER_DIV_SELECTED_STATE,
    .itemsDisplay = MENU_CONTENT_ITEM_DISPLAY,
	.lastSelectedColor = MENU_CONTENT_LAST_SELECTED_COLOR,
    .items = {
        .content = (GraphicsTextMenuItem*) voltPerDivItems,
        .size = sizeof(voltPerDivItems) / sizeof(voltPerDivItems[0])
    }
};
//-----------------------------------------------------------------//

static const GraphicsTextMenuItem timePerDivItems[] = {
    {.text = "20 uS/Div"},
    {.text = "50 uS/Div"},
    {.text = "100 uS/Div"},
    {.text = "200 uS/Div"},
    {.text = "500 uS/Div"},
    {.text = "1 mS/Div"},
    {.text = "2 mS/Div"},
	{.text = "5 mS/Div"}
};

GraphicsTextMenuWidget menuContentTimePerDiv = {
    .x = MENU_CONTENT_X,
    .y = MENU_CONTENT_Y,
    .width = MENU_CONTENT_WIDTH,
    .height = MENU_CONTENT_HEIGHT,
    .spacing = MENU_CONTENT_SPACING,
    .padding = MENU_CONTENT_PADDING,
    .background = MENU_CONTENT_BACKGROUND,
    .highlightColor = MENU_CONTENT_HIGHLIGHT_COLOR,
    .lastSelectedColor = MENU_CONTENT_HIGHLIGHT_COLOR,

    .textStyle = {
        .x = MENU_CONTENT_TEXT_STYLE_X,
        .y = MENU_CONTENT_TEXT_STYLE_Y,
        .width = MENU_CONTENT_TEXT_STYLE_WIDTH,
        .height = MENU_CONTENT_TEXT_STYLE_HEIGHT,
        .content = NULL,
        .bufferSize = 0,
        .bufferSide = MENU_CONTENT_TEXT_STYLE_BUFFER_SIDE,
        .alignment = MENU_CONTENT_TEXT_STYLE_ALIGNMENT,
        .textColor = MENU_CONTENT_TEXT_STYLE_COLOR,
        .background = MENU_CONTENT_TEXT_STYLE_BACKGROUND,
        .fontPixel = MENU_CONTENT_TEXT_STYLE_FONT_PIXEL
    },

    .selectionState = MENU_CONTENT_VOLT_PER_DIV_SELECTED_STATE,
    .itemsDisplay = MENU_CONTENT_ITEM_DISPLAY,
	.lastSelectedColor = MENU_CONTENT_LAST_SELECTED_COLOR,
    .items = {
        .content = (GraphicsTextMenuItem*) timePerDivItems,
        .size = sizeof(timePerDivItems) / sizeof(timePerDivItems[0])
    }
};

//-----------------------------------------------------------------//
static const GraphicsTextMenuItem triggerModeItems[] = {
    {.text = "Auto"},
    {.text = "Normal"},
    {.text = "Single"}
};

GraphicsTextMenuWidget menuContentTriggerMode = {
    .x = MENU_CONTENT_X,
    .y = MENU_CONTENT_Y,
    .width = MENU_CONTENT_WIDTH,
    .height = MENU_CONTENT_HEIGHT,
    .spacing = MENU_CONTENT_SPACING,
    .padding = MENU_CONTENT_PADDING,
    .background = MENU_CONTENT_BACKGROUND,
    .highlightColor = MENU_CONTENT_HIGHLIGHT_COLOR,
    .lastSelectedColor = MENU_CONTENT_HIGHLIGHT_COLOR,

    .textStyle = {
        .x = MENU_CONTENT_TEXT_STYLE_X,
        .y = MENU_CONTENT_TEXT_STYLE_Y,
        .width = MENU_CONTENT_TEXT_STYLE_WIDTH,
        .height = MENU_CONTENT_TEXT_STYLE_HEIGHT,
        .content = NULL,
        .bufferSize = 0,
        .bufferSide = MENU_CONTENT_TEXT_STYLE_BUFFER_SIDE,
        .alignment = MENU_CONTENT_TEXT_STYLE_ALIGNMENT,
        .textColor = MENU_CONTENT_TEXT_STYLE_COLOR,
        .background = MENU_CONTENT_TEXT_STYLE_BACKGROUND,
        .fontPixel = MENU_CONTENT_TEXT_STYLE_FONT_PIXEL
    },

    .selectionState = MENU_CONTENT_VOLT_PER_DIV_SELECTED_STATE,
    .itemsDisplay = MENU_CONTENT_ITEM_DISPLAY,
	.lastSelectedColor = MENU_CONTENT_LAST_SELECTED_COLOR,
    .items = {
        .content = (GraphicsTextMenuItem*) triggerModeItems,
        .size = sizeof(triggerModeItems) / sizeof(triggerModeItems[0])
    }
};

//-----------------------------------------------------------------//
static const GraphicsTextMenuItem triggerEdgeItems[] = {
    {.text = "Rising Edge"},
    {.text = "Falling Edge"},
	{.text = "Rising vs Falling Edge"}
};

GraphicsTextMenuWidget menuContentTriggerEdge = {
    .x = MENU_CONTENT_X,
    .y = MENU_CONTENT_Y,
    .width = MENU_CONTENT_WIDTH,
    .height = MENU_CONTENT_HEIGHT,
    .spacing = MENU_CONTENT_SPACING,
    .padding = MENU_CONTENT_PADDING,
    .background = MENU_CONTENT_BACKGROUND,
    .highlightColor = MENU_CONTENT_HIGHLIGHT_COLOR,
    .lastSelectedColor = MENU_CONTENT_HIGHLIGHT_COLOR,

    .textStyle = {
        .x = MENU_CONTENT_TEXT_STYLE_X,
        .y = MENU_CONTENT_TEXT_STYLE_Y,
        .width = MENU_CONTENT_TEXT_STYLE_WIDTH,
        .height = MENU_CONTENT_TEXT_STYLE_HEIGHT,
        .content = NULL,
        .bufferSize = 0,
        .bufferSide = MENU_CONTENT_TEXT_STYLE_BUFFER_SIDE,
        .alignment = MENU_CONTENT_TEXT_STYLE_ALIGNMENT,
        .textColor = MENU_CONTENT_TEXT_STYLE_COLOR,
        .background = MENU_CONTENT_TEXT_STYLE_BACKGROUND,
        .fontPixel = MENU_CONTENT_TEXT_STYLE_FONT_PIXEL
    },

    .selectionState = MENU_CONTENT_VOLT_PER_DIV_SELECTED_STATE,
    .itemsDisplay = MENU_CONTENT_ITEM_DISPLAY,
	.lastSelectedColor = MENU_CONTENT_LAST_SELECTED_COLOR,
    .items = {
        .content = (GraphicsTextMenuItem*) triggerEdgeItems,
        .size = sizeof(triggerEdgeItems) / sizeof(triggerEdgeItems[0])
    }
};
//-----------------------------------------------------------------//

GraphicsDigitSectorWidget menuContentTriggerLevel = {
    .x = MENU_CONTENT_VOLTAGE_START_X,
    .y = MENU_CONTENT_VOLTAGE_START_Y,
    .width = MENU_CONTENT_VOLTAGE_START_WIDTH,
    .height = MENU_CONTENT_VOLTAGE_START_HEIGHT,
    .background = MENU_CONTENT_VOLTAGE_START_BACKGROUND,
    .itemsDisplay = MENU_CONTENT_VOLTAGE_START_ITEM_DISPLAY,
    .padding = MENU_CONTENT_VOLTAGE_START_PADDING,

    .selectorControlStyle = {
        .width = MENU_CONTENT_VOLTAGE_START_STYLE_WIDTH,
        .height = MENU_CONTENT_VOLTAGE_START_STYLE_HEIGHT,
        .borderColor = MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_COLOR,
        .borderWidth = MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_WIDTH,
        .fontColor = MENU_CONTENT_VOLTAGE_START_STYLE_TEXT_COLOR,
        .fontPixel = MENU_CONTENT_VOLTAGE_START_STYLE_FONT_PIXEL,

        .increment = {
            .size = MENU_CONTENT_VOLTAGE_START_STYLE_INCREMENT_SIZE,
            .color = MENU_CONTENT_VOLTAGE_START_STYLE_INCREMENT_COLOR
        },

        .decrement = {
            .size = MENU_CONTENT_VOLTAGE_START_STYLE_DECREMENT_SIZE,
            .color = MENU_CONTENT_VOLTAGE_START_STYLE_DECREMENT_COLOR
        },

        .background = MENU_CONTENT_VOLTAGE_START_STYLE_BACKGROUND,
        .borderHighlightColor = MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_HIGHLIGHT_COLOR,
        .textColor = MENU_CONTENT_VOLTAGE_START_STYLE_TEXT_COLOR,
        .paddingTopBottom = MENU_CONTENT_VOLTAGE_START_STYLE_PADDING_TOP_BOTTOM,
        .paddingLeftRight = MENU_CONTENT_VOLTAGE_START_STYLE_PADDING_LEFT_RIGHT
    },

    .value = 0,
    .maxValue = MENU_CONTENT_VOLTAGE_START_MAX,
    .minValue = MENU_CONTENT_VOLTAGE_START_MIN,
    .spacing = MENU_CONTENT_VOLTAGE_START_STYLE_SPACING
};

//-----------------------------------------------------------------//

GraphicsDigitSectorWidget menuContentVoltageStart = {
    .x = MENU_CONTENT_VOLTAGE_START_X,
    .y = MENU_CONTENT_VOLTAGE_START_Y,
    .width = MENU_CONTENT_VOLTAGE_START_WIDTH,
    .height = MENU_CONTENT_VOLTAGE_START_HEIGHT,
    .background = MENU_CONTENT_VOLTAGE_START_BACKGROUND,
    .itemsDisplay = MENU_CONTENT_VOLTAGE_START_ITEM_DISPLAY,
    .padding = MENU_CONTENT_VOLTAGE_START_PADDING,

    .selectorControlStyle = {
        .width = MENU_CONTENT_VOLTAGE_START_STYLE_WIDTH,
        .height = MENU_CONTENT_VOLTAGE_START_STYLE_HEIGHT,
        .borderColor = MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_COLOR,
        .borderWidth = MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_WIDTH,
        .fontColor = MENU_CONTENT_VOLTAGE_START_STYLE_TEXT_COLOR,
        .fontPixel = MENU_CONTENT_VOLTAGE_START_STYLE_FONT_PIXEL,

        .increment = {
            .size = MENU_CONTENT_VOLTAGE_START_STYLE_INCREMENT_SIZE,
            .color = MENU_CONTENT_VOLTAGE_START_STYLE_INCREMENT_COLOR
        },

        .decrement = {
            .size = MENU_CONTENT_VOLTAGE_START_STYLE_DECREMENT_SIZE,
            .color = MENU_CONTENT_VOLTAGE_START_STYLE_DECREMENT_COLOR
        },

        .background = MENU_CONTENT_VOLTAGE_START_STYLE_BACKGROUND,
        .borderHighlightColor = MENU_CONTENT_VOLTAGE_START_STYLE_BORDER_HIGHLIGHT_COLOR,
        .textColor = MENU_CONTENT_VOLTAGE_START_STYLE_TEXT_COLOR,
        .paddingTopBottom = MENU_CONTENT_VOLTAGE_START_STYLE_PADDING_TOP_BOTTOM,
        .paddingLeftRight = MENU_CONTENT_VOLTAGE_START_STYLE_PADDING_LEFT_RIGHT
    },

    .value = 0,
    .maxValue = MENU_CONTENT_VOLTAGE_START_MAX,
    .minValue = MENU_CONTENT_VOLTAGE_START_MIN,
    .spacing = MENU_CONTENT_VOLTAGE_START_STYLE_SPACING
};

//----------------------------------------------------------------------------------------------------------//
