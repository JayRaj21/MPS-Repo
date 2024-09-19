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

//
//
// -- Code Body -------------
//

int flagHal=0;
int flagBit=0;

int main() {
	Sys_Init();
	//Init_Timer();
	Init_GPIO();
	printf("\033[c\033[2J\033[H\033[s");

	while (1){
		if(flagHal){
			for(int i=0;i<2500;i++){
				asm("nop");
			}
			flagHal=0;
			for(int i=0;i<2500;i++){
				asm("nop");
			}
			printf("HAL\r\n");
			HAL_GPIO_TogglePin(GPIOJ, GPIO_PIN_13);
		}
		if(flagBit){
			for(int i=0;i<2500;i++){
				asm("nop");
			}
			flagBit=0;
			for(int i=0;i<2500;i++){
				asm("nop");
			}
			printf("BIT\r\n");
			HAL_GPIO_TogglePin(GPIOJ, GPIO_PIN_13);
		}
	}
}

//
//
// -- Init Functions ----------
//
void Init_Timer() {
	NVIC->ISER[54/32] = (uint32_t) 1 << (54 % 32); // Enables the TIM6 interrupt (through NVIC).
	// Sets the timer clock rate and period
	TIM6->CR1 |= 1U;
	TIM6->PSC |= 0U; //sets prescaler
	TIM6->CNT &= 0U; //sets counter
	TIM6->ARR |= 0U; //sets auto reload register

	// Enables update events and generation of interrupt from update
	TIM6->DIER |= 257U; //enables update events
	TIM6->EGR |= 1U; //enable generation of interrupts
	//start timer
}

void Init_GPIO() {
	SYSCFG->EXTICR[0] &= 0U;// EXTICR1-4 are confusingly an array [0-3].

	// Set interrupt enable for EXTI0.
	NVIC->ISER[6 / 32] = (uint32_t) 1 << (6 % 32);

	// Unmask interrupt.
	EXTI->IMR &= 0U;
	EXTI->IMR |= 0x0001U;

	// Register for rising edge.
	EXTI->RTSR |= 1U;

	// And register for the falling edge.
	EXTI->FTSR |= 1U;
	// To do:
    //
	// Configure pins as
	// Set Pin 13/5 to output. (LED1 and LED2)
	//GPIOJ->MODER
	GPIO_InitTypeDef LD1; //LD1 definition
	LD1.Pin = GPIO_PIN_13;
	LD1.Mode = GPIO_MODE_OUTPUT_PP;
	LD1.Pull = GPIO_PULLDOWN;
	LD1.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOJ, &LD1);

	GPIO_InitTypeDef LD2; //LD2 definition
	LD2.Pin = GPIO_PIN_5;
	LD2.Mode = GPIO_MODE_OUTPUT_PP;
	LD2.Pull = GPIO_PULLDOWN;
	LD2.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOJ, &LD2);


	// GPIO Interrupt
	// By default pin PA0 will trigger the interrupt, change EXTICR1 to route proper pin
	//SYSCFG->EXTICR[0] // EXTICR1-4 are confusingly an array [0-3].


	// Set Pin 0 as input (button) with pull-down.
	//GPIOA->PUPDR
	GPIO_InitTypeDef D0; //D0 definition
	D0.Pin = GPIO_PIN_7;
	D0.Mode = GPIO_MODE_IT_RISING;
	D0.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(GPIOC, &D0);


	// Set interrupt enable for EXTI0.
	// NVIC->ISER

	//void HAL_NVIC_EnableIRQ(IRQn_Type IRQn);
	HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);


	// Unmask interrupt.
	// EXTI->IMR

	// Register for rising edge.
	// EXTI->RTSR

	// And register for the falling edge.
	// EXTI->FTSR

	// By default pin PA0 will trigger the interrupt, change EXTICR1 to route proper pin

}

//
//
// -- ISRs (IRQs) -------------
//
// Change as needed if not using TIM6
void TIM6_DAC_IRQHandler() {
	// Clear Interrupt Bit
	//TIM6->SR &= ;

	// Other code here:

}
/*
// Non-HAL GPIO/EXTI Handler
void XXX_IRQHandler() {
	// Clear Interrupt Bit by setting it to 1.
	//EXTI->PR |= ;

	// Other code here:

}*/

//HAL - GPIO/EXTI Handler
void EXTI9_5_IRQHandler() {
	//HAL_GPIO_EXTI_IRQHandler(???);
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_7);
}

void EXTI0_IRQHandler() {
	// Clear Interrupt Bit by setting it to 1.
	EXTI->PR |= 1U;

	flagBit = 1;
}


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	// ISR code here.
	if(GPIO_Pin == GPIO_PIN_7) {
		flagHal=1;
	}
}
