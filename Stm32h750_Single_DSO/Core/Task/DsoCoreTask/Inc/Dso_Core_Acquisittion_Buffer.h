#ifndef TASK_DSOCORETASK_INC_DSO_CORE_ACQUISITTION_BUFFER_H_
#define TASK_DSOCORETASK_INC_DSO_CORE_ACQUISITTION_BUFFER_H_

#include "stdint.h"
#include "GraphicsWaveformWidget.h"
#include "DsoCoreTaskConf.h"
#include "FreeRTOS.h"
#include "semphr.h"

//---------------------------------------------------------------------------//
#define DSO_CORE_ACQUISITTION_TIME_NONE									0
#define DSO_CORE_ACQUISITTION_TIME_FOREVER								portMAX_DELAY
#define DSO_CORE_ACQUISITTION_GET_VALUE_MAX(start, valuePerCell) 		\
(start + ((uint32_t) valuePerCell * DSO_CORE_ACQUISITTION_Y_CELLS))
//---------------------------------------------------------------------------//
typedef enum{
	DSO_CORE_PROCESS_ACQUISITION_BUFFER_CHUNK_FAILED,
	DSO_CORE_PROCESS_ACQUISITION_BUFFER_CHUNK_SUCCESS
} DsoCoreProcessAcquisitionBufferChunkResult;

typedef enum{
	DSO_CORE_TASK_ACQUISITTION_MODE_SCROLL
} DsoCoreAcquisittionMode;

typedef enum{
	DSO_CORE_TASK_ACQUISITTION_BUFFER_MEMORY_EMPTY,
	DSO_CORE_TASK_ACQUISITTION_BUFFER_MEMORY_AVAILABLE
} DsoCoreAcquisittionBufferState;
//---------------------------------------------------------------------------//
void DsoCoreAcquisitonInit();
void DsoCoreAcquisittionSetLimitVoltage(uint32_t voltageMax, uint32_t voltageMin);
uint16_t *DsoCoreGetAcquisitionBufferPerWritePtr(uint32_t size);
void DsoCoreAcquisittionCopyBuffer(uint16_t *src, uint32_t size);
DsoCoreProcessAcquisitionBufferChunkResult DsoCoreProcessAcquisitionBufferChunk(GraphicsPoint *ptr, uint32_t *voltageMax, uint32_t *voltageMin);
#endif /* TASK_DSOCORETASK_INC_DSO_CORE_ACQUISITTION_BUFFER_H_ */
