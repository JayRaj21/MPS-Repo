//--------------------------------
// Lab 4 - Sample - Lab04_sample.c
// Hayden Fuller
//--------------------------------
//
//

#include "init.h"

void configureDAC();

DAC_HandleTypeDef hdac;
DAC_ChannelConfTypeDef sConfig;
GPIO_InitTypeDef GPIO_InitStruct;

GPIO_InitTypeDef analogPin;
ADC_HandleTypeDef adcHandler;
ADC_ChannelConfTypeDef adcChannel;

uint32_t read = 0;
float readx0; //x(k)
float readx1 = 0; //x(k-1)
float readx2 = 0; //x(k-2)
float writey = 0; //y(k) and acts as y(k-1)
uint32_t write = 0;
uint32_t debugStatus = 0;
int flag = 0;

void configureADC(ADC_HandleTypeDef *hadc);

// Main Execution Loop
int main(void)
{
	//Initialize the system
	Sys_Init();
	configureDAC();
	configureADC(&adcHandler);
	HAL_NVIC_EnableIRQ(ADC_IRQn);

	// Code goes here
	HAL_ADC_Start_IT(&adcHandler);
	while(1){
		debugStatus = HAL_ADC_Start_IT(&adcHandler);
		if(flag){
			readx2=readx1;
			readx1=readx0;
			readx0 = (float)read;
			writey=(uint32_t)(0.3125*readx0+0.240385*readx1+0.3125*readx2+0.296875*writey);
			write=(uint32_t)writey;
			flag=0;
		}
		HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, write);
	}
}

void configureDAC()
{
	// Enable the DAC Clock.
	//
	__HAL_RCC_DAC_CLK_ENABLE();
	hdac.Instance = DAC; //*?
	HAL_DAC_Init(&hdac); // Initialize the DAC

	sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
	sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
	HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_1);//channel variable doesn't exist

	HAL_DAC_Init(&hdac);
	HAL_DAC_Start(&hdac, DAC_CHANNEL_1);

}


void HAL_DAC_MspInit(DAC_HandleTypeDef *hdac)
{
// GPIO init
	GPIO_InitStruct.Pin = GPIO_PIN_4;
	GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);


}
void configureADC(ADC_HandleTypeDef *hadc) {
	//Defining ADC1 parameters
	hadc->Instance = ADC1;
	hadc->Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
	hadc->Init.Resolution = ADC_RESOLUTION_12B;
	hadc->Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	hadc->Init.ExternalTrigConv = ADC_SOFTWARE_START;
	HAL_ADC_Init(hadc);

	//Defining ADC channel parameters
	adcChannel.Channel = ADC_CHANNEL_12;
	adcChannel.Rank = ADC_REGULAR_RANK_1;
	adcChannel.SamplingTime = ADC_SAMPLETIME_15CYCLES;
	adcChannel.Offset = 0;
	HAL_ADC_ConfigChannel(hadc, &adcChannel);
}

//Configuring analog pin that will be used
void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc) {
	analogPin.Pin = GPIO_PIN_2;
	analogPin.Mode = GPIO_MODE_ANALOG;
	analogPin.Speed = GPIO_SPEED_FREQ_HIGH;
	analogPin.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(GPIOC, &analogPin);
}

void ADC_IRQHandler(void) {
	HAL_ADC_IRQHandler(&adcHandler);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
	read = HAL_ADC_GetValue(hadc);
	flag = 1;
}

void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc) {
	printf("Error has occurred, figure it out.");
	write = -1;
}
