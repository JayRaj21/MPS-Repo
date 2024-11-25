//---------------------------------------
// Microprocessor Systems Lab 6 - Part 1
//---------------------------------------

#include "init.h"
#include "usbh_conf.h"
#include "usbh_hid.h"
#include "usbh_core.h"
#include "ff_gen_drv.h"
#include "usbh_diskio.h"

USBH_HandleTypeDef husbh;
HCD_HandleTypeDef hcdHandle;
HID_MOUSE_Info_TypeDef* mouse;
uint16_t flag = 0;

void USBH_UserProcess(USBH_HandleTypeDef *, uint8_t);


int main(void){
	//System Initializations
	Sys_Init();
	USBH_Init(&husbh, USBH_UserProcess, 0);
	USBH_LL_Init(&husbh);
	USBH_HID_MouseInit(&husbh);
	USBH_Start(&husbh);

	//Main Loop
	while(1){
		printf("\033[c\033[40;37;0m\033[2J\033[;H\033[s");
		USBH_Process(&husbh);
		if (flag == 1) {
			mouse = USBH_HID_GetMouseInfo(&husbh);
			printf("x coord: %d\r\n", mouse->x);
			printf("y coord: %d\r\n", mouse->y);
			printf("B1: %d\r\n", mouse->buttons[0]);
			printf("B2: %d\r\n", mouse->buttons[1]);
			printf("B3: %d\r\n", mouse->buttons[2]);
		}
		else if (flag == 0) {
			printf("Device Not Connected\r\n");
		}
		else {
			printf("Weird things are happening that I don't understand\r\n");
		}
	}
}

void USBH_UserProcess(USBH_HandleTypeDef *phost, uint8_t id) {
	switch (id) {
		case HOST_USER_DISCONNECTION:
			flag = 0;
			break;

		case HOST_USER_CONNECTION:
			flag = 1;
			break;

		case HOST_USER_CLASS_ACTIVE:
			flag = 2;
			break;

		default:
			break;
	}
}
