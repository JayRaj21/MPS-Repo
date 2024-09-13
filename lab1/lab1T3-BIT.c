//------------------------------------------------------------------------------------
// Hello.c
//------------------------------------------------------------------------------------
// Hayden Fuller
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
#include<stdio.h>
#include<stdlib.h>

char choice;
//------------------------------------------------------------------------------------
// MAIN Routine
//------------------------------------------------------------------------------------
int main(void)
{
    Sys_Init(); // This always goes at the top of main (defined in init.c)

    printf("\033[2J\033[;H"); // Erase screen & move cursor to home position
    fflush(stdout); // By default, the print buffer (stdout) is "LINE BUFFERED", that is
                    // it only prints when a line is complete, usually done by adding '\n' to the end.
                    // A partial line (without termination in a '\n') may be force to print using this command.
                    // For other labs, we will change the stdout behavior to print immediately after
                    // ANY printf() call, not just ones that contain a '\n'.


    // Need to enable clock for peripheral bus on GPIO Port J
    __HAL_RCC_GPIOJ_CLK_ENABLE();   // Through HAL
    /*RCC->AHB1ENR |= RCC_AHB1ENR_GPIOJEN; // or through registers
    //// Below two lines are example on how to access a register by knowing it's memory address
    //volatile uint32_t * RCC_AHB1_CLOCK_ENABLE = (uint32_t*) 0x40023830U; // Enable clock for peripheral bus on GPIO Port J
    //*RCC_AHB1_CLOCK_ENABLE |= 512U; // Bitmask for RCC AHB1 initialization: 0x00000200U or 512U in decimal

    GPIOJ->MODER |= 1024U; //Bitmask for GPIO J Pin 5 initialization (set it to Output mode): 0x00000400U or 1024U in decimal
    GPIOC->BSRR = (uint16_t)GPIO_PIN_5; // Turn on Green LED (LED2)
    GPIOJ->BSRR = (uint32_t)GPIO_PIN_5 << 16; // Turn off Green LED (LED2)
    GPIOJ->ODR ^= (uint16_t)GPIO_PIN_5; // Toggle LED2*/

    //ENABLES
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOJEN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOFEN;

    //INPUTS
    GPIOC->MODER &= ~((1 << 6*2) | (1 << 7*2));
    GPIOJ->MODER &= ~(1 << 1*2);
    GPIOF->MODER &= ~(1 << 6*2);


    //OUTPUTS
    GPIOJ->MODER |= ((1 << 13*2) | (1 << 5*2));
    GPIOA->MODER |= (1 << 12*2);
    GPIOD->MODER |= (1 << 4*2);

// It doesn't get lower level than this!


    //// This is an example of how to create a pointer to access a GPIO register.
    //// It is strongly recommended to follow the register access above (GPIOJ->...) and not this!!
    //// Access GPIOJ MODER register
    // volatile uint32_t * GREENLEDMODER = (uint32_t*) 0x40022400U; // Init GPIO J Pin 5 (LED2 with no Alt. func.) to Output
    // *GREENLEDMODER |= 1024U; // Bitmask for GPIO J Pin 5 initialization: 0x00000400U or 1024U in decimal
//    // Access GPIOJ BSRR register
//     volatile uint32_t * GREENLEDBSRR = (uint32_t*) 0x40022418U; // Address of GPIO J Bit Set/Reset Register
//     *GREENLEDBSRR = (uint16_t)0x0020U; // Turn on Green LED (LED2)

    HAL_Delay(1000); // Pause for a second. This function blocks the program and uses the SysTick and
                     // associated handler to keep track of time.

//    volatile uint32_t * GREENLEDODR = (uint32_t*) 0x40022414U; // Address of GPIO J Output Data Register
//    *GREENLEDODR ^= (uint16_t)0x0020U; // Toggle Green LED (LED2)
    printf("\033[c\033[0;37;40m\033[H\033[2J\033[sCLEAR!!!!!!!!!!!!!!!!!!!!!!!!!!\r\n");
    //char key;

    while(1)
    {

        if((GPIOC->IDR) & (1 << 7)){
            GPIOJ->ODR |= (1 << 13);
            printf("A");
        } else {
            GPIOJ->ODR &= ~(1 << 13);
            printf("a");
        }
        if((GPIOC->IDR) & (1 << 6)){
            GPIOJ->ODR |= (1 << 5);
            printf("B");
        } else {
            GPIOJ->ODR &= ~(1 << 5);
            printf("b");
        }
        if((GPIOJ->IDR) & (1 << 1)){
            GPIOA->ODR |= (1 << 12);
            printf("C");
        } else {
            GPIOA->ODR &= ~(1 << 12);
            printf("c");
        }
        if((GPIOF->IDR) & (1 << 6)){
            GPIOD->ODR |= (1 << 4);
            printf("D");
        } else {
            GPIOD->ODR &= ~(1 << 4);
            printf("d");
        }
        printf("\r\n");

        //TEST CODE
        //INPUTS
        /*if((GPIOC->IDR) & GPIO_PIN_7){
        //if(GPIOC->IDR){
            printf("received!\r\n");
        } else {
            printf("no\r\n");
        }
        //OUTPUTS
        key = getchar();
        if(key >= 'k'){
            printf("on\r\n");
            //GPIOJ->BSRR |= (1 << 5);
            //GPIOJ->BSRR |= GPIO_PIN_13;
            GPIOJ->BSRR = (uint16_t)0x2000U;
        } else {
            printf("off\r\n");
            //GPIOJ->BSRR &= ~(1 << 5);
            //GPIOJ->BSRR &= ~GPIO_PIN_13;
            GPIOJ->BSRR = (uint16_t)0x0020U << 16;
        }*/

        /*
        printf("Hello World!\r\n\n");
        printf("( Welcome to Microprocessor Systems )\r\n\n\n");
        printf("1=repeat, 2=clear, 0=quit.\r\n\n"); // Menu of choices

        choice = getchar();
        putchar(choice);

        // select which option to run
        // *GREENLEDBSRR = (uint16_t)0x0020U; // Turn on Green LED (LED2)
        GPIOJ->BSRR = (uint16_t)0x0020U; // Turn on Green LED (LED2)
        // HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_5, GPIO_PIN_SET);         // Turn green LED on (GPIO_PIN_SET == 1)
        if (choice == '0')
            return 1;
        else if(choice == '1')
            printf("\r\n\nHere we go again.\r\n\n");
        else if(choice == '2')          // clear the screen with <ESC>[2J
        {
            printf("\033[2J\033[;H");
            fflush(stdout);
        }
        else
        {
            // Turn OFF LED to indicate incorrect selection
            // *GREENLEDBSRR = (uint32_t)0x0020U << 16; // Turn off Green LED (LED2)
            GPIOJ->BSRR = (uint16_t)0x0020U << 16; // Turn off Green LED (LED2)
            printf("\r\nA \"");
            putchar(choice);
            printf("\" is not a valid choice.\r\n\n");
        }
        */
    }
}

