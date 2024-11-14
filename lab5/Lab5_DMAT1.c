//Lab 5 - Task 1: DMA Performance Example
/*
 * This task is done simply to show the benefits of using the DMA in moving data. In this task, the DMA
 * should be configured to move data from one C buffer to another C buffer. To accomplish this, the DMA
 * stream should be configured in normal mode and in the memory-to-memory direction. Reviewing the requirements
 * for this “direction” is strongly suggested (R3 p.250). For implementation of the DMA, using
 * the interrupt functionality is preferred, though polling is acceptable. It should be noted that the HAL
 * documentation R2 states that the polling operation is included for legacy compatibility only.
 *
 * Two separate “algorithms” for copying the buffers should exist in this task: one purely implemented in
 * software and one using the DMA. Both of the methods should be timed using the Data Watchpoint Trigger
 * (DWT) module’s Cycle Counter, CYCCNT. Functionality for using the DWT_CYCCNT has been implemented
 * within the template project as documentation for implementation is sparse3.
 *
 * Several evaluations of this task’s final code should be done with varying length buffers (e.g., 10, 100, 1000)
 * and different variable types and associated DMA widths (e.g., uint8_t, uin16_t, and uint32_t), with this data
 * being presented within the Laboratory Report.
 *
 */
#include "init.h"
#include<stdint.h>
#include<stdlib.h>

DMA_HandleTypeDef dma2;

uint32_t tenElems1[10];
uint32_t tenElems2[10];
uint32_t hundredElems1[100];
uint32_t hundredElems2[100];
uint32_t thousandElems1[1000];
uint32_t thousandElems2[1000];

uint32_t debugStatus = 0U;
uint32_t dmaCycle = 0U;
uint32_t softCycle = 0U;

void configureDMA(DMA_HandleTypeDef *hdma);

int main(void) {
	Sys_Init();
	configureDMA(&dma2);
	HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);
	int copiedSuccess = 1;
	for (int i = 0; i < 10; i++) {
		tenElems1[i] = 1;
		tenElems2[i] = 2;
	}
	// Enable the DWT_CYCCNT register
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	DWT->LAR = 0xC5ACCE55;
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;


	DWT->CYCCNT = 0; // Clear the cycle counter
	uint32_t cycles = DWT->CYCCNT; // Store the cycle counter
	debugStatus = HAL_DMA_Start(&dma2, (uint32_t)(tenElems1), (uint32_t)(tenElems2), 10);
	cycles = DWT->CYCCNT; // Store the cycle counter
	dmaCycle = cycles;

	for (int i = 0; i < 10; i++) {
		if (tenElems1[i] != tenElems2[i]) {
			copiedSuccess = 0;
			break;
		}
	}
	if (copiedSuccess == 1) {
		printf("Copied all values in software\r\n");
	}
	else {
		printf("Did not copy values over successfully\r\n");
	}
	for (int i = 0; i < 10; i++) {
		tenElems1[i] = 1;
		tenElems2[i] = 2;
	}
	DWT->CYCCNT = 0; // Clear the cycle counter
	for (int i = 0; i < 10; i++) {
		tenElems1[i] = tenElems2[i];
	}
	cycles = DWT->CYCCNT; // Store the cycle counter
	copiedSuccess = 1;
	for (int i = 0; i < 10; i++) {
		if (tenElems1[i] != tenElems2[i]) {
			copiedSuccess = 0;
			break;
		}
	}
	if (copiedSuccess == 1) {
		printf("Copied all values in software\r\n");
	}
	else {
		printf("Did not copy values over successfully\r\n");
	}
	softCycle = cycles;

	printf("Software copying took %lu CPU cycles\r\n", softCycle);
	//printf("DMA copying took %lu CPU cycles\r\n", dmaCycle);

	while(1);
}

void configureDMA(DMA_HandleTypeDef *hdma) {
	hdma->Instance = DMA2_Stream0;
	hdma->Init.Direction = DMA_MEMORY_TO_MEMORY;
	hdma->Init.Mode = DMA_NORMAL;
	hdma->Init.Channel = DMA_CHANNEL_0;
	hdma->Init.MemInc = DMA_MINC_ENABLE;
	hdma->Init.PeriphInc = DMA_PINC_ENABLE;
	hdma->Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
	hdma->Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;

	HAL_DMA_Init(hdma);
}

void DMA_IRQHandler(void) {
	HAL_DMA_IRQHandler(&dma2);
}

void XferHalfCpltCallback(DMA_HandleTypeDef *hdma) {
	//can do stuff
}

void XferErrorCallback(DMA_HandleTypeDef *hdma) {
	//error handling stuff
}

void smallTest(void) {

}
