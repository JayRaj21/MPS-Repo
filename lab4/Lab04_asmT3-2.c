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
float var1 = 3;
float var2 = 4;
float temp1;
float temp2;

//function prototypes
void task1(void);
void task2(float a, float b);
void task3(float x);
void task4(float x);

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
	float a;
	asm("VLDR.F32 s0, =0x3f800000 \r\n VLDR.F32 s1, =0x40000000 \r\n VADD.F32 s2, s0, s1");
	asm("VSTR.F32 s2, %0" : "=m"(a));
	printf("%f\r\n", a);
}

void task2(float a, float b) {
	float c;
	asm("VLDR.F32 s0, =0x40400000 \r\n VLDR.F32 s1, =0x40800000");
	asm("VMUL.F32 %[out], s0, s1" : [out] "=t" (c));
	printf("%f\r\n", c);
}

void task3(float x) {
	float c;//              2                            3                               5
	asm("VLDR.F32 s0, =0x40000000 \r\n VLDR.F32 s1, =0x40400000 \r\n VLDR.F32 s2, =0x40a00000");
	asm("VMUL.F32 %[out],s1,s0" :[out] "=t" (temp1));
	asm("VDIV.F32 %[out],%[in1],s1" :[out] "=t" (temp2) :[in1] "t" (temp1));
	asm("VADD.F32 %[out],%[in1],s2" :[out] "=t" (c) :[in1] "t" (temp2));
	printf("%f\r\n", c);
}

void task4(float x) {
	float c;
	float d;//              2                            3                               5                            0
	asm("VLDR.F32 s0, =0x40000000 \r\n VLDR.F32 s1, =0x40400000 \r\n VLDR.F32 s2, =0x40a00000 \r\n VLDR.F32 s3, =0x00000000");
	asm("VDIV.F32 %[out],s1,s1" :[out] "=t" (temp1));
	asm("VADD.F32 s4,s0,s1");
	asm("VMLA.F32 s4, %[in1],s0" ::[in1] "t" (temp1));
	asm("VADD.F32 %[out],s4,s3" :[out] "=t" (d));
	printf("%f\r\n", d);
}
