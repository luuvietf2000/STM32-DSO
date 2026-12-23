#ifndef UI_MAINSCREEN_INC_MAINSCREEN_H_
#define UI_MAINSCREEN_INC_MAINSCREEN_H_

#include "MainScreenLayout.h"
#include "Graphics.h"
#include "StatusBar/StatusBar.h"
#include "MeasurementBar/MeasurementBar.h"
#include "Waveform/Waveform.h"

//----------------------------------------------------------------------------------------------------------//
extern void WaveformPushPoint(GraphicsPoint *point, uint32_t size);
extern void WaveformUpdate(GraphicsPoint *point, uint32_t size);
//-------------------------------------------------------------------//
void MainScrrenInit();
void MainScreenSetExitCallback(void (*callback)(void));
//----------------------------------------------------------------------------------------------------------//

#endif /* UI_MAINSCREEN_INC_MAINSCREEN_H_ */
