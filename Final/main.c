//--------------------------------------
// Microprocessor Systems Final Project
//--------------------------------------

#include "init.h"

//constant values
const uint32_t conversionFactor = 4096U;

//peripheral handlers variables
GPIO_InitTypeDef servoIn;
GPIO_InitTypeDef servoOut;
GPIO_InitTypeDef potInput;
ADC_HandleTypeDef adcHandler;
ADC_ChannelConfTypeDef adcChannel;
TIM_HandleTypeDef htim2;
TIM_OC_InitTypeDef sConfigOC;

//variables for adc answers and outputs
uint32_t output = 0;
uint32_t input = 0;

void configureADC();
void configureTimer();

int dutyCycle = 1;
int flag = 0;

int main(void) {
	//Initialization code
	printf("\033[c\033[40;37;0m\033[2J\033[;H\033[s");
	Sys_Init();
	configureADC();
	configureTimer();
	HAL_TIM_PWM_Start_DMA(&htim2, TIM_CHANNEL_1, (uint32_t *)IV, 200);
	printf("started");
    fflush(stdout);
	//Main loop code

	while (1) {

		HAL_ADC_Start_IT(&adcHandler);
		//__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, ++dutyCycle);
		//output = (input/2)+2091;
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, TIM2->OC1);
		while(dutyCycle < __HAL_TIM_GET_AUTORELOAD(&htim2)) {
			//__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, ++dutyCycle);
			TIM2->CCR1 = ++dutyCycle;
			HAL_Delay(1);
		}
		while(dutyCycle > 0) {
			//__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, --dutyCycle);
			TIM2->CCR1 = --dutyCycle;
			HAL_Delay(1);
		}


	}
}

void configureTimer() {
	HAL_NVIC_EnableIRQ(TIM2_IRQn);	//enables NVIC interrupt for timer 6
	htim2.Instance = TIM2;
	htim2.Init.Prescaler = 51U;//108M/52=2,076,923.076923077Hz
	htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim2.Init.Period = 41537;//2,076,923.076923077Hz/
	HAL_TIM_PWM_Init(&htim2);

	sConfigOC.OCMode = TIM_OCMODE_PWM1;
	sConfigOC.Pulse = 0;
	sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
	sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
	HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1);
	//1-2 ms pulse every 20ms = 50Hz
	//108MHz 52 = 2,076,923.076923077 cycles per second
	//2,076,923.076923077 cycles per second / 50 pulses per second = 41538.46153846154 cycles per pulse (41538)
	//41538 cycles per pulse / 2,076,923.076923077 cycles per second = 0.0199997777777778 seconds per pulse = 50.00055556172847 Hz
	//41538 cycles per pulse / 20 ms per pulse = 2,076.9 cycles per ms
	//1ms happens at 2077
	//2ms happens at 4154
	// 0-4096 to 2077-4154  round the factor to .5 and make it centered y=(x/2)+2091

}

void configureADC() {
	HAL_NVIC_EnableIRQ(ADC_IRQn);	//enables NVIC interrupt for ADC

	//Defining ADC1 parameters
	adcHandler.Instance = ADC1;
	adcHandler.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
	adcHandler.Init.Resolution = ADC_RESOLUTION_12B;
	adcHandler.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	adcHandler.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	HAL_ADC_Init(&adcHandler);

	//Defining ADC channel parameters
	adcChannel.Channel = ADC_CHANNEL_12;
	adcChannel.Rank = ADC_REGULAR_RANK_1;
	adcChannel.SamplingTime = ADC_SAMPLETIME_15CYCLES;
	adcChannel.Offset = 0;
	HAL_ADC_ConfigChannel(&adcHandler, &adcChannel);
}

//Configuring analog pin that will be used
void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc) {
	servoIn.Pin = GPIO_PIN_3;
	servoIn.Mode = GPIO_MODE_ANALOG;
	servoIn.Speed = GPIO_SPEED_FREQ_LOW;
	servoIn.Pull = GPIO_PULLDOWN;

	servoOut.Pin = GPIO_PIN_7;//PWM
	servoOut.Mode = GPIO_MODE_OUTPUT_PP;
	servoOut.Speed = GPIO_SPEED_FREQ_LOW;
	servoOut.Pull = GPIO_NOPULL;

	potInput.Pin = GPIO_PIN_2;
	potInput.Mode = GPIO_MODE_ANALOG;
	potInput.Speed = GPIO_SPEED_FREQ_LOW;
	potInput.Pull = GPIO_PULLDOWN;

	HAL_GPIO_Init(GPIOF, &servoIn);
	HAL_GPIO_Init(GPIOC, &servoOut);//PWM
	HAL_GPIO_Init(GPIOC, &potInput);

	hdma_tim3_ch1_trig.Instance = DMA1_Channel4;
	hdma_tim3_ch1_trig.Init.Direction = DMA_MEMORY_TO_PERIPH;
	hdma_tim3_ch1_trig.Init.PeriphInc = DMA_PINC_DISABLE;
	hdma_tim3_ch1_trig.Init.MemInc = DMA_MINC_ENABLE;
	hdma_tim3_ch1_trig.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
	hdma_tim3_ch1_trig.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
	hdma_tim3_ch1_trig.Init.Mode = DMA_CIRCULAR;
	hdma_tim3_ch1_trig.Init.Priority = DMA_PRIORITY_LOW;
	HAL_DMA_Init(&hdma_tim3_ch1_trig);
	__HAL_LINKDMA(&htim3, hdma[TIM_DMA_ID_CC1], hdma_tim3_ch1_trig);
	__HAL_LINKDMA(&htim3, hdma[TIM_DMA_ID_TRIGGER], hdma_tim3_ch1_trig);
	//Tim2 Ch1 = DMA1 Ch3 St5
}

void ADC_IRQHandler(void) {
	HAL_ADC_IRQHandler(&adcHandler);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
	input = HAL_ADC_GetValue(&adcHandler);
}


void PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim){
	flag=1;
	printf("PF");
}
