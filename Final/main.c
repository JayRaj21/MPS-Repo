//--------------------------------------
// Microprocessor Systems Final Project
// Hayden Fuller
// Jayaram Rajgopal
//--------------------------------------

#include "init.h"

//peripheral handlers variables
GPIO_InitTypeDef servoIn;
GPIO_InitTypeDef servoOut;
GPIO_InitTypeDef potInput;
ADC_HandleTypeDef adcHandler;
ADC_ChannelConfTypeDef adcChannel;
TIM_HandleTypeDef htim2;
TIM_OC_InitTypeDef sConfigOC;

//variables for inputs and outputs
uint32_t input = 0; //From ADC
uint32_t output = 0; //to PWM (Timter CRR register)

//functions
void configureTimer();
void configureADC();
void configureGPIO();

int main(void) {
	//Initialization code
	printf("\033[c\033[40;37;0m\033[2J\033[;H\033[s");
	Sys_Init();
	configureADC();
	configureTimer();
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	printf("started");

	//Main loop code
	while (1) {
		HAL_ADC_Start_IT(&adcHandler); //always call for another ADC read to start
		output = input + 1067; //(input/2)+2091; for 1-2ms range
		__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, output); //set CCR register to change when the pulse ends
		printf("input: %d, output: %d\r\n", input, output); //print current values
	}
}

void configureTimer() {
	HAL_NVIC_EnableIRQ(TIM3_IRQn);	//enables NVIC interrupt for timer 3

	htim2.Instance = TIM3;
	htim2.Init.Prescaler = 51U; //108M/52=2,076,923Hz
	htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim2.Init.Period = 41537; //2,076,923Hz/41538=50Hz
	HAL_TIM_PWM_Init(&htim2);

	sConfigOC.OCMode = TIM_OCMODE_PWM1;
	sConfigOC.Pulse = 20769; //initial value - will be overwritten by __HAL_TIM_SET_COMPARE
	sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH; //Active high pulse
	sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
	HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3);

	//1-2 ms pulse every 20ms = 50Hz
	//108MHz 52 = 2,076,923 cycles per second
	//2,076,923 cycles per second / 50 pulses per second = 41538 cycles per pulse
	//41538 cycles per pulse / 2,076,923 cycles per second = 0.01999 seconds per pulse = 50.000555Hz
	//41538 cycles per pulse / 20 ms per pulse = 2,076.9 cycles per ms
	//ms	0.0		0.5		1.0		1.5		2.0		2.5
	//val	0000	1038	2077	3115	4154	5192
	// 0-4096 to 1038-5192
	//5192-1038=58, 58/2=29, 29+1038=1067
	//simplify to approx y=x+1067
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

void configureGPIO() {
	//Potentiometer input
	potInput.Pin = GPIO_PIN_2;
	potInput.Mode = GPIO_MODE_ANALOG;
	potInput.Speed = GPIO_SPEED_FREQ_LOW;
	potInput.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(GPIOC, &potInput);

	//Servo signal
	servoOut.Pin = GPIO_PIN_8;
	servoOut.Mode = GPIO_MODE_AF_PP;
	servoOut.Speed = GPIO_SPEED_FREQ_LOW;
	servoOut.Alternate = GPIO_AF2_TIM3;
	servoOut.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOC, &servoOut);

	//Servo Feedback
	servoIn.Pin = GPIO_PIN_3;
	servoIn.Mode = GPIO_MODE_ANALOG;
	servoIn.Speed = GPIO_SPEED_FREQ_LOW;
	servoIn.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(GPIOF, &servoIn);
}

void ADC_IRQHandler(void) {
	HAL_ADC_IRQHandler(&adcHandler);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
	input = HAL_ADC_GetValue(&adcHandler);
}

void TIM3_IRQHandler(void){
	HAL_TIM_IRQHandler(&htim2);
}

