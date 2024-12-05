//--------------------------------------
// Microprocessor Systems Final Project
//--------------------------------------

#include "init.h"

//constant values
const float voltRef  = 3.3;
const uint32_t conversionFactor = 4096U;

//peripheral handlers variables
GPIO_InitTypeDef servoIn;
GPIO_InitTypeDef servoOut;
GPIO_InitTypeDef potInput;
ADC_HandleTypeDef adcHandler;
ADC_ChannelConfTypeDef adcChannel;
TIM_HandleTypeDef tim6;

//variables for adc answers and outputs
uint32_t output = 0;
float volt[100];
float result = 0;
float minVolt = 99999;
float maxVolt = -1;
float avgVolt = -1;
uint16_t counter = 0;
uint32_t debugStatus = 0;

void configureADC(ADC_HandleTypeDef *hadc);
void configureTimer(TIM_HandleTypeDef *htim);

int main(void) {
	//Initialization code
	Sys_Init();
	configureADC(&adcHandler);
	configureTimer(&tim6);

	//Main loop code
	while (1) {
		printf("\033[c\033[40;37;0m\033[2J\033[;H\033[s");
		debugStatus = HAL_ADC_Start_IT(&adcHandler);
		/*
		//piecewise math logic
		if (output < 0) { result = 0; }
		else if (output >= 0 && output <= conversionFactor) { result = voltRef * ((float) output / (float) conversionFactor); }
		else if (output > conversionFactor) { result = voltRef; }
		else { result = -1; }
		volt[counter] = result;
		counter++;
		counter %= 100;
		//calculates minimum volt
		minVolt = 99999;
		maxVolt = -1;
		avgVolt = 0;
		for (int i = 0; i < 100; i++) {

			if (minVolt > volt[i]) {
				minVolt = volt[i];
			}
			if (maxVolt < volt[i]) {
				maxVolt = volt[i];
			}
			avgVolt += volt[i];
		}
		avgVolt /= 100;
		*/
		printf("Output Hexadecimal Voltage: %xV\r\n", output);
		printf("Converted Voltage: %fV\r\n", result);
//		printf("Minimum voltage: %fV\r\n", minVolt);
//		printf("Max voltage: %fV\r\n", maxVolt);
//		printf("Average Voltage: %fV\r\n", avgVolt);

		HAL_Delay(100);
	}
}

void configureTimer(TIM_HandleTypeDef *htim) {
	HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);	//enables NVIC interrupt for timer 6
	htim->Instance = TIM6;
	htim->Init.Prescaler = 539U;
	htim->Init.AutoReloadPreload = 0U;
	htim->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim->Init.CounterMode = TIM_COUNTERMODE_UP;
	htim->Init.Period = 1;

	HAL_TIM_Base_Init(htim);
	HAL_TIM_Base_Start_IT(htim);
}

void configureADC(ADC_HandleTypeDef *hadc) {
	HAL_NVIC_EnableIRQ(ADC_IRQn);	//enables NVIC interrupt for ADC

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
	servoIn.Pin = GPIO_PIN_2;
	servoIn.Mode = GPIO_MODE_ANALOG;
	servoIn.Speed = GPIO_SPEED_FREQ_LOW;
	servoIn.Pull = GPIO_PULLDOWN;

	servoOut.Pin = GPIO_PIN_7;
	servoOut.Mode = GPIO_MODE_OUTPUT_PP;
	servoOut.Speed = GPIO_SPEED_FREQ_LOW;
	servoOut.Pull = GPIO_NOPULL;

	potInput.Pin = GPIO_PIN_2;
	potInput.Mode = GPIO_MODE_ANALOG;
	potInput.Speed = GPIO_SPEED_FREQ_LOW;
	potInput.Pull = GPIO_PULLDOWN;

	HAL_GPIO_Init(GPIOC, &servoIn);
	HAL_GPIO_Init(GPIOC, &servoOut);
	HAL_GPIO_Init(GPIOC, &potInput);

}

void ADC_IRQHandler(void) {
	HAL_ADC_IRQHandler(&adcHandler);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
	output = HAL_ADC_GetValue(hadc);
}
