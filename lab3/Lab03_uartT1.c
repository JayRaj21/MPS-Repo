//------------------------------------
// Lab 3 - Part 1: UART - Lab03_uart.c
// Hayden Fuller
//------------------------------------
//

#include "init.h"

char input[1];
UART_HandleTypeDef usart6;
int flag=HAL_TIMEOUT;
int main(void) {
	Sys_Init();

	//init uart6
	initUart(&usart6, 38400, USART6);
	printf("\033c\033[40;37;0m\033[2J\033[;H\033[s");
	while(1){
		//check uart1 and transmit
		flag=HAL_UART_Receive (&USB_UART, (uint8_t*) input, 1, 10);
		if(flag==HAL_OK){
			HAL_UART_Transmit(&USB_UART, (uint8_t*) input, 1, 10);
			HAL_UART_Transmit(&usart6, (uint8_t*) input, 1, 10);
		}
		//check uart6 and transmit
		flag = HAL_UART_Receive (&usart6, (uint8_t*) input, 1, 10);
		if(flag==HAL_OK){
			HAL_UART_Transmit(&USB_UART, (uint8_t*) input, 1, 10);
		}
		//break on esc
		if(input[0]=='\x1b'){
			printf("EEXITING");
			break;
		}
	}
}
