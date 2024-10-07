//------------------------------------
// Lab 3 - Part 1: UART - Lab03_uart.c
// Hayden Fuller
//------------------------------------
//

#include "init.h"

char input[1];
UART_HandleTypeDef usart6;
int flag=0;

int main(void) {
	Sys_Init();
	//init interrupts
	HAL_NVIC_SetPriority(USART6_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(USART6_IRQn);
	HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(USART1_IRQn);
	//init uart6
	initUart(&usart6, 38400, USART6);
	printf("\033c\033[40;37;0m\033[2J\033[;H\033[s");

	HAL_UART_Receive_IT(&usart6, (uint8_t*)input, 1);
	HAL_UART_Receive_IT(&USB_UART, (uint8_t*)input, 1);

	while(1){if(flag){break;}}
}

//call IRQ handlers
void USART1_IRQHandler(void) {
	HAL_UART_IRQHandler(&USB_UART);
}

void USART6_IRQHandler(void) {
	HAL_UART_IRQHandler(&usart6);
}

//callback that checks source and transmits
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *UartHandle) {
	if(UartHandle==&USB_UART){
		HAL_UART_Transmit(&USB_UART, (uint8_t*) input, 1, 10);
		HAL_UART_Transmit(&usart6, (uint8_t*) input, 1, 10);
	} else /*if(*UartHandle==&usart6)*/{ //could check that it's uart6, but it's the only other option
		HAL_UART_Transmit(&USB_UART, (uint8_t*) input, 1, 10);
	}
	HAL_UART_Receive_IT(&usart6, (uint8_t*)input, 1);
	HAL_UART_Receive_IT(&USB_UART, (uint8_t*)input, 1);
	//break on esc
	if(input[0]=='\x1b'){
		printf("EEXITING");
		flag=1;
	}
}
