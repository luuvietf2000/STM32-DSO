#ifndef UI_CONTROLLER_H_
#define UI_CONTROLLER_H_

#include "GraphicsTextMenuWidget.h"
#include "UiControllerTask.h"
#include "GraphicsDigitSectorWidget.h"

//----------------------------------------------------------------------------------------------------------//
void ControllerGraphicsTextMenuWidget(GraphicsTextMenuWidget *textMenuConfig, void (*leftCallback)(), UiControllerEvent event);
void ControllerSetOnItemSelectedGraphicsTextMenu(GraphicsTextMenuWidget *textMenuConfig, void (*callback)(uint16_t index));
void ControllerSetCallback(void (*callback)(UiControllerEvent key));
void ControllerGraphicsDigitSectorWidget(GraphicsDigitSectorWidget *digitSector, UiControllerEvent event);

#endif /* UI_CONTROLLER_H_ */
