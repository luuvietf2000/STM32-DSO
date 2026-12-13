#include "St7789Task.h"
#include "St7789.h"
//------------------------------------------------------------------------------------------------//
static void St7789HandleSetAreaMsg(St7789SetAreaMsg *area);
static void St7789HandleTransferData(St7789TransferDataMsg *transferData);
//------------------------------------------------------------------------------------------------//

/**
 * @brief Dispatches an ST7789 message to its corresponding handler.
 *
 * @param msg Pointer to the message to process.
 *
 * @note Selects the appropriate handler based on the message type.
 */

void St7789TaskHandle(St7789Msg *msg){
	switch(msg->type){
		case ST7789_SET_AREA:
			St7789HandleSetAreaMsg(&msg->param.area);
			break;
		case ST7789_TRANSFER_DATA:
			St7789HandleTransferData(&msg->param.transferData);
			break;
		default:
			break;
	}
}

/**
 * @brief Configures the ST7789 display area and starts data transfer.
 *
 * @param area Pointer to the display area configuration.
 *
 * @note Sets the column and row address ranges before requesting data transfer to start.
 */

static void St7789HandleSetAreaMsg(St7789SetAreaMsg *area){
	St7789SetColumnAddress(area->xStart, area->xEnd);
	St7789SetRowAddress(area->yStart, area->yEnd);
	St7789RequestStartTransferData();
}

/**
 * @brief Transfers data to the ST7789 display and releases the allocated memory block.
 *
 * @param transferData Pointer to the transfer data configuration.
 *
 * @note Writes the specified data to the display for the configured number of transfers, then frees the associated DMA memory block.
 */

static void St7789HandleTransferData(St7789TransferDataMsg *transferData){
	for(uint32_t count = 0; count < transferData->transferCount; count++){
		St7789WriteData(transferData->data, transferData->dataSize);
	}
	St7789DmaMemoryFree(transferData->blockIndexStart, transferData->dataSize);
}
