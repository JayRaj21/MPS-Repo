//----------------------------------
// Lab 2 - Task 1
//----------------------------------

/*
 * DESCRIPTION:
 * Write a simple C program that responds to two External Interrupts via the two signal: one between EXTI1 and EXTI4 and another between EXTI7 and EXTI12.
 * The external sources for these signals can be either ADALMx1000/Analog Discovery digital lines or physically wired pushbuttons using a protoboard,
 * with appropriate pull-up/down resistors. The ISR code should set a global variable that can be seen by the main routine.
 * Within the main routine, indication of when the pushbutton was pressed should be output to the terminal.
 * One of the external interrupts should be entirely implemented using register configuration by one partner and the other using HAL by the other partner.
 * The partner who completed Task 3 of Lab 1 using HAL must do the registers portion of this task and vice versa.
 * This task should result in only one program.
 *
 * NOTES:
 * 1. Only certain pins are capable of being routed to each EXTIx signal. Make sure the correct pins are selected.
 * 2. It may be easier to develop the two portions of this task in separate files then merge after completion.
 * 3. The register implementation may suffer from being too efficient: clearing the interrupt bitFlag that triggered the interrupt handler is not immediate.
 * 	  Therefore, if the bitFlag is cleared and the interrupt ends within a few cycles, it is possible that the interrupt will be re-triggered prior the bitFlag being fully
 * 	  clear; running a second time incorrectly. This may be corrected by adding small wait at the end of the interrupt (e.g., an empty for loop that
 * 	  counts to 10 or issuing several “no operation” commands asm("nop");).
 * 4. There is no need to enable the RCC clocks for this or any future tasks. The necessary commands will (hopefully) be added to the Sys_Init() function.
 *    Similarly, printf() functionality has been modified to not require fflush(stdout); for prints not ending in \n
 *
 * Resources:
 * 	Reference Manual: pgs 1081-1092
 *	Programming Manual:
 *
 * Important Components of Timers:
 * 1. Pre-scaler (TIMx_PSC): Divides the counter frequency by any value between 1 and 2^16
 * 2. Counter  (TIMx_CNT): The counter counts from 0 to the auto-reload value, then restarts from 0 and generates a counter overflow event
 * 3. Auto-Reload Register (TIMx_ARR):
 *
 * Necessary Info:
 * TIM6_DAC -> IRQ54
 * EXTI0 -> IRQ6;
 * Timer 6 ARR = 53999
 * Timer 6 PSC = 199
 *
 * Timer Math:
 * overflow_time is 0.1 seconds and clock frequency is 108 Mhz
 * overflow_time = (ARR+1)*((PSC+1)/CLK) -> 0.1 = (99999+1)*((107+1)/108000000)
 * overflow ARR = 99999 -> 0x1869FU
 * overflow PSC = 107 -> 0x006BU
 *
 * To Run Terminal Output: picocom -b 115200 /dev/ttyACM0
 */

// -- Imports ---------------
#include "init.h"

// -- Prototypes ------------
void Init_GPIO();
void Init_Timer();

//-- Global Variables -------
int bitFlag = 0U;
int timerFlag = 0U;
int counter = 0;


// -- Code Body -------------
int main() {
	Sys_Init();
	Init_Timer();
	Init_GPIO();
	while (1) {
		if (timerFlag == 1) {
			timerFlag = 0;
			printf("%d\r\n", counter);
		}
	}
}

// -- Initialization Functions ----------
void Init_Timer() {
	NVIC->ISER[54/32] = (uint32_t) 1 << (54 % 32); 	// Enables the TIM6 interrupt (through NVIC).
	TIM6->PSC |= 199U;								// sets pre-scaler
	TIM6->ARR |= 53999U;							// sets auto reload register
	TIM6->DIER |= 257U;								// enables update events
	TIM6->EGR |= 1U;								// enable generation of interrupts
	TIM6->CR1 |= 1U;								// starts timer
}

void Init_GPIO() {
	SYSCFG->EXTICR[0] &= 0x0000U;					// enables EXTI0 register 0
	NVIC->ISER[6 / 32] = (uint32_t) 1 << (6 % 32);	// set interrupt for EXTI0
	EXTI->IMR &= 0x0000U;							// Things with IMR
	EXTI->IMR |= 0x0001U;							// Un-mask interrupt.
	EXTI->RTSR |= 0x0001U;							// sets rising edge
	EXTI->FTSR |= 0x0001U;							// sets falling edge
}

// -- ISRs (IRQs) -------------
void TIM6_DAC_IRQHandler() {
	TIM6->SR &= 0x0000U;
	timerFlag = 1;
	counter += 1;
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
	asm("nop");
}

// Non-HAL GPIO/EXTI Handler
void EXTI0_IRQHandler() {
	EXTI->PR |= 0x0001U;	// clears interrupt bit by setting it to 1.
	bitFlag = 1;			//sets flag to 1 to be checked in main()
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	// ISR code here.
}

