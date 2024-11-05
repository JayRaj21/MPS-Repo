//--------------------------------
// Lab 4 - Task 3
//--------------------------------
/* Task Set 1
 * 1. In basic in-line assembly only: load (into registers) and add two integer numbers (hard-coded). Use
 * 	  extended assembly to pass the resultant value to a C variable and print it.
 * 2. In extended assembly: multiply 2 int32_t variables (signed long).
 * 3. In extended assembly: evaluate the equation (2x/3)+5 through 32-bit integer math: addition (ADD),
 *	  multiplication (MUL), and division (DIV). See Note #1.
 * 4. In extended assembly: evaluate the previous equation using integer MAC commands where applicable.
 */

#include "init.h"

//constant values
const uint32_t multiplier = 2U;
const uint32_t divisor = 3U;
const uint32_t additive = 5U;

//variables for calculations
volatile signed int output;
int32_t var1 = 3;
int32_t var2 = 4;
int32_t temp1;
int32_t temp2;

//function prototypes
void task1(void);
void task2(int32_t a, int32_t b);
void task3(int32_t x);
void task4(int32_t x);

//main function
int main(void) {
	//Initialization code
	Sys_Init();
	printf("\033[c\033[40;37;0m\033[2J\033[;H\033[s");

	//actually doing things
	task1();				//  3 = 1 + 2
	task2(var1, var2); 		// 12 = 3 * 4
	task3(var1);			//  7 = ((2 * 3) / 3) + 5
	task4(var1);			//  7 = ((2 * 3) / 3) + 5
}

void task1(void) {
	asm("LDR r0, =0x0001 \r\n LDR r1, =0x0002 \r\n ADD r2, r0, r1");
	asm("STR r2, %0" : "=m"(output));
	printf("%d\r\n", output);
}

void task2(int32_t a, int32_t b) {
	asm("MUL %[out], %[tmpA], %[tmpB]" : [out] "=r" (output) : [tmpA] "r" (a), [tmpB] "r" (b));
	printf("%d\r\n", output);
}

void task3(int32_t x) {
	asm("MUL %[out],%[in1],%[in2]" :[out] "=r" (temp1) :[in1] "r" (x),[in2] "r" (multiplier));
	asm("SDIV %[out],%[in1],%[in2]" :[out] "=r" (temp2) :[in1] "r" (temp1),[in2] "r" (divisor));
	asm("ADD %[out],%[in1],%[in2]" :[out] "=r" (output) :[in1] "r" (temp2),[in2] "r" (additive));
	printf("%d\r\n", output);
}

void task4(int32_t x) {
	asm("SDIV %[out],%[in1],%[in2]" :[out] "=r" (temp1) :[in1] "r" (x),[in2] "r" (divisor));
	asm("MLA %[out], %[in1], %[in2], %[in3]" :[out] "=r" (output) :[in1] "r" (temp1),[in2] "r" (multiplier), [in3] "r" (additive));
	printf("%d\r\n", output);
}
