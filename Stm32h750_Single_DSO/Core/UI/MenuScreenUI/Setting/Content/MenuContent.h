#ifndef UI_MENUSCREENUI_SETTING_CONTENT_MENUCONTENT_H_
#define UI_MENUSCREENUI_SETTING_CONTENT_MENUCONTENT_H_

#include <Setting/Content/MenuContentVar.h>
#include "GraphicsTextMenuWidget.h"
#include "GraphicsDigitSectorWidget.h"
#include "UiControllerTask.h"
#include "OscilloscopeSettings.h"

//----------------------------------------------------------------------------------------------------------//
#define MENU_CONTENT_CONTENT_DEFFAULT																"Settings"
#define MENU_CONTENT_CONTENT_VOLT_DIV                 												"Volt/Div"
#define MENU_CONTENT_CONTENT_TIME_DIV                 												"Time/Div"
#define MENU_CONTENT_CONTENT_TRIGGER_MODE             												"Trig Mode"
#define MENU_CONTENT_CONTENT_TRIGGER_EDGE             												"Trig Edge"
#define MENU_CONTENT_CONTENT_TRIGGER_LEVEL            												"Trig Lv-mV"
#define MENU_CONTENT_CONTENT_VOLTAGE_START            												"V Start-mV"
//----------------------------------------------------------------------------------------------------------//
extern const uint32_t voltPerDivValues[];
extern const uint32_t timePerDivValues[];
extern const TriggerModeOscilloscope triggerModeValues[];
extern const TriggerEdgeOscilloscope triggerEdgeValues[];
extern GraphicsTextMenuWidget menuContent;
extern GraphicsTextMenuWidget menuContentVolPerDiv;
extern GraphicsTextMenuWidget menuContentTimePerDiv;
extern GraphicsTextMenuWidget menuContentTriggerMode;
extern GraphicsTextMenuWidget menuContentTriggerEdge;
extern GraphicsDigitSectorWidget menuContentTriggerLevel;
extern GraphicsDigitSectorWidget menuContentVoltageStart;
//----------------------------------------------------------------------------------------------------------//
void MenuContentSetup();
void MenuContentShow();
void MenuContentSetExitCallback(void (*callback)());

#endif /* UI_MENUSCREENUI_SETTING_CONTENT_MENUCONTENT_H_ */
