//--------------------------------
// Lab 4 - Sample - Lab04_sample.c
// Hayden Fuller
//--------------------------------
//
//

#include "init.h"

void configureDAC();

unsigned int count = 0;
DAC_HandleTypeDef hdac;
DAC_ChannelConfTypeDef sConfig;
GPIO_InitTypeDef GPIO_InitStruct;

// Main Execution Loop
int main(void)
{
	//Initialize the system
	Sys_Init();
	configureDAC();

	// Code goes here
	while(1){
		count+=100;
		//count%=4000;
		count%=4096;
		HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, count);
		HAL_Delay(1);
		//200kHz with 100, 4000, and without the delay
		//12.5Hz (80ms) with delay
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
