/*
 * Configure the 769 and wire external electronics to properly execute the following tasks. While the team
 * should generally work together on this task, one team member should implement this functionality using
 * only registers while the other team member uses the HAL driver (two separate programs).
 * Set each accessible on-board LED (LD1-LD4) port pin to function as a digital output.
 * Set the Arduino Header pins D0 through D3 to be digital inputs with internal pull-up resistors enabled.
 * Connect 4 digital lines of an Analog Discovery Board to D0-D3 pins. Configure these digital lines
 * within Waveforms to be outputs (to use a switches).
 * Continuously read the state of the switches and turn on or off an LED accordingly. The switch
 * connected to D0 should control LD1, D1 controls LD2, etc.
 *
 * Notes:
 * 1. D4 uses inverted logic.
 * 2. The grounds of the Analog Discovery Board and the DISCO board must be connected together for this to work properly.
 * 3. Pins PA9 and PA10 are used to produce the UART link to the computer. If your UART link is not working, make sure that you have not modified these pins!
 * 4. Be very careful not to modify pins PA13 and PA14. This may cause difficulty in programming the board.
 *
 * Resources used to find GPIO info:
 * R2: pg 21
 * R5: pgs 229 and 235
 * R6: pgs 406, 407, 408, 414
 *
 * Necessary Ports and Pins:
 * LD1 = PJ13
 * LD2 = PJ5
 * LD3 = PA12
 * LD4 = PD4
 * D0 = PC7
 * D1 = PC6
 * D2 = PJ1
 * D4 = PF6
 */

// Includes
#include "stm32f769xx.h"
#include "hello.h"
#include<stdint.h>

// MAIN Routine
int main(void)
{
	Sys_Init();

	__HAL_RCC_GPIOJ_CLK_ENABLE(); //initializing clock for Port J
	__HAL_RCC_GPIOA_CLK_ENABLE(); //initializing clock for Port A
	__HAL_RCC_GPIOD_CLK_ENABLE(); //initializing clock for Port D
	__HAL_RCC_GPIOC_CLK_ENABLE(); //initializing clock for Port C
	__HAL_RCC_GPIOF_CLK_ENABLE(); //initializing clock for Port F

	GPIO_InitTypeDef LD1; //LD1 definition
	LD1.Pin = GPIO_PIN_13;
	LD1.Mode = GPIO_MODE_OUTPUT_PP;
	LD1.Pull = GPIO_NOPULL;
	LD1.Speed = GPIO_SPEED_FREQ_LOW;
	//LD1.Alternate = 0;

	GPIO_InitTypeDef LD2; //LD2 definition
	LD2.Pin = GPIO_PIN_5;
	LD2.Mode = GPIO_MODE_OUTPUT_PP;
	LD2.Pull = GPIO_NOPULL;
	LD2.Speed = GPIO_SPEED_FREQ_LOW;
	//LD2.Alternate = 0;

	GPIO_InitTypeDef LD3; //LD3 definition
	LD3.Pin = GPIO_PIN_12;
	LD3.Mode = GPIO_MODE_OUTPUT_PP;
	LD3.Pull = GPIO_NOPULL;
	LD3.Speed = GPIO_SPEED_FREQ_LOW;
	//LD3.Alternate = 0;

	GPIO_InitTypeDef LD4; //LD4 definition
	LD4.Pin = GPIO_PIN_4;
	LD4.Mode = GPIO_MODE_OUTPUT_PP;
	LD4.Pull = GPIO_NOPULL;
	LD4.Speed = GPIO_SPEED_FREQ_LOW;
	//LD4.Alternate = 0;

	GPIO_InitTypeDef D0; //D0 definition
	D0.Pin = GPIO_PIN_7;
	D0.Mode = GPIO_MODE_INPUT;
	D0.Pull = GPIO_PULLUP;
	D0.Speed = GPIO_SPEED_FREQ_LOW;
	//D0.Alternate = 0;

	GPIO_InitTypeDef D1; //D1 definition
	D1.Pin = GPIO_PIN_6;
	D1.Mode = GPIO_MODE_INPUT;
	D1.Pull = GPIO_PULLUP;
	D1.Speed = GPIO_SPEED_FREQ_LOW;
	//D1.Alternate = 0;

	GPIO_InitTypeDef D2; //D2 definition
	D2.Pin = GPIO_PIN_1;
	D2.Mode = GPIO_MODE_INPUT;
	D2.Pull = GPIO_PULLUP;
	D2.Speed = GPIO_SPEED_FREQ_LOW;
	//D2.Alternate = 0;

	GPIO_InitTypeDef D3; //D3 definition
	D3.Pin = GPIO_PIN_6;
	D3.Mode = GPIO_MODE_INPUT;
	D3.Pull = GPIO_PULLUP;
	D3.Speed = GPIO_SPEED_FREQ_LOW;
	//D3.Alternate = 0;

	//Initializes pins that will be used for input and output
    HAL_GPIO_Init(GPIOJ, &LD1);
    HAL_GPIO_Init(GPIOJ, &LD2);
    HAL_GPIO_Init(GPIOA, &LD3);
    HAL_GPIO_Init(GPIOD, &LD4);
    HAL_GPIO_Init(GPIOC, &D0);
    HAL_GPIO_Init(GPIOC, &D1);
    HAL_GPIO_Init(GPIOJ, &D2);
    HAL_GPIO_Init(GPIOF, &D3);

    HAL_Delay(1000); // Pause for a second. This function blocks the program and uses the SysTick and

    //loop will contain all program logic
    while(1)
    {
    	// D0 to LD1
    	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == 1) {
    		HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_13, GPIO_PIN_SET);
    	}
    	else {
    		HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_13, GPIO_PIN_RESET);
    	}
    	// D1 to LD2
    	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == 1) {
			HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_5, GPIO_PIN_SET);
		}
    	else {
			HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_5, GPIO_PIN_RESET);
		}
    	// D2 to LD3
    	if (HAL_GPIO_ReadPin(GPIOJ, GPIO_PIN_1) == 1) {
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, GPIO_PIN_SET);
		}
    	else {
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, GPIO_PIN_RESET);
		}
    	// D3 to LD4
    	if (HAL_GPIO_ReadPin(GPIOF, GPIO_PIN_6) == 0) {
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);
		}
		else {
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET);
		}
    }
}

