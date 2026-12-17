#include <Setting/Title/TitleVar.h>

//----------------------------------------------------------------------------------------------------------//
static char content[TITLE_MENU_TEXT_LENGTH];

GraphicsTextWidget titleMenu = {
	.x = MENU_TITLE_TEXT_X,
	.y = MENU_TITLE_TEXT_Y,
	.width = MENU_TITLE_TEXT_WIDTH,
	.height = MENU_TITLE_TEXT_HEGHT,
	.alignment = MENU_TITLE_ALIGNMENT,
	.content = content,
	.bufferSize = TITLE_MENU_TEXT_LENGTH,
	.bufferSide = GRAPHICS_TEXT_WIDGET_BUFFER_SIDE_RAM,
	.textColor = MENU_TITLE_TEXT_COLOR,
	.background = MENU_TITLE_TEXT_BACKGROUND,
	.textColor = MENU_TITLE_TEXT_COLOR,
	.fontPixel = MENU_TITLE_FONT_PIXEL
};
//----------------------------------------------------------------------------------------------------------//
