//----------------------------------
// Lab 3 - Part 3: SPI - Lab03_spi.c
// Hayden Fuller
//----------------------------------

/*
 * Ports that we will use:
 * D10 -> 		A2	(CS)
 * D11 -> PB15 	A5	(MOSI)
 * D12 -> PB14 	A4	(MISO)
 * D13 -> PA12 	A3	(SCK)
 */

#include "init.h"
#include <stdio.h>
#include <stdlib.h>

//UART for computer stuff
char uartbuf[1];
uint16_t input[1];
uint16_t output[1];
int flag=HAL_TIMEOUT;


// Global variables
SPI_HandleTypeDef spi2;
GPIO_InitTypeDef D10;
GPIO_InitTypeDef D11;
GPIO_InitTypeDef D12;
GPIO_InitTypeDef D13;

/*
 * For convenience, configure the SPI handler here
 */
// See 769 Description of HAL drivers.pdf, Ch. 58.1 or stm32f7xx_hal_spi.c
void configureSPI() {
	spi2.Instance = SPI2; 					// Please use SPI2!
	spi2.Init.Mode = SPI_MODE_MASTER; 		// Set master mode
	spi2.Init.TIMode = SPI_TIMODE_DISABLE; 	// Use Motorola mode, not TI mode
	spi2.Init.CLKPhase = SPI_PHASE_2EDGE;
	spi2.Init.CLKPolarity = SPI_POLARITY_LOW;
	spi2.Init.DataSize = SPI_DATASIZE_16BIT;
	spi2.Init.Direction = SPI_DIRECTION_2LINES;
	spi2.Init.FirstBit = SPI_FIRSTBIT_LSB;
	spi2.Init.NSS = SPI_NSS_SOFT;
	spi2.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
	spi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	spi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
	HAL_SPI_Init(&spi2);
}

void GPIO_Init() {
	/*D10.Pin = GPIO_PIN_11;//CS
	D10.Mode = GPIO_MODE_AF_PP;
	D10.Speed = GPIO_SPEED_FREQ_LOW;
	D10.Alternate = GPIO_AF5_SPI2;*/

	D10.Pin = GPIO_PIN_11;//CS
	D10.Mode = GPIO_MODE_OUTPUT_PP;
	D10.Speed = GPIO_SPEED_FREQ_LOW;

	D11.Pin = GPIO_PIN_15;
	D11.Mode = GPIO_MODE_AF_PP;
	D11.Speed = GPIO_SPEED_FREQ_LOW;
	D11.Alternate = GPIO_AF5_SPI2;

	D12.Pin = GPIO_PIN_14;
	D12.Mode = GPIO_MODE_AF_PP;
	D12.Speed = GPIO_SPEED_FREQ_LOW;
	D12.Alternate = GPIO_AF5_SPI2;

	D13.Pin = GPIO_PIN_12;
	D13.Mode = GPIO_MODE_AF_PP;
	D13.Speed = GPIO_SPEED_FREQ_LOW;
	D13.Alternate = GPIO_AF5_SPI2;

	HAL_GPIO_Init(GPIOA, &D10);
	HAL_GPIO_Init(GPIOB, &D11);
	HAL_GPIO_Init(GPIOB, &D12);
	HAL_GPIO_Init(GPIOA, &D13);
}

void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
	if (hspi->Instance == SPI2) {
		GPIO_Init();
	}
}

int a = 1;
int b = 1;
int tempv;

void menuOpen(){
	printf("\033[s\033[10;3HMenu!: 3 toggle led - 4 version - 5 temp - 6 clear - 7 ID");
	while(1){
		flag=HAL_UART_Receive (&USB_UART, (uint8_t*) uartbuf, 1, 100);//from computer
		if(flag==HAL_OK){
			if (uartbuf[0] == '\x33'){ //3
				printf("\033[2K\033[10;3H");
				toggle();
				printf("\033[u");
				break;
			}else if(uartbuf[0] == '\x34'){ //4
				printf("\033[2K\033[10;3H");
				version();
				printf("\033[u");
				break;
			}else if(uartbuf[0] == '\x35'){ //5
				printf("\033[2K\033[10;3H");
				temp();
				printf("\033[u");
				break;
			}else if(uartbuf[0] == '\x36'){ //6
				printf("\033[2K\033[10;3H");
				clear();
				printf("\033[u");
				break;
			}else if(uartbuf[0] == '\x37'){ //7
				printf("\033[2K\033[10;3H");
				ID();
				printf("\033[u");
				break;
			}
		}
	}
}


void toggle(){
	printf("idk");
}

void version(){
	output[0]=(0b0001<<1)+0;//8 read
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		printf("Version: %d.%d",input[0]>>(8+4),(input[0]>>8)&0x0F);
	}
}

void temp(){
	output[0]=(2<<8)+(0b1100<<1)+1;//3 write
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		;
	}
	output[0]=(2<<8)+(0b1000<<1)+1;//1.1 write
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		printf("requested...");
	}
	tempv=0;
	while(1){
		output[0]=(0b0000<<1)+0;//0.3-4 read
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
		flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
		if(flag == HAL_OK){
			if((input[0]>>4)&1){//lif ready to read
				break;
			}
		}
	}
	output[0]=(0b1010<<1)+0;//5 read
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		tempv = input[0]<<8;
	}
	output[0]=(0b0010<<1)+0;//4 read
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		tempv = tempv + input[0];
	}
	printf("Temperature C: %d",357.6-(0.187*(float)tempv));
}

void clear(){
	output[0]=(8<<8)+(0b1000<<1)+1;//1.3 write
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		printf("cleared");
	}
}

void ID(){
	output[0]=(0b1001<<1)+0;//9 read
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		printf("current ID: %d",input[0]);
	}
	printf("Please give new ID:");
	scanf("%d", &tempv);
	output[0]=(128<<8)+(0b1000<<1)+1;//1.7 write
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		;
	}
	output[0]=(tempv<<8)+(0b1001<<1)+1;//9 write
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
	flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
	if(flag == HAL_OK){
		printf("set ID to %d",tempv);
	}
}

//0bD7DDDDDDD0XXXR0RRR3W
//0bD7DDDDDDD0S7SSSSSSS0
int main(void) {
	Sys_Init();
	configureSPI();
	//GPIO_Init();
	//HAL_SPI_MspInit(&spi2);
	printf("\033c\033[40;37;0m\033[2J\033[;H\033[s");
	version();
	printf("\r\nbegin: ");
	while (1) {
		flag=HAL_UART_Receive (&USB_UART, (uint8_t*) uartbuf, 1, 100);//from computer
		if(flag==HAL_OK){
			a=a%80;
			a++;
			HAL_UART_Transmit(&USB_UART, (uint8_t*) uartbuf, 1, 100);
			if (uartbuf[0] == '\x1b') {
				menuOpen();
			}else{//write to CH_BUF (write to the terminal)
				output[0]=(uartbuf[0]<<8)+(0b0110<<1)+1;//6 write
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
				flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
			}
		}

		//read from CH_BUF
		output[0]=(0b0110<<1)+0;//6 read
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
		flag = HAL_SPI_TransmitReceive(&spi2, (uint8_t*) output, (uint8_t*) input, 1, 100);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
		if(flag == HAL_OK){
			if(input[0]&0b01100000){//if there are characters in the buffer (bits S5 S6)
				uartbuf[0]=input[0]>>8;
				HAL_UART_Transmit(&USB_UART, (uint8_t*) uartbuf, 1, 100);
			}
		}
	}
}
