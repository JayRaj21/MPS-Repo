//--------------------------------
// Microprocessor Systems Lab 6
//--------------------------------

#include "init.h"
#include "usbh_conf.h"
#include "usbh_hid.h"
#include "usbh_core.h"
#include "ff_gen_drv.h"
#include "usbh_diskio.h"

USBH_HandleTypeDef usbhHandle;
HCD_HandleTypeDef hcdHandle;
HID_MOUSE_Info_TypeDef* mouse;
USBH_ClassTypeDef class;
uint16_t flag = 0;

void USBH_UserProcess(USBH_HandleTypeDef *, uint8_t);


int main(void){
	//System Initializations
	Sys_Init();
	USBH_Init(&usbhHandle, USBH_UserProcess, 0);
	USBH_LL_Init(&usbhHandle);
	USBH_HID_MouseInit(&usbhHandle);
	USBH_Start(&usbhHandle);

	//Main Loop
	while(1){
		printf("\033[c\033[40;37;0m\033[2J\033[;H\033[s");
		USBH_Process(&usbhHandle);
		if (flag == 1) {
			mouse = USBH_HID_GetMouseInfo(&usbhHandle);
			printf("x coord: %d\r\n", mouse->x);
			printf("y coord: %d\r\n", mouse->y);
			printf("B1 coord: %d\r\n", mouse->buttons[0]);
			printf("B2 coord: %d\r\n", mouse->buttons[1]);
			printf("B3 coord: %d\r\n", mouse->buttons[2]);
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


void HCD_IRQHandler(void) {
	HAL_HCD_IRQHandler(&hcdHandle);
}

