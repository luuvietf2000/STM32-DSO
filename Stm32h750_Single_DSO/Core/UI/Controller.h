#ifndef UI_CONTROLLER_H_
#define UI_CONTROLLER_H_

#include "GraphicsTextMenuWidget.h"
#include "UiControllerTask.h"

//----------------------------------------------------------------------------------------------------------//
void ControllerGraphicsTextMenuWidget(GraphicsTextMenuWidget *textMenuConfig, UiControllerEvent event);
void ControllerSetOnItemSelectedGraphicsTextMenu(GraphicsTextMenuWidget *textMenuConfig, void (*callback)(uint16_t index));

#endif /* UI_CONTROLLER_H_ */
