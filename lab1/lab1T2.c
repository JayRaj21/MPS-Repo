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
//#include<ctype.h>

#include<stdint.h>

char key;
int pr = 0;
int npr = 0;
int col = 0;
//------------------------------------------------------------------------------------
// MAIN Routine
//------------------------------------------------------------------------------------
int main(void)
{
    Sys_Init(); // This always goes at the top of main (defined in init.c)

    //printf("\033[2J\033[;H"); // Erase screen & move cursor to home position
    //fflush(stdout); // By default, the print buffer (stdout) is "LINE BUFFERED", that is
                    // it only prints when a line is complete, usually done by adding '\n' to the end.
                    // A partial line (without termination in a '\n') may be force to print using this command.
                    // For other labs, we will change the stdout behavior to print immediately after
                    // ANY printf() call, not just ones that contain a '\n'.


    // Need to enable clock for peripheral bus on GPIO Port J
    __HAL_RCC_GPIOJ_CLK_ENABLE();   // Through HAL
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOJEN; // or through registers
    //// Below two lines are example on how to access a register by knowing it's memory address
    //volatile uint32_t * RCC_AHB1_CLOCK_ENABLE = (uint32_t*) 0x40023830U; // Enable clock for peripheral bus on GPIO Port J
    //*RCC_AHB1_CLOCK_ENABLE |= 512U; // Bitmask for RCC AHB1 initialization: 0x00000200U or 512U in decimal

    GPIOJ->MODER |= 1024U; //Bitmask for GPIO J Pin 5 initialization (set it to Output mode): 0x00000400U or 1024U in decimal
    GPIOJ->BSRR = (uint16_t)GPIO_PIN_5; // Turn on Green LED (LED2)
    GPIOJ->BSRR = (uint32_t)GPIO_PIN_5 << 16; // Turn off Green LED (LED2)
    GPIOJ->ODR ^= (uint16_t)GPIO_PIN_5; // Toggle LED2

// It doesn't get lower level than this!


    //// This is an example of how to create a pointer to access a GPIO register.
    //// It is strongly recommended to follow the register access above (GPIOJ->...) and not this!!
    //// Access GPIOJ MODER register
    // volatile uint32_t * GREENLEDMODER = (uint32_t*) 0x40022400U; // Init GPIO J Pin 5 (LED2 with no Alt. func.) to Output
    // *GREENLEDMODER |= 1024U; // Bitmask for GPIO J Pin 5 initialization: 0x00000400U or 1024U in decimal
//    // Access GPIOJ BSRR register
//     volatile uint32_t * GREENLEDBSRR = (uint32_t*) 0x40022418U; // Address of GPIO J Bit Set/Reset Register
//     *GREENLEDBSRR = (uint16_t)0x0020U; // Turn on Green LED (LED2)

    //HAL_Delay(1000); // Pause for a second. This function blocks the program and uses the SysTick and
                     // associated handler to keep track of time.

//    volatile uint32_t * GREENLEDODR = (uint32_t*) 0x40022414U; // Address of GPIO J Output Data Register
//    *GREENLEDODR ^= (uint16_t)0x0020U; // Toggle Green LED (LED2)

    //printf("\033[34;43m\033[2J\033[;H01234567891123456789212345678931234567894123456789512345678961234567897123456789\033[;H");
    //fflush(stdout);
    printf("\033[c\033[34;43m\033[2J");
    printf("\033[2J\033[2;28HPress ESC or ^[ to exit");
    printf("\033[23;HPrinting: %d, Non-Printing: %d",pr,npr);
    printf("\033[5;H--------------------------------------------------------------------------------");
    printf("\033[13;H--------------------------------------------------------------------------------");
    printf("\033[17;HPress a key to begin!");
    printf("\033[6;12r\033[6;5H");
    fflush(stdout);
    while(1)
    {
        fflush(stdout);
        key = getchar();

        if(key > '\x1f' && key != '\x7f'){
            printf("%c",key);
            printf("\033[s\033[17;H\033[2KThe received value $%02x is %c\033[u",key,key);
            pr++;
        }else{
            printf("\?");
            printf("\033[s\033[17;H\033[2K\033[31mThe received value $%02x is non-printing ^%c\033[34m\033[u",key,(key+'\x40'));
            npr++;
        }
        //move tracker along with cursor, print and reset at end of line
        col++;
        if(col==72){//row full
            printf("\033D\r\033[4C");
            col=0;
        }

        //print the character count and return to previous location
        printf("\033[s\033[23;HPrinting: %d, Non-Printing: %d\033[u",pr,npr);

        //check for exit
        if(key == '\x1b'){
            printf("\033[15;37HEXITING");
            fflush(stdout);
            break;
        }
    }
}

