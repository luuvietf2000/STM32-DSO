#include "GraphicsDigitSectorWidget.h"
#include "GraphicsRectangleWidget.h"
#include "Graphics.h"
#include "GraphicsTextWidget.h"
//----------------------------------------------------------------------------------------------------------//
#define GRAPHICS_DIGIT_SELECTOR_CALCULATE_ITEM_SIZES(size, padding, item, spacing) \
    (size - 2U * (padding) - (item - 1U) * spacing)

#define GRAPHICS_DIGIT_SELECTOR_CALCULATE_CONTENT_SIZE(size, padding) \
    (size - (2U * padding))

#define GRAPHICS_DIGIT_SELECTOR_CALCULATE_HEIGHT(parent, child) \
	((parent) - (child))
#define GRAPHICS_DIGIT_SECTOR_CHILD_ITEMS 																	3
#define GRAPHICS_DIGIT_SECTOR_NEXT_OFFSET																	1
#define GRAPHICS_DIGIT_SECTOR_PEVIOUS_OFFSET																-1
#define GRAPHICS_DIGIT_SECTOR_INCREMENT_OFFSET																1
#define GRAPHICS_DIGIT_SECTOR_DECREMENT_OFFSET																-1
//----------------------------------------------------------------------------------------------------------//
static void GraphicsDigitSectorTextUpdate(GraphicsDigitSectorWidget *digitSectorWidget, int8_t direction);
static void GraphicsDigitSectorBorderUpdate(GraphicsDigitSectorWidget *digitSectorWidget, int8_t direction);
static void GraphicsDigitSectorDrawBackground(GraphicsDigitSectorWidget *digitSectorWidget);
static void GraphicsDrawDigitSectorBase(GraphicsDigitSectorWidget *digitSectorWidget);
static void GraphicsDigitSelectorCalculateItemLayout(GraphicsDigitSectorWidget *digitSectorWidget, uint32_t x, uint32_t y, uint32_t widthItems, uint32_t heightItems, uint32_t *widthItem, uint16_t *widthText, uint16_t *xSet, uint16_t *ySet, uint16_t *heightItem);
static void GraphicsDigitSelectorCalculateLayout(GraphicsDigitSectorWidget *digitSectorWidget, uint16_t *x, uint16_t *y,  uint16_t *widthItems, uint16_t *heightItems);
//----------------------------------------------------------------------------------------------------------//
void GraphicsExitDigitSector(GraphicsDigitSectorWidget *digitSectorWidget){
	if(digitSectorWidget->onExitCallback == NULL)
		return;
	digitSectorWidget->onExitCallback(digitSectorWidget->value);
}

void GraphicsDrawDigitSectorWidget(GraphicsDigitSectorWidget *digitSectorWidget){
	GraphicsDigitSectorDrawBackground(digitSectorWidget);
	GraphicsDrawDigitSectorBase(digitSectorWidget);
}

static uint32_t GraphicsGetBorderColor(GraphicsDigitSectorWidget *digitSectorWidget, uint16_t index){
	GraphicsDigitSelectorControl *infoItem = &digitSectorWidget->selectorControlStyle;
	if(digitSectorWidget->selectedIndex == index)
		return infoItem->borderHighlightColor;
	return infoItem->borderColor;
}

static void GraphicsDigitSelectorCalculateLayout(GraphicsDigitSectorWidget *digitSectorWidget, uint16_t *x, uint16_t *y,  uint16_t *widthItems, uint16_t *heightItems){
    GraphicsDigitSelectorControl *infoItem = &digitSectorWidget->selectorControlStyle;
    *widthItems = GRAPHICS_DIGIT_SELECTOR_CALCULATE_ITEM_SIZES(
        digitSectorWidget->width,
        digitSectorWidget->padding,
        digitSectorWidget->itemsDisplay,
        digitSectorWidget->spacing
    );

    *heightItems = GRAPHICS_DIGIT_SELECTOR_CALCULATE_CONTENT_SIZE(
        digitSectorWidget->height,
        digitSectorWidget->padding
    );

    *widthItems = GRAPHICS_GET_MIN(
        *widthItems,
        infoItem->width * digitSectorWidget->itemsDisplay +
        (digitSectorWidget->itemsDisplay - 1) * digitSectorWidget->spacing
    );

    *heightItems = GRAPHICS_GET_MIN(*heightItems, infoItem->height);

    if(*widthItems == 0 || *heightItems == 0)
        return;

    GraphicsSetAlignment(
        GRAPHICS_ALIGNMENT_CENTER,
        digitSectorWidget->width,
        digitSectorWidget->height,
        (uint16_t)*widthItems,
        (uint16_t)*heightItems,
        digitSectorWidget->x,
        digitSectorWidget->y,
        x,
        y
    );
}
static void GraphicsDigitSelectorCalculateItemLayout(GraphicsDigitSectorWidget *digitSectorWidget, uint32_t x, uint32_t y, uint32_t widthItems, uint32_t heightItems, uint32_t *widthItem, uint16_t *widthText, uint16_t *xSet, uint16_t *ySet, uint16_t *heightItem){
    GraphicsDigitSelectorControl *infoItem = &digitSectorWidget->selectorControlStyle;
    *widthItem = (widthItems - (digitSectorWidget->itemsDisplay - 1) * digitSectorWidget->spacing) / digitSectorWidget->itemsDisplay;
    *widthText = GRAPHICS_DIGIT_SELECTOR_CALCULATE_CONTENT_SIZE(*widthItem, (infoItem->paddingLeftRight + infoItem->borderWidth));
    *xSet = x + infoItem->paddingLeftRight + infoItem->borderWidth;
    *ySet = y + infoItem->paddingTopBottom + infoItem->borderWidth;
    *heightItem = GRAPHICS_DIGIT_SELECTOR_CALCULATE_CONTENT_SIZE(heightItems, (infoItem->paddingTopBottom + infoItem->borderWidth)) / GRAPHICS_DIGIT_SECTOR_CHILD_ITEMS;
}

void GraphicsDigitSectorNext(GraphicsDigitSectorWidget *digitSectorWidget){
	GraphicsDigitSectorBorderUpdate(digitSectorWidget, GRAPHICS_DIGIT_SECTOR_NEXT_OFFSET);
}

void GraphicsDigitSectorPevious(GraphicsDigitSectorWidget *digitSectorWidget){
	GraphicsDigitSectorBorderUpdate(digitSectorWidget, GRAPHICS_DIGIT_SECTOR_PEVIOUS_OFFSET);
}

void GraphicsDigitSectorIncrement(GraphicsDigitSectorWidget *digitSectorWidget){
	GraphicsDigitSectorTextUpdate(digitSectorWidget, GRAPHICS_DIGIT_SECTOR_INCREMENT_OFFSET);
}

void GraphicsDigitSectorDecrement(GraphicsDigitSectorWidget *digitSectorWidget){
	GraphicsDigitSectorTextUpdate(digitSectorWidget, GRAPHICS_DIGIT_SECTOR_DECREMENT_OFFSET);
}

static void GraphicsDigitSectorTextUpdate(GraphicsDigitSectorWidget *digitSectorWidget, int8_t direction){
    GraphicsDigitSelectorControl *infoItem = &digitSectorWidget->selectorControlStyle;
    if(direction == 0 || digitSectorWidget->selectedIndex >= digitSectorWidget->itemsDisplay)
        return;
    uint16_t x, y;
    uint16_t widthItems, heightItems;
    GraphicsDigitSelectorCalculateLayout(
        digitSectorWidget,
        &x,
        &y,
        &widthItems,
        &heightItems
    );
    if(widthItems == 0 || heightItems == 0)
        return;
    uint32_t widthItem;
    uint16_t widthText, xSet, ySet, heightItem;
    GraphicsDigitSelectorCalculateItemLayout(digitSectorWidget, x, y, widthItems, heightItems, &widthItem, &widthText, &xSet, &ySet, &heightItem);
    uint32_t step = GraphicsMathPow(10U, digitSectorWidget->itemsDisplay - digitSectorWidget->selectedIndex - 1);
    uint32_t digit = (digitSectorWidget->value / step) % 10U;
    char textOld[2] = {'0' + digit, '\0'};
    char content[2];
    if((direction > 0 && digit == 9) || (direction < 0 && digit == 0))
    	return;
    else
        digit += direction;

    uint64_t value = digitSectorWidget->value + direction * step;
    if(value > digitSectorWidget->maxValue || value < digitSectorWidget->minValue)
    	return;

    digitSectorWidget->value = (uint32_t)value;
    digit = (digitSectorWidget->value / step) % 10U;
    content[0] = '0' + digit;
    content[1] = '\0';
    uint32_t xOffset = widthItem + digitSectorWidget->spacing;
    GraphicsTextWidget textWidget = {
        .alignment = GRAPHICS_ALIGNMENT_CENTER,
        .background = infoItem->background,
        .fontPixel = infoItem->fontPixel,
        .height = heightItem,
        .textColor = infoItem->textColor,
        .width = widthText,
        .x = xSet + xOffset * digitSectorWidget->selectedIndex,
        .y = ySet + heightItem,
        .content = content
    };

    GraphicsTextWidgetUpdateContent(&textWidget, textOld, content, infoItem->background);
}

static void GraphicsDigitSectorBorderUpdate(GraphicsDigitSectorWidget *digitSectorWidget, int8_t direction){
	GraphicsDigitSelectorControl *infoItem = &digitSectorWidget->selectorControlStyle;
	int8_t newSectorIndex = digitSectorWidget->selectedIndex + direction;
	if(newSectorIndex < 0 || newSectorIndex >= digitSectorWidget->itemsDisplay)
		return;
	uint16_t x, y;
	uint16_t widthItems, heightItems;
	GraphicsDigitSelectorCalculateLayout(
	    digitSectorWidget,
	    &x,
	    &y,
	    &widthItems,
	    &heightItems
	);
	if(widthItems == 0 || heightItems == 0)
	    return;
	GraphicsRectangleWidget rectangleWidget;
	uint32_t widthItem;
	uint16_t widthText, xSet, ySet, heightItem;
	GraphicsDigitSelectorCalculateItemLayout(digitSectorWidget, x, y, widthItems, heightItems, &widthItem, &widthText, &xSet, &ySet, &heightItem);
	GraphicsRectangleSetParameter(
		&rectangleWidget,
		x +  (widthItem + digitSectorWidget->spacing) * (digitSectorWidget->selectedIndex),
		y,
		widthItem,
		heightItems,
		infoItem->background,
		infoItem->borderColor,
		infoItem->borderWidth
	);
	GraphicsDrawRectangleBorder(&rectangleWidget);
	digitSectorWidget->selectedIndex += direction;
	rectangleWidget.x = x + (widthItem + digitSectorWidget->spacing) *(digitSectorWidget->selectedIndex);
	rectangleWidget.borderColor = infoItem->borderHighlightColor;
	GraphicsDrawRectangleBorder(&rectangleWidget);
}


static void GraphicsDrawDigitSectorBase(GraphicsDigitSectorWidget *digitSectorWidget){
	GraphicsDigitSelectorControl *infoItem = &digitSectorWidget->selectorControlStyle;
	uint16_t x, y;
	uint16_t widthItems, heightItems;
	GraphicsDigitSelectorCalculateLayout(
	    digitSectorWidget,
	    &x,
	    &y,
	    &widthItems,
	    &heightItems
	);
	if(widthItems == 0 || heightItems == 0)
	    return;
	digitSectorWidget->selectedIndex = 0;
	uint32_t widthItem;
	uint16_t widthText, xSet, ySet, heightItem;
	GraphicsDigitSelectorCalculateItemLayout(digitSectorWidget, x, y, widthItems, heightItems, &widthItem, &widthText, &xSet, &ySet, &heightItem);
	GraphicsRectangleWidget rectangleWidget;
	GraphicsRectangleSetParameter(
		&rectangleWidget,
		x,
		y,
		widthItem,
		heightItems,
		infoItem->background,
		infoItem->borderColor,
		infoItem->borderWidth
	);
	char content[2];
	content[1] = '\0';
	GraphicsTextWidget incrementWidget = {
		.alignment = GRAPHICS_ALIGNMENT_CENTER,
		.background = infoItem->background,
		.fontPixel = infoItem->increment.size,
		.height = heightItem,
		.textColor = infoItem->increment.color,
		.width = widthText,
		.x = xSet,
		.y = ySet,
		.content = "+"
	};
	GraphicsTextWidget textWidget = {
		.alignment = GRAPHICS_ALIGNMENT_CENTER,
		.background = infoItem->background,
		.fontPixel = infoItem->fontPixel,
		.height = heightItem,
		.textColor = infoItem->textColor,
		.width = widthText,
		.x = xSet,
		.y = ySet + heightItem,
		.content = content
	};

	GraphicsTextWidget decrementWidget = {
		.alignment = GRAPHICS_ALIGNMENT_CENTER,
		.background = infoItem->background,
		.fontPixel = infoItem->decrement.size,
		.height = heightItem,
		.textColor = infoItem->decrement.color,
		.width = widthText,
		.x = xSet,
		.y = ySet + heightItem * 2,
		.content = "-"
	};
	uint32_t digit = (uint32_t) GraphicsMathPow(10, digitSectorWidget->itemsDisplay - 1U);
	uint32_t xOffset = widthItem + digitSectorWidget->spacing;
	for(uint32_t i = 0; i < digitSectorWidget->itemsDisplay; i++){
	    content[0] = '0' + (digitSectorWidget->value / digit) % 10U;
		rectangleWidget.borderColor = GraphicsGetBorderColor(digitSectorWidget, i);
		GraphicsDrawRectangleWidget(&rectangleWidget);
		GraphicsDrawTextWidget(&incrementWidget);
		GraphicsDrawTextWidget(&decrementWidget);
		GraphicsDrawTextWidget(&textWidget);
		rectangleWidget.x += xOffset;
		textWidget.x += xOffset;
		incrementWidget.x += xOffset;
		decrementWidget.x += xOffset;
	    digit /= 10U;
	}
}

static void GraphicsDigitSectorDrawBackground(GraphicsDigitSectorWidget *digitSectorWidget){
	GraphicsRectangleWidget rectangleWidget;
	GraphicsRectangleSetParameter(
		&rectangleWidget,
		digitSectorWidget->x,
		digitSectorWidget->y,
		digitSectorWidget->width,
		digitSectorWidget->height,
		digitSectorWidget->background,
		0,
		0
	);
	GraphicsDrawRectangleWidget(&rectangleWidget);
}
