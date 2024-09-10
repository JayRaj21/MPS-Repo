//------------------------------------------------------------------------------------
// Hello.c
//------------------------------------------------------------------------------------
//
// Test program to demonstrate serial port I/O.  This program writes a message on
// the console using the printf() function, and reads characters using the getchar()
// function.  An ANSI escape sequence is used to clear the screen if a '2' is typed.
// A '1' repeats the message and the program responds to other input characters with
// an appropriate message.
//
// Any valid keystroke turns on the green LED on the board; invalid entries turn it off
//


//------------------------------------------------------------------------------------
// Includes
//------------------------------------------------------------------------------------
#include "stm32f769xx.h"
#include "hello.h"

#include<stdint.h>

char choice;
//------------------------------------------------------------------------------------
// MAIN Routine
//------------------------------------------------------------------------------------
int main(void)
{
    Sys_Init(); // This always goes at the top of main (defined in init.c)

    __HAL_RCC_GPIOJ_CLK_ENABLE(); 	// Through HAL
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOJEN; // or through registers

    GPIOJ->MODER |= ((1 << 13*2) | (1 << 5*2));


    HAL_Delay(1000); // Pause for a second. This function blocks the program and uses the SysTick and
                     // associated handler to keep track of time.

    while(1)
    {
		choice = getchar();

        // HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_5, GPIO_PIN_SET);         // Turn green LED on (GPIO_PIN_SET == 1)
        if(choice == '1'){
            printf("\r\n\non\r\n\n");
			GPIOJ->BSRR = (uint16_t)0x0020U; // Turn on Green LED (LED2)
        } else if(choice == '2')          // clear the screen with <ESC>[2J
        {
            printf("\r\n\noff\r\n\n");
    		GPIOJ->BSRR = (uint16_t)0x0020U << 16; // Turn on Green LED (LED2)
        }
        else
        {
            printf("%c is not a valid choice.\r\n\n",choice);
        }
    }
}

