//----------------------------------
// Lab 2 - Template file
// Hayden Fuller
//----------------------------------

// -- Imports ---------------
//
#include "init.h"

//
//
// -- Prototypes ------------
//
void Init_GPIO();
void Init_Timer();

TIM_HandleTypeDef htim7;
//
//
// -- Code Body -------------
//

int flag=0;
int flagTimHAL=0;
int hms=1; //half ms

int main() {
	Sys_Init();
	Init_Timer();
	Init_GPIO();
	HAL_Init();
	printf("\033[c\033[2J\033[H\033[s");

	while (1){
		if(flagTimHAL){
			flagTimHAL=0;
			HAL_GPIO_TogglePin(GPIOJ, GPIO_PIN_13);
			hms+=2;
			printf("%d\r\n",hms/2);
			if(hms>199){
				hms=1;
			}
			//htim7.Init.Period = hms;
			//HAL_TIM_Base_Stop_IT(&htim7);
			//HAL_TIM_Base_Init(&htim7);
			//HAL_TIM_Base_Start_IT(&htim7);
			TIM7->ARR = hms;
		}
	}
}

//
//
// -- Init Functions ----------
//
void Init_Timer() {

	htim7.Instance = TIM7;
	htim7.Init.Prescaler = 53999U; //108M/54000=2kHz
	htim7.Init.Period = 1; //2kHz/2=1kHz=1ms //2kHz/200=10Hz=100ms
	htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim7.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	//htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

	HAL_NVIC_SetPriority(TIM7_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(TIM7_IRQn);

	HAL_TIM_Base_Init(&htim7);
	HAL_TIM_Base_Start_IT(&htim7);
	TIM7->ARR = hms;
}

void Init_GPIO() {

	GPIO_InitTypeDef LD1; //LD1 definition
	LD1.Pin = GPIO_PIN_13;
	LD1.Mode = GPIO_MODE_OUTPUT_PP;
	LD1.Pull = GPIO_PULLDOWN;
	LD1.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOJ, &LD1);

}

void TIM7_IRQHandler() {
	HAL_TIM_IRQHandler(&htim7);
	for(int i=0;i<20;i++){
		asm("nop");
	}
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim){
	flagTimHAL=1;
}

//HAL - GPIO/EXTI Handler
void EXTI9_5_IRQHandler() {
	//HAL_GPIO_EXTI_IRQHandler(???);
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_7);
}


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	// ISR code here.
	if(GPIO_Pin == GPIO_PIN_7) {
		flag=1;
	}
}
