//Lab 5 - Task 3: IIR Filter DMA
/*
 * Copy the lab 4 task 4 code into this project. Modify the code such that a circular DMA stream takes the
 * ADC output and places it in a buffer. Similarly, the DAC should be loaded from a circular DMA stream.
 * The trigger for both of the DMA streams should be provided from a single timer, running at a relatively
 * fast rate (e.g., 100 kHz). Set the length of the DMA buffers to be much larger than 1 (e.g., 100-1000).
 * Once half the ADC buffer is filled the filled portion of the ADC DMA buffer should be filtered and saved
 * into the corresponding locations in the DAC DMA buffer. This configuration allows for the program to
 * process a large chunck of information at a time while simutaneously allowing data to be captured and/or
 * transmitted at the same time. This is a more efficient approach; however, the aggregation of samples prior
 * to processing will cause the filter to have a high delay or latency as the DAC data is delayed by the time
 * it takes to transmit one-half of the output buffer. This delay will manifest itself in the phase response of
 * the filter; causing it to be significantly distorted as compared to Lab 4.
 *
 */
#include "init.h"

DAC_HandleTypeDef hdac;
DAC_ChannelConfTypeDef sConfig;
GPIO_InitTypeDef GPIO_InitStruct;
GPIO_InitTypeDef analogPin;
ADC_HandleTypeDef adcHandler;
ADC_ChannelConfTypeDef adcChannel;
DMA_HandleTypeDef dmaRx;
DMA_HandleTypeDef dmaTx;
TIM_HandleTypeDef tim6;
TIM_ClockConfigTypeDef sClockSourceConfig;
TIM_MasterConfigTypeDef sMasterConfig;

uint16_t fullFlag = 0;
uint16_t halfFlag = 0;
uint32_t adcBuffer[100];
uint32_t dacBuffer[100];

void configureADC(ADC_HandleTypeDef *hadc);
void configureDAC(void);
void configureTimer(TIM_HandleTypeDef* hTim);
void configureDMA_Rx(DMA_HandleTypeDef *hdma);
void configureDMA_Tx(DMA_HandleTypeDef *hdma);

int main(void) {
	Sys_Init();
	configureDAC();
	configureADC(&adcHandler);
	configureTimer(&tim6);
	configureDMA_Rx(&dmaRx);
	configureDMA_Tx(&dmaTx);

	 __HAL_LINKDMA(&adcHandler, DMA_Handle, dmaRx);
	 __HAL_LINKDMA(&hdac, DMA_Handle1, dmaTx);

	 for (int i = 0; i < 100; i++){
		 dacBuffer[i] = 1000;
	 }

	 HAL_ADC_Start_DMA(&adcHandler, adcBuffer, 100);
	 HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, dacBuffer, 100, DAC_ALIGN_12B_R);
	 while(1) {
		if (halfFlag) {
			for (int i = 0; i < 50; i++) {
				dacBuffer[i] = (0.3125 * adcBuffer[i] + 0.240385 * adcBuffer[(i-1)%100] + 0.3125 * adcBuffer[(i-2)%100] + 0.296875 * dacBuffer[(i-1)%100]);
				//dacBuffer[i] = adcBuffer[i];
			}
			halfFlag = 0;
		}

		if(fullFlag){
			for (int i = 51; i < 100; i++) {
				//dacBuffer[i] = adcBuffer[i];
				dacBuffer[i] = (0.3125 * adcBuffer[i] + 0.240385 * adcBuffer[(i-1)%100] + 0.3125 * adcBuffer[(i-2)%100] + 0.296875 * dacBuffer[(i-1)%100]);
			}
			fullFlag = 0;
		}
	 }
}

void configureDAC(void) {
	__HAL_RCC_DAC_CLK_ENABLE();
	hdac.Instance = DAC;
	HAL_DAC_Init(&hdac);

	sConfig.DAC_Trigger = DAC_TRIGGER_T6_TRGO;

	sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;

	HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_1);

	HAL_DAC_Init(&hdac);
	HAL_DAC_Start(&hdac, DAC_CHANNEL_1);
}

void configureDMA_Rx(DMA_HandleTypeDef *hdma) {
	HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);
	hdma->Instance = DMA2_Stream0;
	hdma->Init.Direction = DMA_PERIPH_TO_MEMORY;
	hdma->Init.Mode = DMA_CIRCULAR;
	hdma->Init.Channel = DMA_CHANNEL_0;
	hdma->Init.MemInc = DMA_MINC_ENABLE;
	hdma->Init.PeriphInc = DMA_PINC_DISABLE;
	hdma->Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
	hdma->Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;

	HAL_DMA_Init(hdma);
}

void configureDMA_Tx(DMA_HandleTypeDef *hdma) {
	HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);
	hdma->Instance = DMA1_Stream5;
	hdma->Init.Direction = DMA_MEMORY_TO_PERIPH;
	hdma->Init.Mode = DMA_CIRCULAR;
	hdma->Init.Channel = DMA_CHANNEL_7;
	hdma->Init.MemInc = DMA_MINC_ENABLE;
	hdma->Init.PeriphInc = DMA_PINC_DISABLE;
	hdma->Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
	hdma->Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;

	HAL_DMA_Init(hdma);
}

void HAL_DAC_MspInit(DAC_HandleTypeDef *hdac) {
	GPIO_InitStruct.Pin = GPIO_PIN_4;
	GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

void configureADC(ADC_HandleTypeDef *hadc) {
	HAL_NVIC_EnableIRQ(ADC_IRQn);

	//Defining ADC1 parameters
	hadc->Instance = ADC1;
	hadc->Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
	hadc->Init.Resolution = ADC_RESOLUTION_12B;
	hadc->Init.EOCSelection = ADC_EOC_SEQ_CONV;
	hadc->Init.ExternalTrigConv = ADC_EXTERNALTRIGCONV_T6_TRGO;
	hadc->Init.ContinuousConvMode = DISABLE;
	hadc->Init.ScanConvMode = DISABLE;
	hadc->Init.DiscontinuousConvMode = DISABLE;
	hadc->Init.DataAlign = ADC_DATAALIGN_RIGHT;
	hadc->Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
	hadc->Init.DMAContinuousRequests = ENABLE;
	HAL_ADC_Init(hadc);

	//Defining ADC channel parameters
	adcChannel.Channel = ADC_CHANNEL_12;
	adcChannel.Rank = ADC_REGULAR_RANK_1;
	adcChannel.SamplingTime = ADC_SAMPLETIME_15CYCLES;
	adcChannel.Offset = 0;
	HAL_ADC_ConfigChannel(hadc, &adcChannel);
}

void configureTimer(TIM_HandleTypeDef* hTim) {
	HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);
	hTim->Instance = TIM6;
	hTim->Init.Prescaler = 539U;
	hTim->Init.AutoReloadPreload = 0U;
	hTim->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	hTim->Init.CounterMode = TIM_COUNTERMODE_UP;
	hTim->Init.Period = 1;

	sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;

	HAL_TIM_Base_Init(hTim);
	HAL_TIM_Base_Start_IT(hTim);
	HAL_TIMEx_MasterConfigSynchronization(hTim, &sMasterConfig);


}

//Configuring analog pin that will be used
void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc) {
	analogPin.Pin = GPIO_PIN_2;
	analogPin.Mode = GPIO_MODE_ANALOG;
	analogPin.Speed = GPIO_SPEED_FREQ_HIGH;
//	analogPin.Pull = GPIO_PULLDOWN;

	HAL_GPIO_Init(GPIOC, &analogPin);
}

void TIM6_DAC_IRQHandler() {
	HAL_TIM_IRQHandler(&tim6);
}

void ADC_IRQHandler(void) {
	HAL_ADC_IRQHandler(&adcHandler);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
	fullFlag = 1;
}

void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *hadc) {
	halfFlag = 1;
}

void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc) {
	printf("Error has occurred, figure it out.\r\n");
}

void DMA2_Stream0_IRQHandler(void) {
	HAL_DMA_IRQHandler(&dmaRx);
}

void DMA1_Stream5_IRQHandler(void) {
	HAL_DMA_IRQHandler(&dmaTx);
}
