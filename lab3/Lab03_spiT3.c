//----------------------------------
// Lab 3 - Part 3: SPI - Lab03_spi.c
// Hayden Fuller
//----------------------------------

/*
 * Ports that we will use:
 * D11 -> PB15 (MOSI)
 * D12 -> PB14 (MISO)
 * D13 -> PA12 (SCK)
 *
 */

#include "init.h"
#include <stdio.h>
#include <stdlib.h>

//UART for computer stuff
char input[1];
int flag=HAL_TIMEOUT;


// Global variables
SPI_HandleTypeDef spi2;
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
	spi2.Init.CLKPhase = SPI_PHASE_1EDGE;
	spi2.Init.CLKPolarity = SPI_POLARITY_LOW;
	spi2.Init.DataSize = SPI_DATASIZE_8BIT;
	spi2.Init.Direction = SPI_DIRECTION_2LINES;
	spi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
	spi2.Init.NSS = SPI_NSS_SOFT;
	spi2.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
	spi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	spi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
	HAL_SPI_Init(&spi2);
}

void GPIO_Init() {
	D11.Pin = GPIO_PIN_15;
	D11.Mode = GPIO_MODE_AF_PP;
	D11.Pull = GPIO_PULLUP;
	D11.Speed = GPIO_SPEED_FREQ_LOW;
	D11.Alternate = GPIO_AF5_SPI2;

	D12.Pin = GPIO_PIN_14;
	D12.Mode = GPIO_MODE_AF_PP;
	D12.Pull = GPIO_PULLUP;
	D12.Speed = GPIO_SPEED_FREQ_LOW;
	D12.Alternate = GPIO_AF5_SPI2;

	D13.Pin = GPIO_PIN_12;
	D13.Mode = GPIO_MODE_AF_PP;
	D13.Pull = GPIO_PULLUP;
	D13.Speed = GPIO_SPEED_FREQ_LOW;
	D13.Alternate = GPIO_AF5_SPI2;

	HAL_GPIO_Init(GPIOB, &D11);
	HAL_GPIO_Init(GPIOB, &D12);
	HAL_GPIO_Init(GPIOA, &D13);
}

void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
	// SPI GPIO initHAL_UART_MspInitialization structure here


	if (hspi->Instance == SPI2) {

		// Enable SPI GPIO port clocks, set HAL GPIO init structure's values for each
		// SPI-related port pin (SPI port pin configuration), enable SPI IRQs (if applicable), etc.
		GPIO_Init();
	}
}

int a = 1;
int b = 1;

int main(void) {
	Sys_Init();
	configureSPI();
	//GPIO_Init();
	//HAL_SPI_MspInit(&spi2);
	printf("\033c\033[40;37;0m\033[2J\033[;H\033[s");
	printf("\033[1;2r");
	while (1) {
		flag=HAL_UART_Receive (&USB_UART, (uint8_t*) input, 1, 100);//from computer
		if(flag==HAL_OK){
			printf("\033[uA\033[s");
			a=a%80;
			a++;
			printf("\033[3;%dH",a);
			HAL_UART_Transmit(&USB_UART, (uint8_t*) input, 1, 100);
			HAL_SPI_Transmit(&spi2, (uint8_t*) input, 1, 100);
		}

		flag = HAL_SPI_Receive(&spi2, (uint8_t*) input, 1, 100);//from SPI
		if ((flag == HAL_OK) && (input[0] != '\x00')) {
			printf("\033[uB\033[s");
			b=b%80;
			b++;
			printf("\033[6;%dH",b);
			HAL_UART_Transmit(&USB_UART, (uint8_t*) input, 1, 100);
			input[0]='\x00';
		}
		//checks for <ESC> character then breaks out of loop
		if (input[0] == '\x1b') {
			printf("\r\nEEXITING!!!\r\n");
			break;
		}
	}

// See 769 Description of HAL drivers.pdf, Ch. 64.2 or stm32f7xx_hal_spi.c
//
//	HAL_StatusTypeDef HAL_SPI_TransmitReceive(SPI_HandleTypeDef *hspi, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size, uint32_t Timeout)
//
}
