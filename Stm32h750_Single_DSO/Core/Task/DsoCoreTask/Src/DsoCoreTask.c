#include "DsoCoreTask.h"
#include "UiControllerTask.h"
#include "Timer.h"
#include "UiControllerTaskConf.h"
#include "UiControllerTaskWaveformQueue.h"
#include "Acquisittion.h"
#include "Dso_Core_Acquisittion_Buffer.h"
#include "MdmaCopy.h"

//----------------------------------------------------------------------------------------------------------//
static void DsoCoreSendAcquisittionCopyBufferRequest(uint16_t *ptr, uint32_t size);
static void DsoCoreAcquisittionCopyBufferHandle(DsoCoreAcquisittionCopyBufferMsg *param);
//----------------------------------------------------------------------------------------------------------//
void DsoCoreHandle(DsoCoreMsg *msg){
	switch(msg->type){
		case DSO_CORE_MSG_ACQUISITTION_COPY_BUFFER:
			DsoCoreAcquisittionCopyBufferHandle(&msg->param.acquisittionCopyBufferParam);
			break;
	}
}

void DsoCoreInit(){
	DsoCoreAcquisitonInit();
	SignalSamplerSetupCallback(DsoCoreSendAcquisittionCopyBufferRequest);
}

static void DsoCoreAcquisittionCopyBufferHandle(DsoCoreAcquisittionCopyBufferMsg *param){
	DsoCoreAcquisittionCopyBuffer(
		param->ptr,
		param->size
	);
}

static void DsoCoreSendAcquisittionCopyBufferRequest(uint16_t *ptr, uint32_t size){
	DsoCoreMsgParam param;
	param.acquisittionCopyBufferParam.ptr = ptr;
	param.acquisittionCopyBufferParam.size = size;
	DsoCoreSendMsgFromIsr(DSO_CORE_MSG_ACQUISITTION_COPY_BUFFER, &param);
}

