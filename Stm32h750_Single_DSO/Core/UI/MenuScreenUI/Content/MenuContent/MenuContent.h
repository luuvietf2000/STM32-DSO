#ifndef UI_MENUSCREENUI_CONTENT_MENUCONTENT_MENUCONTENT_H_
#define UI_MENUSCREENUI_CONTENT_MENUCONTENT_MENUCONTENT_H_

#include "MenuContentVar.h"
#include "GraphicsTextMenuWidget.h"
#include "UiControllerTask.h"

//----------------------------------------------------------------------------------------------------------//
extern GraphicsTextMenuWidget menuContent;
extern GraphicsTextMenuWidget menuContentVolPerDiv;
//----------------------------------------------------------------------------------------------------------//
void MenuContentInit();
void MenuContentController(UiControllerEvent event);
#endif /* UI_MENUSCREENUI_CONTENT_MENUCONTENT_MENUCONTENT_H_ */
