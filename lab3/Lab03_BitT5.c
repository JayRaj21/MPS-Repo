//----------------------------------
// Lab 3 - Part 3: SPI - Lab03_spi.c
// Hayden Fuller
//----------------------------------
//

/*
GPIO:
Inputs:
clockIn
dataIn
Outputs:
clockOut
dataOut

interrupts:
clockIn
clockOut
UART
*/

#include "init.h"
#include <stdio.h>
#include <stdlib.h>

//Timer
TIM_HandleTypeDef htim7;

//UART
char input[1];
char output[1];

//Flags and trackers
//write on falling, read on rising. LSB first, word length 8.
int flagUart = 0;
int flagOutCLK = 0; //0 is high, 1 is falling edge(write), 2 is low, 3 is rising edge(just clock up)
int flagInCLK = 0; //rising edge(read)

char transmit;
char receive;
int bitOut = 0; //tracks what bit of the current byte is being sent/received
int bitIn = 0;
int read = 0;
int isTransmit = 0;

int main(void)
{
	Sys_Init();
	//Timer Init
	htim7.Instance = TIM7;
	htim7.Init.Prescaler = 539U; //108M/540=200kHz
	htim7.Init.Period = 99; //200kHz/100=2kHz (actual clock rate is half of this) 1kHz
	htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim7.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;

	HAL_NVIC_SetPriority(TIM7_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(TIM7_IRQn);
	HAL_TIM_Base_Init(&htim7);
	HAL_TIM_Base_Start_IT(&htim7);


	//UART Init
	HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(USART1_IRQn);
	HAL_UART_Receive_IT(&USB_UART, (uint8_t*)input, 1);


	//GPIO Init
	GPIO_InitTypeDef D0; //D0 definition C7 clock out
	D0.Pin = GPIO_PIN_7;
	D0.Mode = GPIO_MODE_OUTPUT_PP;
	D0.Pull = GPIO_NOPULL;
	D0.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &D0);

	GPIO_InitTypeDef D1; //D1 definition C6 data out
	D1.Pin = GPIO_PIN_6;
	D1.Mode = GPIO_MODE_OUTPUT_PP;
	D1.Pull = GPIO_NOPULL;
	D1.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &D1);

	GPIO_InitTypeDef D2; //D2 definition J1 clock in
	D2.Pin = GPIO_PIN_1;
	D2.Mode = GPIO_MODE_IT_RISING;
	D2.Pull = GPIO_PULLDOWN;
	D2.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOJ, &D2);

	GPIO_InitTypeDef D3; //D3 definition F6 data in
	D3.Pin = GPIO_PIN_6;
	D3.Mode = GPIO_MODE_INPUT;
	D3.Pull = GPIO_PULLDOWN;
	D3.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOF, &D3);

    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);

    HAL_Delay(1000); // Pause for a second. This function blocks the program and uses the SysTick and
	printf("\033c\033[40;37;0m\033[2J\033[;H\033[s");


	//Flag Handlers
	while(1){
		//OUTPUT
		//push the input buffer to the transmit buffer at the start of the next byte
		if(flagUART){
			if(bitOut==0){
				flagUART=0;
				transmit = input[0];
				input[0]=0x00;
			}
		}
		//on output clock falling(write), write the next bit of the byte. Start bytes with two bytes for a falling edge.
		if(clockOut==1){
			clockkOut=2;
			//set data as needed
			if(bitOut==0){
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET);
			}else if(bitOut==1){
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_RESET);
			}else{
				if(transmit & 0b00000001){
					HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET);
				}else{
					HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_RESET);
				}
				transmit = transmit >> 1;
			}
			bitOut = (bitOut+1)%10;
			//falling edge
			if(isTransmit){
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);
			}
			if(!bitOut){
				isTransmit = 0;
			}
		}else if(clockOut==3){
			clockOut=0;
			//rising edge
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);
		}
		//INPUT
		if(flagInCLK){
			flagInCLK=0;
			read = HAL_GPIO_ReadPin(GPIOJ, GPIO_PIN_1);
			//bit order: 10XXXXXXXX 10XXXXXXXX 10XXXXXXXX
			if(bitIn==0){
				if(!read){//if first is zero
					printf("e9");
					bitIn=-1; //wait to continue until receiving a 1
				}
			}else if(bitIn==1){
				if(read){
					prinft("e8");
					bitIn=0; //wait to continue until receiving a 0 (and bit 0 will wait to continue until receiving a 1)
				}
			}else{
				receive = (receive>>1)+read*0b10000000;
			}
			bitIn++;
			if(bitIn==10){
				bitIn=0;
				output[1]=receive;
				printf("%c",output[1]);
			}
		}

	}
}



//Timer Handlers
void TIM7_IRQHandler() {
	HAL_TIM_IRQHandler(&htim7);
	for(int i=0;i<20;i++){
		asm("nop");
	}
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim){
	if(clockOut==0){
		clockOut=1;
	}else if(clockOut==2){
		clockOut==3;
	}
}


//UART Handlers
void USART1_IRQHandler(void) {
	HAL_UART_IRQHandler(&USB_UART);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *UartHandle) {
	flagUart = 1;
	isTransmit = 1;
	HAL_UART_Transmit(&USB_UART, (uint8_t*) input, 1, 10);
}

//GPIO IT Handlers (J1)
void EXTI9_5_IRQHandler() {
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_1);
	for(int i=0;i<20;i++){
		asm("nop");
	}
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	// ISR code here.
	if(GPIO_Pin == GPIO_PIN_1) {
		flagInCLK=1;
	}
}


