#ifndef UI_MAINSCREENUI_STATUSBAR_STATUSBAR_H_
#define UI_MAINSCREENUI_STATUSBAR_STATUSBAR_H_

#include "StatusBarConfig.h"
#include "StatusBarLayout.h"
#include "StatusBarVar.h"
#include "OscilloscopeSettings.h"

//-----------------------------------------------------------------------------------------------------------------//
extern const GraphicsTextWidget voltagePerDivisionText;
extern const GraphicsTextWidget timePerDivisionText;
extern const GraphicsTextWidget acquisittionStatusText;
extern const GraphicsTextWidget voltageStartText;
extern const GraphicsTextWidget triggerModeText;
extern const GraphicsTextWidget triggerEdgeText;
extern const GraphicsTextWidget triggerLevelText;
//-----------------------------------------------------------------------------------------------------------------//

void DrawTriggerLevelWidget(uint32_t level);
void DrawTriggerEdgeWidget(TriggerEdgeOscilloscope state);
void DrawAcquisittionStatusWidget(AcquisittionOscilloscope state);
void DrawTriggerModeWidget(TriggerModeOscilloscope state);
void DrawVoltageStartWidget(uint32_t value);
void DrawTimePerDivWidget(uint32_t value);
void DrawVoltagePerDivWidget(uint32_t value);

void UpdateAcquisittionStatusWidget(AcquisittionOscilloscope state);

#endif /* UI_MAINSCREENUI_STATUSBAR_STATUSBAR_H_ */
