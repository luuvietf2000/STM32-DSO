#include "Title.h"
#include "string.h"
#include "Graphics.h"
#include "GraphicsTextWidget.h"
#include "GraphicsTextMenuWidget.h"

//----------------------------------------------------------------------------------------------------------//
//----------------------------------------------------------------------------------------------------------//
void TitleInit(char *content){
	uint32_t len = strlen(content);
	char *des = titleMenu.content;
	len = GRAPHICS_GET_MIN(len, TITLE_MENU_TEXT_LENGTH - 1);
	memcpy(des, content, len);
	des[len] = '\0';
	GraphicsDrawTextWidget(&titleMenu);
}

void TitleUpdate(){

}

static uint32_t TitleGetSizeAvailable(char *content){
	return 0;
}
