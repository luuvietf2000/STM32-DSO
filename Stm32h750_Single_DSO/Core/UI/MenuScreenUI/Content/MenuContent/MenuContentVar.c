#include "MenuContentVar.h"
#include "MenuContentLayout.h"

//----------------------------------------------------------------------------------------------------------//
static const GraphicsTextMenuItem menuContentItems[] = {
    {.text = "Volt/Div"},
    {.text = "Time/Div"},
    {.text = "Acq Mode"},
    {.text = "Acq Status"},
    {.text = "Zoom Scale"},
    {.text = "Trigger Mode"},
    {.text = "Trigger Edge"},
    {.text = "Trigger Level"},
    {.text = "Voltage Range"}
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

    .selectionState = MENU_CONTENT_SELECTED_STATE,
    .itemsDisplay = MENU_CONTENT_ITEM_DISPLAY,

    .items = {
        .content = (GraphicsTextMenuItem*) voltPerDivItems,
        .size = sizeof(voltPerDivItems) / sizeof(voltPerDivItems[0])
    }
};

//----------------------------------------------------------------------------------------------------------//
