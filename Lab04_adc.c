//--------------------------------
// Lab 4 - Task 1
//--------------------------------
/*
 * Analog Pin Used:
 * A2 -> PC2
 *
 * ADC1 Frequency: ~30 MHz
 *
 * ADC_HandleTypeDef Parameters:
 * adcHandler.Instance = ADC1;
 * adcHandler.Init.ClockPrescaler;
 * adcHandler.Init.Resolution;
 * adcHandler.Init.EOCSelection;
 * adcHandler.Init.ContinuousConvMode;
 * adcHandler.Init.DMAContinuousRequests;
 * adcHandler.Init.DataAlign;
 * adcHandler.Init.DiscontinuousConvMode
 * adcHandler.Init.ExternalTrigConv;
 * adcHandler.Init.ExternalTrigConvEdge;
 * adcHandler.Init.NbrOfConversion;
 * adcHandler.Init.NbrOfDiscConversion;
 * adcHandler.Init.ScanConvMode;
 *
 * ADC Channels:
 * ADC Channels -> ADC_CHANNEL_(0, 18)
 * ADC_CHANNEL_TEMPSENSOR
 * ADC_CHANNEL_VBAT
 * ADC_CHANNEL_VREFINT
 * ADC_INTERNAL_NONE
 *
 * ADC Ranks:
 * ADC Ranks -> ADC_REGULAR_RANK_(1, 16)
 *
 * ADC Sampling:
 * ADC_SAMPLETIME_3CYCLES
 * ADC_SAMPLETIME_15CYCLES
 * ADC_SAMPLETIME_28CYCLES
 * ADC_SAMPLETIME_56CYCLES
 * ADC_SAMPLETIME_84CYCLES
 * ADC_SAMPLETIME_112CYCLES
 * ADC_SAMPLETIME_144CYCLES
 * ADC_SAMPLETIME_480CYCLES
 *
 * ADC NVIC Table Values:
 * Position -> 18
 * Priority -> 25
 *
 * References:
 * Discovery Manual: page 26
 * HAL Guide: pages 19, 56, 57, 60
 * Reference Manual: pages 315, 441
 * STM32 Textbook: pages 383, 384, 385
 */

#include "init.h"

//constant values
const float voltRef  = 3.3;
const uint32_t conversionFactor = 4096U;

//peripheral handlers variables
GPIO_InitTypeDef analogPin;
ADC_HandleTypeDef adcHandler;
ADC_ChannelConfTypeDef adcChannel;

//variables for adc answers and outputs
uint32_t output = 0;
float result = 0;
float minVolt = 99999;
float maxVolt = -1;
float avgVolt = -1;
float sum = 0;
uint16_t counter = 0;
uint32_t debugStatus = 0;

void configureADC(ADC_HandleTypeDef *hadc);

int main(void) {
	//Initialization code
	Sys_Init();
	configureADC(&adcHandler);
	HAL_NVIC_EnableIRQ(ADC_IRQn);

	//Main loop code
	while (1) {
		printf("\033[c\033[40;37;0m\033[2J\033[;H\033[s");
		debugStatus = HAL_ADC_Start_IT(&adcHandler);
		//piecewise math logic
		if (output < 0) { result = 0; }
		else if (output >= 0 && output <= conversionFactor) { result = voltRef * ((float) output / (float) conversionFactor); }
		else if (output > conversionFactor) { result = voltRef; }
		else { result = -1; }
		counter++;
		sum+=result;
		//calculates minimum volt
		if (minVolt > result && counter == 100) { minVolt = result; }
		//calculates maximum volt
		if (maxVolt < result && counter == 100) { maxVolt = result; }
		//waits for counter to reach 10 seconds to calculate average
		if (counter == 100) { avgVolt = sum/counter; }
		//printf("Output Voltage: %dV\r\n", output);
		printf("Output Hexadecimal Voltage: %xV\r\n", output);
		printf("Converted Voltage: %fV\r\n", result);
		printf("Minimum voltage: %fV\r\n", minVolt);
		printf("Max voltage: %fV\r\n", maxVolt);
		printf("Average Voltage: %fV\r\n", avgVolt);

		HAL_Delay(100);
	}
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
	analogPin.Speed = GPIO_SPEED_FREQ_LOW;
	analogPin.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(GPIOC, &analogPin);
}

void ADC_IRQHandler(void) {
	HAL_ADC_IRQHandler(&adcHandler);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
	output = HAL_ADC_GetValue(hadc);
}

void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc) {
	printf("Error has occurred, figure it out.");
	output = -1;
}
