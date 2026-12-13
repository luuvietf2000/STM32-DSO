#include "St7789DmaMemory.h"
#include "semphr.h"
//------------------------------------------------------------------------------------------------//
#define ST7789_DMA_SIZE_AVAILABLE
#define ST7789_DMA_MEMORY_IS_IN_RANGE(value, start, end)							(end > value && value > start)
//------------------------------------------------------------------------------------------------//
static void St7789DmaMemoryPushBlockNotUsed(St7789DmaMemoryBlock *block);
static void St7789DmaMemoryBlockNotUsedListInit(uint32_t index);
static void St7789DmaMemoryBlockFreeListInit(uint32_t index);
static St7789DmaMemoryBlock* St7789DmaMemoryGetBlockNotUsed();
static uint32_t St7789DmaMemoryAllocBlock(St7789DmaMemoryBlock *block, uint32_t allocationSize);
static void St7789DmaMemoryMergeBlock(uint32_t start, uint32_t end);
static uint32_t St7789DmaMemoryGetSizeAvailable(St7789DmaMemoryBlock ** block, uint32_t preferredSize, uint32_t fallbackSize);
static void St7789DmaMemoryTaskWake(uint32_t size);
static void St7789DmaMemorySetBlock(St7789DmaMemoryBlock *current, uint32_t start, uint32_t end, St7789DmaMemoryBlock *pre, St7789DmaMemoryBlock *next);
//------------------------------------------------------------------------------------------------//
__attribute__((section(".dma_buffer")))
static uint8_t dmaMemory[ST7789_DMA_MEMORY];
static St7789DmaMemoryBlock poolBlock[ST7789_MSG_POOL_ITEM_LENGTH];
static St7789DmaMemoryBlock *headBlockFree;
static St7789DmaMemoryBlock *headBlockNotUsed;
static uint32_t fallback;
//------------------------------------------------------------------------//
static StaticSemaphore_t mutexBuffer;
static SemaphoreHandle_t mutex;
static St7789TaskStatus taskSleepStatus;
static StaticSemaphore_t semaphoreBuffer;
static SemaphoreHandle_t semaphore;
//------------------------------------------------------------------------------------------------//

/**
 * @brief Wakes the ST7789 memory task when the available memory reaches the fallback size.
 *
 * @param size Current available memory size.
 *
 * @note Gives the semaphore only if the task is sleeping and the size meets the fallback requirement.
 */

static void St7789DmaMemoryTaskWake(uint32_t size){
	if(size < fallback)
		return;
	if(taskSleepStatus == ST7789_TASK_SLEEP){
		taskSleepStatus = ST7789_TASK_WAKE;
		xSemaphoreGive(semaphore);
	}
}

/**
 * @brief Initializes a memory block with its address range and linked-list neighbors.
 *
 * @param current Pointer to the memory block to initialize.
 * @param start Starting address of the memory block.
 * @param end Ending address of the memory block.
 * @param pre Pointer to the previous memory block.
 * @param next Pointer to the next memory block.
 */

static void St7789DmaMemorySetBlock(St7789DmaMemoryBlock *current, uint32_t start, uint32_t end, St7789DmaMemoryBlock *pre, St7789DmaMemoryBlock *next){
	current->per = pre;
	current->next = next;
	current->start = start;
	current->end = end;
}

/**
 * @brief Initializes the free-list with a single block covering the entire memory pool.
 *
 * @param index Memory block index reserved for initialization.
 *
 * @note Sets the initial block as the free-list head.
 */

static void St7789DmaMemoryBlockFreeListInit(uint32_t index){
	headBlockFree = poolBlock;
	St7789DmaMemorySetBlock(
		poolBlock,
		0,
		ST7789_DMA_MEMORY - ST7789_DMA_MEMORY_ONE_INDEX,
		NULL,
		NULL
	);
}

/**
 * @brief Initializes the unused block list by adding available blocks to it.
 *
 * @param index Starting index of the blocks to add to the unused list.
 *
 * @note Adds all remaining blocks from the specified index to the unused block list.
 */

static void St7789DmaMemoryBlockNotUsedListInit(uint32_t index){
	for(uint32_t i = index; i < ST7789_MSG_POOL_ITEM_LENGTH; i++)
		St7789DmaMemoryPushBlockNotUsed(poolBlock + i);
}

/**
 * @brief Initializes the ST7789 DMA memory manager.
 *
 * @note Creates the mutex and semaphore, initializes the task state,
 *       and sets up the free and unused memory block lists.
 */

void St7789DmaMemoryInit(){
	mutex = xSemaphoreCreateMutexStatic(&mutexBuffer);
	semaphore = xSemaphoreCreateBinaryStatic(&semaphoreBuffer);
	taskSleepStatus = ST7789_TASK_WAKE;
	St7789DmaMemoryBlockFreeListInit(ST7789_DMA_MEMORY_FREE_BLOCK_INDEX_IN_POOL);
	St7789DmaMemoryBlockNotUsedListInit(ST7789_DMA_MEMORY_FREE_BLOCK_INDEX_IN_POOL);
}

/**
 * @brief Releases a previously allocated DMA memory region.
 *
 * @param start Starting address offset of the memory region.
 * @param size Size of the memory region to release.
 *
 * @note Merges the released region into the free memory list under mutex protection.
 */

void St7789DmaMemoryFree(uint32_t start, uint32_t size){
	xSemaphoreTake(mutex, ST7789_TIMEOUT_FOREVER);
	St7789DmaMemoryMergeBlock(start, start + size - ST7789_DMA_MEMORY_ONE_INDEX);
	xSemaphoreGive(mutex);
}

/**
 * @brief Merges a released memory region into the free block list.
 *
 * @param start Starting address offset of the released region.
 * @param end Ending address offset of the released region.
 *
 * @note Merges adjacent free blocks when possible to reduce memory fragmentation.
 * @note Returns unused block descriptors to the unused list and wakes the memory task
 *       when the resulting free block meets the fallback size requirement.
 */

static void St7789DmaMemoryMergeBlock(uint32_t start, uint32_t end){
	St7789DmaMemoryBlock *current = headBlockFree;
	St7789DmaMemoryBlock *pre = NULL;
	while(current != NULL && current->start < start){
		if(current->end + 1 == start){
			current->end = end;
			St7789DmaMemoryBlock *next = current->next;
			if(next != NULL && end + 1 == next->start){
				current->end = next->end;
				current->next = next->next;
				if(current->next != NULL)
					current->next->per = current;
				St7789DmaMemoryPushBlockNotUsed(next);
			}
			St7789DmaMemoryTaskWake(current->end - current->start + ST7789_DMA_MEMORY_ONE_INDEX);
			return;
		}
		pre = current;
		current = current->next;
	}
	if(current != NULL && current->start == end + 1){
		current->start = start;
		St7789DmaMemoryTaskWake(current->end - current->start + ST7789_DMA_MEMORY_ONE_INDEX);
		return;
	}
	St7789DmaMemoryBlock *block = St7789DmaMemoryGetBlockNotUsed();
	block->start = start;
	block->end = end;
	if(headBlockFree == NULL){
		headBlockFree = block;
	    block->per = NULL;
	    block->next = NULL;
	} else{
		if(pre != NULL)
			pre->next = block;
		else
			headBlockFree = block;
		block->per = pre;
		block->next = current;

		if(current != NULL)
			current->per = block;
	}
	//St7789DmaMemoryTaskWake(current->end - current->start + ST7789_DMA_MEMORY_ONE_INDEX);
	St7789DmaMemoryTaskWake(end - start + ST7789_DMA_MEMORY_ONE_INDEX);
}

/**
 * @brief Pushes a memory block descriptor onto the unused block list.
 *
 * @param block Pointer to the memory block descriptor to add.
 *
 * @note Inserts the block at the head of the unused list.
 */

static void St7789DmaMemoryPushBlockNotUsed(St7789DmaMemoryBlock *block){
	block->next = headBlockNotUsed;
	headBlockNotUsed = block;
}

/**
 * @brief Retrieves a memory block descriptor from the unused block list.
 *
 * @return Pointer to the first unused block descriptor.
 *
 * @note Removes the returned block from the head of the unused list.
 */

static St7789DmaMemoryBlock* St7789DmaMemoryGetBlockNotUsed(){
	St7789DmaMemoryBlock* block = headBlockNotUsed;
	headBlockNotUsed = block->next;
	return block;
}

/**
 * @brief Allocates memory from a free block.
 *
 * @param block Pointer to the free memory block.
 * @param allocationSize Number of memory units to allocate.
 *
 * @return Starting address offset of the allocated memory region.
 *
 * @note Splits the free block if it is larger than the requested size;
 *       otherwise, removes the entire block from the free list and returns its descriptor to the unused list.
 */

static uint32_t St7789DmaMemoryAllocBlock(St7789DmaMemoryBlock *block, uint32_t allocationSize){
	uint32_t size = block->end - block->start + ST7789_DMA_MEMORY_ONE_INDEX;
	uint32_t index = block->start;
	if(size > allocationSize){
		block->start += allocationSize;
		return index;
	} else{
        St7789DmaMemoryBlock *pre = block->per;
        St7789DmaMemoryBlock *next = block->next;
        if (pre != NULL)
			pre->next = next;
		else
			headBlockFree = next;
		if (next != NULL)
			next->per = pre;
		St7789DmaMemoryPushBlockNotUsed(block);
	}
	return index;
}

/**
 * @brief Finds a suitable free memory block based on the preferred and fallback sizes.
 *
 * @param block Pointer to the variable that receives the selected free block.
 * @param preferredSize Preferred memory allocation size.
 * @param fallbackSize Minimum acceptable memory allocation size.
 *
 * @return Selected allocation size, or ST7789_DMA_MEMORY_SIZE_EMPTY if no suitable block is available.
 *
 * @note Prioritizes an exact preferred-size block, then searches for a suitable block
 *       that satisfies the preferred or fallback size requirements.
 */

static uint32_t St7789DmaMemoryGetSizeAvailable(St7789DmaMemoryBlock ** block, uint32_t preferredSize, uint32_t fallbackSize){
	uint32_t size;
	uint32_t allocationSize = UINT32_MAX;
	St7789DmaMemoryBlock *current = headBlockFree;
	while(current != NULL){
		size = current->end - current->start + ST7789_DMA_MEMORY_ONE_INDEX;
		if(preferredSize == size){
			*block = current;
			return size;
		} else if(size > preferredSize && (size < allocationSize || allocationSize < preferredSize)){
			allocationSize = preferredSize;
			*block = current;
		} else if(
				(UINT32_MAX == allocationSize && size >= fallbackSize)|| (
						ST7789_DMA_MEMORY_IS_IN_RANGE(size, fallbackSize, preferredSize)
						&& ST7789_DMA_MEMORY_IS_IN_RANGE(allocationSize, fallbackSize, preferredSize)
						&& allocationSize > size
				)
			){
			allocationSize = fallbackSize;
			*block = current;
		}
		current = current->next;
	}
	return allocationSize == UINT32_MAX ? ST7789_DMA_MEMORY_SIZE_EMPTY : allocationSize;
}

/**
 * @brief Allocates a DMA memory region with preferred and fallback size requirements.
 *
 * @param preferredSize Preferred memory allocation size.
 * @param fallbackSize Minimum acceptable memory allocation size.
 * @param index Pointer to the variable that receives the allocated memory offset.
 * @param size Pointer to the variable that receives the actual allocated size.
 *
 * @return Pointer to the allocated DMA memory region.
 *
 * @note Blocks the calling task until a suitable free memory block becomes available.
 *       Uses a semaphore to wait for memory availability when allocation cannot be satisfied.
 */

uint8_t* St7789DmaMemoryAlloc(uint32_t preferredSize, uint32_t fallbackSize, uint32_t *index, uint32_t *size){
	St7789DmaMemoryBlock *block;
	*size = 0;
	while(*size == 0){
		xSemaphoreTake(mutex, ST7789_TIMEOUT_FOREVER);
		*size = St7789DmaMemoryGetSizeAvailable(&block, preferredSize, fallbackSize);
		if(*size != 0){
			*index = St7789DmaMemoryAllocBlock(block, *size);
			xSemaphoreGive(mutex);
		} else{
			fallback = fallbackSize;
			taskSleepStatus = ST7789_TASK_SLEEP;
			xSemaphoreGive(mutex);
			xSemaphoreTake(semaphore, portMAX_DELAY);
		}
	}
	return dmaMemory + *index;
}
