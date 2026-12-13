#include "St7789Queue.h"
#include "FreeRTOS.h"

//------------------------------------------------------------------------------------------------//
static St7789Msg pool[ST7789_MSG_POOL_ITEM_LENGTH];
static St7789TaskQueue queue;
//------------------------------------------------------------------------------------------------//
static BaseType_t St7789FreeQueuePush(St7789Msg *msg, TickType_t tick);
static BaseType_t St7789FreeQueuePop(St7789Msg **msg, TickType_t tick);
static BaseType_t St7789ReadyQueuePush(St7789Msg *msg, TickType_t tick);
static BaseType_t St7789ReadyQueuePop(St7789Msg **msg, TickType_t tick);
static void St7789SendMsg(St7789MsgParam *param, St7789MsgType type, TickType_t tick);
//------------------------------------------------------------------------------------------------//

/**
 * @brief Initializes the ST7789 message queues.
 *
 * @note Creates the free and ready message queues, then adds all message pool
 *       items to the free queue.
 */

void St7789QueueInit(){
	queue.free = xQueueCreate(ST7789_MSG_POOL_ITEM_LENGTH, sizeof(St7789Msg*));
	queue.ready = xQueueCreate(ST7789_MSG_POOL_ITEM_LENGTH, sizeof(St7789Msg*));
	for(uint32_t i = 0; i < ST7789_MSG_POOL_ITEM_LENGTH; i++){
		St7789FreeQueuePush(pool + i, ST7789_TIMEOUT_FOREVER);
	}
}

/**
 * @brief Pushes a message into the free message queue.
 * @param msg Pointer to the message to enqueue.
 * @param tick Maximum time to wait for queue space.
 * @return pdPASS if successful; otherwise, an error code.
 */

static BaseType_t St7789FreeQueuePush(St7789Msg *msg, TickType_t tick){
	return xQueueSend(queue.free, &msg, tick);
}

/**
 * @brief Retrieves a message from the free message queue.
 * @param msg Pointer to the variable that receives the message pointer.
 * @param tick Maximum time to wait for a message.
 * @return pdPASS if successful; otherwise, an error code.
 */

static BaseType_t St7789FreeQueuePop(St7789Msg **msg, TickType_t tick){
	return xQueueReceive(queue.free, msg, tick);
}

/**
 * @brief Pushes a message into the ready message queue.
 * @param msg Pointer to the message to enqueue.
 * @param tick Maximum time to wait for queue space.
 * @return pdPASS if successful; otherwise, an error code.
 */


static BaseType_t St7789ReadyQueuePush(St7789Msg *msg, TickType_t tick){
	return xQueueSend(queue.ready, &msg, tick);
}

/**
 * @brief Retrieves a message from the ready message queue.
 * @param msg Pointer to the variable that receives the message pointer.
 * @param tick Maximum time to wait for a message.
 * @return pdPASS if successful; otherwise, an error code.
 */

static BaseType_t St7789ReadyQueuePop(St7789Msg **msg, TickType_t tick){
	return xQueueReceive(queue.ready, msg, tick);
}

/**
 * @brief Retrieves a free message, initializes it, and sends it to the ready queue.
 *
 * @param param Pointer to the message parameters.
 * @param type Message type.
 * @param tick Maximum time to wait for queue operations.
 *
 * @note Gets a message from the free queue, uses it to store the message data,
 *       then pushes it into the ready queue.
 */

static void St7789SendMsg(St7789MsgParam *param, St7789MsgType type, TickType_t tick){
	St7789Msg *msg = NULL;
	if(St7789FreeQueuePop(&msg, ST7789_TIMEOUT_FOREVER) != pdPASS)
		return;
	msg->type = type;
	msg->param = *param;
	St7789ReadyQueuePush(msg, ST7789_TIMEOUT_FOREVER);
}

/**
 * @brief Retrieves a message from the ready queue, processes it, and returns it to the free queue.
 *
 * @param callback Function to process the retrieved message.
 * @param tick Maximum time to wait for queue operations.
 *
 * @note Invokes the callback with the retrieved message, then returns the message
 *       descriptor to the free queue for reuse.
 */

void St7789ReadMsg(void (*callback) (St7789Msg *msg), TickType_t tick){
	St7789Msg *msg = NULL;
	if(St7789ReadyQueuePop(&msg, ST7789_TIMEOUT_FOREVER) != pdPASS)
		return;
	callback(msg);
	St7789FreeQueuePush(msg, ST7789_TIMEOUT_FOREVER);
}

/**
 * @brief Sends a message to configure the ST7789 display area.
 *
 * @param xStart Starting column address.
 * @param xEnd Ending column address.
 * @param yStart Starting row address.
 * @param yEnd Ending row address.
 *
 * @note Stores the area coordinates in the message parameters and sends
 *       the message to the ready queue.
 */

void St7789SetAreaMsgParameter(uint16_t xStart, uint16_t xEnd, uint16_t yStart, uint16_t yEnd){
	St7789MsgParam param;
	St7789SetAreaMsg *area = &param.area;
	area->xStart = xStart;
	area->xEnd = xEnd;
	area->yStart = yStart;
	area->yEnd = yEnd;
	St7789SendMsg(&param, ST7789_SET_AREA, ST7789_TIMEOUT_FOREVER);
}

/**
 * @brief Sends a message to transfer data to the ST7789 display.
 *
 * @param data Pointer to the data buffer to transfer.
 * @param dataSize Size of the data buffer in bytes.
 * @param blockIndexStart Starting index of the memory block.
 * @param transferCount Number of transfer operations.
 *
 * @note Stores the transfer parameters in a message and sends it to the ready queue.
 */

void St7789TransferDataMsgParameter(uint8_t *data, uint32_t dataSize, uint32_t blockIndexStart, uint32_t transferCount){
	St7789MsgParam param;
    St7789TransferDataMsg *transfer = &param.transferData;
    transfer->data = data;
    transfer->dataSize = dataSize;
    transfer->transferCount = transferCount;
    transfer->blockIndexStart = blockIndexStart;
    St7789SendMsg(&param, ST7789_TRANSFER_DATA, ST7789_TIMEOUT_FOREVER);
}
