#include "Dso_Core_Acquisittion_Buffer.h"
#include "MdmaCopy.h"

//-------------------------------------------------------------------------------------------------------------------------//
#define ADC_MAX_VALUE       															65335U
#define ADC_REFERENCE_MV    															3300U
#define DSO_CORE_VOLTAGE_TO_ADC(voltage_mV) 											\
((voltage_mV - DSO_CORE_ACQUISITTION_SAMPLE_VOLTAGE_MIN) * 65335ULL) / (DSO_CORE_ACQUISITTION_SAMPLE_VOLTAGE_MAX - DSO_CORE_ACQUISITTION_SAMPLE_VOLTAGE_MIN)
#define DSO_CORE_TASK_MDMA_BLOCK_COUNT													1
#define DSO_CORE_TASK_MDMA_BLOCK_BUFFER_LENGTH(length)									(length*sizeof(uint16_t))
#define DSO_CORE_ACQUISITITON_BUFFER_NEXT_INDEX(x, size)								((x + size) >= DSO_CORE_TASK_SAMPLE_BUFFER_LENGTH ? 0 : (x + size))
#define DSO_CORE_ACQUISITTION_BUFFER_PER_INDEX(x, size)									((x < size) ? (DSO_CORE_TASK_SAMPLE_BUFFER_LENGTH - (size - x)) : (x - size))
#define DSO_CORE_ACQUISITTION_BUFFER_LEVEL												(DSO_CORE_ACQUISITTION_SAMPLE_LEVELS - 1)
#define DSO_CORE_ACQUISITTION_Y_PIXEL_MAX												(DSO_CORE_ACQUISITTION_Y_PIXELS_DISPLAY - 1)
#define DSO_CORE_ACQUISITTION_Y_START_OFFSET											0
#define DSO_CORE_ACQUISITTION_Y_END_OFFSET												1
#define DSO_CORE_ACQUISITTION_CONVERT_LEVEL(level)										\
(DSO_CORE_ACQUISITTION_SAMPLE_VOLTAGE_MIN + ((uint32_t)level * DSO_CORE_ACQUISITTION_SAMPLE_VOLTAGE_MAX / DSO_CORE_ACQUISITTION_BUFFER_LEVEL))
//--------------------------------------------------------//
#if(DSO_CORE_ACQUISITTION_INVERT_MODE == DSO_CORE_ACQUISITTION_INVERT_PIXEL)
	#define DSO_CORE_ACQUISITION_BUFFER_GET_PIXEL(level, range)							(DSO_CORE_ACQUISITTION_Y_PIXEL_MAX - ((uint32_t) level * DSO_CORE_ACQUISITTION_Y_PIXEL_MAX) / range)
#else
	#define DSO_CORE_ACQUISITION_BUFFER_GET_PIXEL(level, range)							(((uint32_t) level * DSO_CORE_ACQUISITTION_Y_PIXEL_MAX) / range)
#endif
//-------------------------------------------------------------------------------------------------------------------------//
__attribute__((section(".dma_buffer")))
static uint16_t acquisittionBuffer[DSO_CORE_TASK_SAMPLE_BUFFER_LENGTH];
static uint32_t writeIndex;
static uint32_t readIndex;
static DsoCoreAcquisittionBufferState memoryState;
static GraphicsPoint *point = NULL;
static uint32_t detectedSampleCount;
static uint32_t detectedSampleIndex;
static uint32_t maxSample;
static uint32_t minSample;
static uint32_t samplePerPixel = 100;
static uint32_t levelMax;
static uint32_t levelMin;
static uint32_t levelMaxChuck;
static uint32_t levelMinChuck;
static StaticSemaphore_t mutexStatic;
static SemaphoreHandle_t mutex;
//-------------------------------------------------------------------------------------------------------------------------//
static BaseType_t DsoCoreAcquisittionUnlock();
static void  DsoCoreAcquisittionSetNextReadIndex(uint32_t size);
static BaseType_t DsoCoreAcquisittionBlock(TickType_t tick);
static uint16_t *DsoCoreGetAcquisitionBufferNextWritePtr(uint32_t size);
static void DsoCoreGetPointPixel(uint32_t *pixel, uint32_t level, uint32_t offset, uint32_t levelMax, uint32_t levelMin);
static void DsoCoreGetPeakDetectedSamples(GraphicsPoint *ptr, uint32_t indexBufferStart, uint32_t *sampleIndex, uint32_t *maxSample, uint32_t *minSample, uint32_t *maxChuck, uint32_t *minChuck,  uint32_t levelMax, uint32_t levelMin, uint32_t scaleSample);
//-------------------------------------------------------------------------------------------------------------------------//

void DsoCoreAcquisittionSetLimitVoltage(uint32_t voltageMax, uint32_t voltageMin){
	levelMax = DSO_CORE_VOLTAGE_TO_ADC(voltageMax);
	levelMin = DSO_CORE_VOLTAGE_TO_ADC(voltageMin);
}

static BaseType_t DsoCoreAcquisittionBlock(TickType_t tick){
	return xSemaphoreTake(mutex, tick);
}

static BaseType_t DsoCoreAcquisittionUnlock(){
	return xSemaphoreGive(mutex);
}

void DsoCoreAcquisittionCopyBuffer(uint16_t *src, uint32_t size){
	DsoCoreAcquisittionBlock(DSO_CORE_ACQUISITTION_TIME_FOREVER);
	uint16_t *des = DsoCoreGetAcquisitionBufferNextWritePtr(size);
	MdmaContinuousMemory(
		(uint32_t*) src,
		(uint32_t*) des,
		DSO_CORE_TASK_MDMA_BLOCK_BUFFER_LENGTH(size),
		DSO_CORE_TASK_MDMA_BLOCK_COUNT
	);
	DsoCoreAcquisittionUnlock();
}

void DsoCoreAcquisitonInit(){
	mutex = xSemaphoreCreateMutexStatic(&mutexStatic);
}

static uint16_t *DsoCoreGetAcquisitionBufferNextWritePtr(uint32_t size){
	if(memoryState == DSO_CORE_TASK_ACQUISITTION_BUFFER_MEMORY_EMPTY){
		memoryState = DSO_CORE_TASK_ACQUISITTION_BUFFER_MEMORY_AVAILABLE;
		return acquisittionBuffer;
	}
	uint32_t offset = DSO_CORE_ACQUISITITON_BUFFER_NEXT_INDEX(writeIndex, size);
	writeIndex = offset;
	return acquisittionBuffer + offset;
}

uint16_t *DsoCoreGetAcquisitionBufferPerWritePtr(uint32_t size){
	return acquisittionBuffer + DSO_CORE_ACQUISITTION_BUFFER_PER_INDEX(readIndex, size);
}

static void DsoCoreGetPointPixel(uint32_t *pixel, uint32_t level, uint32_t offset, uint32_t levelMax, uint32_t levelMin){
	if(level > levelMax){
		level = levelMax - levelMin;
	} else if(level < levelMin){
		level = 0;
	} else
		level -= levelMin;
	*pixel = DSO_CORE_ACQUISITION_BUFFER_GET_PIXEL(level, (levelMax - levelMin)) + offset;
}

static void DsoCoreGetPeakDetectedSamples(GraphicsPoint *ptr, uint32_t indexBufferStart, uint32_t *sampleIndex, uint32_t *maxSample, uint32_t *minSample, uint32_t *maxChuck, uint32_t *minChuck,  uint32_t levelMax, uint32_t levelMin, uint32_t scaleSample){
	uint32_t remaining;
	uint32_t indexPoint = *sampleIndex / scaleSample;
	uint32_t index = indexBufferStart;
	const uint32_t latchIndex = scaleSample - 1;
	const uint32_t size = scaleSample * DSO_CORE_ACQUISITTION_X_PIXELS_DISPLAY;
	for(uint32_t i = 0; i < size; i++){
		remaining = *sampleIndex % scaleSample;
		if(remaining == 0){
			indexPoint = *sampleIndex / scaleSample;
			*maxSample = *minSample = acquisittionBuffer[index];
		}
		if(*maxSample < acquisittionBuffer[index]){
			*maxSample = acquisittionBuffer[index];
		} else if(*minSample > acquisittionBuffer[index]){
			*minSample = acquisittionBuffer[index];
		}
		if(remaining == latchIndex){
			DsoCoreGetPointPixel(&ptr[indexPoint].start, *maxSample, DSO_CORE_ACQUISITTION_Y_START_OFFSET, levelMax, levelMin);
			DsoCoreGetPointPixel(&ptr[indexPoint].end, *minSample, DSO_CORE_ACQUISITTION_Y_END_OFFSET, levelMax, levelMin);
			if(*maxChuck < *maxSample)
				*maxChuck = *maxSample;
			if(*minChuck > *minSample)
				*minChuck = *minSample;
		}
		index++;
		(*sampleIndex)++;
		if(index == DSO_CORE_TASK_SAMPLE_BUFFER_LENGTH)
			index = 0;
	}
}

static uint32_t DsoCoreGetAcquisittionBufferSize(){
	uint32_t size = 0;
	if(memoryState != DSO_CORE_TASK_ACQUISITTION_BUFFER_MEMORY_EMPTY){
		if(readIndex < writeIndex)
			size += (writeIndex - readIndex);
		else
			size += (DSO_CORE_TASK_SAMPLE_BUFFER_LENGTH - readIndex) + writeIndex;
	}
	return size;
}

static void DsoCoreAcquisittionSetNextReadIndex(uint32_t size){
	readIndex += size;
	if(readIndex > (DSO_CORE_TASK_SAMPLE_BUFFER_LENGTH - 1))
		readIndex -= DSO_CORE_TASK_SAMPLE_BUFFER_LENGTH;

}

DsoCoreProcessAcquisitionBufferChunkResult DsoCoreProcessAcquisitionBufferChunk(GraphicsPoint *ptr, uint32_t *voltageMax, uint32_t *voltageMin){
	DsoCoreAcquisittionBlock(DSO_CORE_ACQUISITTION_TIME_FOREVER);
	uint32_t size = DsoCoreGetAcquisittionBufferSize();
	uint32_t samplesRequired = samplePerPixel * DSO_CORE_ACQUISITTION_X_PIXELS_DISPLAY;
	if(size < samplesRequired){
		DsoCoreAcquisittionUnlock();
		return DSO_CORE_PROCESS_ACQUISITION_BUFFER_CHUNK_FAILED;
	}
	maxSample = minSample = levelMaxChuck = levelMinChuck = acquisittionBuffer[readIndex];
	detectedSampleCount = 0;
	DsoCoreGetPeakDetectedSamples(
		ptr,
		readIndex,
		&detectedSampleCount,
		&levelMaxChuck,
		&levelMinChuck,
		&maxSample,
		&minSample,
		levelMax,
		levelMin,
		samplePerPixel
	);
	*voltageMax = DSO_CORE_ACQUISITTION_CONVERT_LEVEL(levelMaxChuck);
	*voltageMin = DSO_CORE_ACQUISITTION_CONVERT_LEVEL(levelMinChuck);
	DsoCoreAcquisittionSetNextReadIndex(samplesRequired);
	DsoCoreAcquisittionUnlock();
	return DSO_CORE_PROCESS_ACQUISITION_BUFFER_CHUNK_SUCCESS;
}
