#include "WaveformVar.h"
#include "GraphicsWaveformWidget.h"
#include "WaveformConfig.h"

//----------------------------------------------------------------------------------------------------//
static GraphicsPoint points[WAVEFORM_CONTENT_LENGHT];

static GraphicsWaveformPoints pointLines = {
	.points = points,
	.pointCount = WAVEFORM_CONTENT_LENGHT,
	.pointColor = WAVEFORM_POINT_BACKGROUND,
	.pointDisplay = 0
};

const GraphicsWaveformWidget waveformWidget = {
	.x = WAVEFORM_X,
	.y = WAVEFORM_Y,
	.width = WAVEFORM_WIDTH,
	.height = WAVEFORM_HEIGH,
	.background = WAVEFORM_BACKGROUND,
	.borderWidth = WAVEFORM_OUTLINE_WIDTH,
	.borderColor = WAVEFORM_OUTLINE_COLOR,
	.divisionXLine = WAVEFORM_DIVISION_PIXEL,
	.divisionYLine = WAVEFORM_DIVISION_PIXEL,
	.divisionLineColor = WAVEFORM_LINE_SET_BACKGROUND,
	.pointLines = &pointLines
};
//----------------------------------------------------------------------------------------------------//
