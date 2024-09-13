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

//change these to change the maze
#define startrow 0//start
#define startcol 4//start
#define endrow 9//finish
#define endcol 5//finish
#define rows 10//dimensions
#define cols 10//dimensions
char maze[rows][cols]={
		{'X','X','X','X',' ','X','X','X','X','X'},
		{'X','X',' ','X',' ',' ',' ',' ','X','X'},
		{'X','X',' ','X','X','X','X',' ','X','X'},
		{'X','X',' ',' ',' ',' ',' ',' ','X','X'},
		{'X','X','X','X',' ','X','X','X','X','X'},
		{'X','X','X','X',' ','X',' ',' ',' ','X'},
		{' ',' ','X','X',' ','X',' ','X',' ',' '},
		{'X',' ',' ',' ',' ',' ',' ','X',' ','X'},
		{'X',' ','X',' ','X',' ','X','X',' ','X'},
		{'X','X','X','X','X',' ','X','X','X','X'}
};
//credit to this kid for the maze layout
//https://aminoapps.com/c/minecraft/page/blog/invisible-maze-10-easy-steps/Rwuw_uWwpzRWPdjPgN2jL3eXjnxQ1v

char key;
int steps = 0;
int restartButton = 0;
int winLED = 0;
int br = 0;
int row = startrow;
int col = startcol;
int rep = 0;
int reprow = 0;
int repcol = 0;
int offset = 40-(cols>>1);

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
    //__HAL_RCC_GPIOJ_CLK_ENABLE(); 	// Through HAL
    //__HAL_RCC_GPIOA_CLK_ENABLE();
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOJEN; // or through registers
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    //// Below two lines are example on how to access a register by knowing it's memory address
    //volatile uint32_t * RCC_AHB1_CLOCK_ENABLE = (uint32_t*) 0x40023830U; // Enable clock for peripheral bus on GPIO Port J
    //*RCC_AHB1_CLOCK_ENABLE |= 512U; // Bitmask for RCC AHB1 initialization: 0x00000200U or 512U in decimal

    GPIOJ->MODER |= 1024U; //Bitmask for GPIO J Pin 5 initialization (set it to Output mode): 0x00000400U or 1024U in decimal
    GPIOA->MODER &= ~((1 << 1) | (1 << 0));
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
    //print maze and text, place cursor at start
    printf("\033[c\033[40;37;0m\033[2J\033[2;6HPress WASD to move, userPB -> key or R to restart, ESC or ^[ to exit");
    printf("\033[23;HSteps: %d",steps);
    printf("\033[23;40HWin? N");
    for(int i=0;i<rows;i++){
    	printf("\033[%d;%dH",i+4,offset);
    	for(int j=0;j<cols;j++){
    		printf("%c",maze[i][j]);
    	}
    }
    printf("\033[%d;%dH",row+4,col+offset);
    GPIOJ->BSRR = (uint32_t)GPIO_PIN_5 << 16;
    fflush(stdout);

    while(1)
    {
    	fflush(stdout);
		key = tolower(getchar());
    	if((GPIOA->IDR) & (1 << 0)){
    		GPIOJ->BSRR = (uint32_t)GPIO_PIN_5 << 16;
			steps = 0;
			restartButton = 0;
			winLED = 0;
			//GPIO CODE HERE (and put this in an interrupt or something for the PB)
			row = startrow;
			col = startcol;
			printf("\033[%d;%dH",startrow+4,startcol+offset);
    	}

		//repaint any chars back to black if needed
		if(rep){
			if(reprow<0 || reprow>rows-1 || repcol<0 || repcol>cols-1){
				printf("\033[s\033[%d;%dH\033[40m \033[u",reprow+4,repcol+offset);
			}else{
				printf("\033[s\033[%d;%dH\033[40m%c\033[u",reprow+4,repcol+offset,maze[reprow][repcol]);
			}
			rep=0;
		}
		//handle key presses
		switch(key){
		case '\x77'://W
			steps++;
			printf("\033[A");
			if(row > 0 && maze[row-1][col]==' '){//if valid, move there
				row--;
			}else{//if not valid, color the background red and track it so it can be turned back to black
				rep=1;
				reprow=row-1;
				repcol=col;
				if(row>0){
					printf("\033[41m%c\033[D\033[40m\033[B",maze[row-1][col]);
				}else{
					printf("\033[41m \033[D\033[40m\033[B");
				}
			}
			break;
		case '\x61'://A
			steps++;
			printf("\033[D");
			if(col > 0 && maze[row][col-1]==' '){
				col--;
			}else{
				rep=1;
				reprow=row;
				repcol=col-1;
				if(col>0){
					printf("\033[41m%c\033[D\033[40m\033[C",maze[row][col-1]);
				}else{
					printf("\033[41m \033[D\033[40m\033[C");
				}
			}
			break;
		case '\x73'://S
			steps++;
			printf("\033[B");
			if(row < rows-1 && maze[row+1][col]==' '){
				row++;
			}else{
				rep=1;
				reprow=row+1;
				repcol=col;
				if(row<rows-1){
					printf("\033[41m%c\033[D\033[40m\033[A",maze[row+1][col]);
				}else{
					printf("\033[41m \033[D\033[40m\033[A");
				}
			}
			break;
		case '\x64'://D
			steps++;
			printf("\033[C");
			if(col < cols-1 && maze[row][col+1]==' '){
				col++;
			}else{
				rep=1;
				reprow=row;
				repcol=col+1;
				if(col<cols-1){
					printf("\033[41m%c\033[D\033[40m\033[D",maze[row][col+1]);
				}else{
					printf("\033[41m \033[D\033[40m\033[D");
				}
			}
			break;
		case '\x72'://R reset maze, return everything to starting values
			steps = 0;
			restartButton = 0;
			winLED = 0;
			//GPIO CODE HERE (and put this in an interrupt or something for the PB)
			row = startrow;
			col = startcol;
			printf("\033[%d;%dH",startrow+4,startcol+offset);
			break;
		case '\x1b'://ESC
			br=1;
			break;
		}
		if(br){
			GPIOJ->BSRR = (uint32_t)GPIO_PIN_5 << 16;
			printf("\033[10;37HEXITING");
			fflush(stdout);
			break;
		}
		//check for win
		if(row==endrow && col==endcol){
			winLED=1;
		}

		//print the steps and win and return to previous location
		printf("\033[s\033[23;HSteps: %d",steps);
		if(winLED){
			GPIOJ->BSRR = (uint32_t)GPIO_PIN_5;
			printf("\033[23;40HWin? Y\033[u");
		}else{
			GPIOJ->BSRR = (uint32_t)GPIO_PIN_5 << 16;
			printf("\033[23;40HWin? N\033[u");
		}
    }
}

