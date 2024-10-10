//----------------------------------
// Lab 3 - Part 3: SPI - Lab03_spi.c
//----------------------------------
//

/*
 * Ports that we will use:
 * D11 -> PB15 (MOSI)
 * D12 -> PB14 (MISO)
 *
 */

#include "init.h"

// If needed:
#include <stdio.h>
#include <stdlib.h>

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

	HAL_SPI_Init(&spi2);
}

void GPIO_Init() {
	D11.Pin = GPIO_PIN_15;
	D11.Mode = GPIO_MODE_INPUT;
	D11.Pull = GPIO_PULLUP;
	D11.Speed = GPIO_SPEED_FREQ_LOW;
	D11.Alternate = LL_GPIO_AF_5;

	D12.Pin = GPIO_PIN_14;
	D12.Mode = GPIO_MODE_INPUT;
	D12.Pull = GPIO_PULLUP;
	D12.Speed = GPIO_SPEED_FREQ_LOW;
	D12.Alternate = LL_GPIO_AF_5;

	D13.Pin = GPIO_PIN_12;
	D13.Mode = GPIO_MODE_INPUT;
	D13.Pull = GPIO_PULLUP;
	D13.Speed = GPIO_SPEED_FREQ_LOW;
	D13.Alternate = LL_GPIO_AF_5;

	HAL_GPIO_Init(GPIOB, &D11);
	HAL_GPIO_Init(GPIOB, &D12);
	HAL_GPIO_Init(GPIOB, &D13);
}

void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
	// SPI GPIO initializa	tion structure here

	if (hspi->Instance == SPI2)
	{
		// Enable SPI GPIO port clocks, set HAL GPIO init structure's values for each
		// SPI-related port pin (SPI port pin configuration), enable SPI IRQs (if applicable), etc.
	}
}

int main(void) {
	Sys_Init();
	configureSPI();
	GPIO_Init();

	printf("Your code here!\r\n");

// See 769 Description of HAL drivers.pdf, Ch. 64.2 or stm32f7xx_hal_spi.c
//
//	HAL_StatusTypeDef HAL_SPI_TransmitReceive(SPI_HandleTypeDef *hspi, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size, uint32_t Timeout)
//
}
