//--------------------------------
// Microprocessor Systems Lab 6
//--------------------------------
/*
 * The general structure of a program using the USB Host Library (USBH) is as follows:
 * System Initializations
 * Application Initializations
 * USBH Driver Initialization
 * USB Driver Class Registrations: Add device types to handle.
 * Start USBH Driver
 * while(1)
 * 	  Update USB State: USB_Process()
 * 	  Read/Send USB Data
 * 	  Other Application Duties
 *
 *
 */
#include "init.h"
#include "usbh_conf.h"
#include "usbh_hid.h"
#include "usbh_core.h"
#include "ff_gen_drv.h"
#include "usbh_diskio.h"

USBH_HandleTypeDef usbhHandle;
HCD_HandleTypeDef hcdHandle;
HID_MOUSE_Info_TypeDef* mouse;

void USBH_UserProcess(USBH_HandleTypeDef *, uint8_t);


int main(void){
	 // System Initializations
	Sys_Init();
	USBH_Init(&usbhHandle, USBH_UserProcess, 0);
	USBH_LL_Init(&usbhHandle);

	// Application Initializations
	// USBH Driver Initialization
	USBH_RegisterClass(&usbhHandle, mouse);
	USBH_HID_MouseInit(&usbhHandle);

	USBH_Start(&usbhHandle);
	while(1){
		USBH_Process(&usbhHandle);
		mouse = USBH_HID_GetMouseInfo(&usbhHandle);
		printf("Connectivity Status:"); //    <----- figure this one out
		printf("x coord: %d\r\n", mouse->x);
		printf("y coord: %d\r\n", mouse->y);
		printf("B1 coord: %d\r\n", mouse->buttons[0]);
		printf("B2 coord: %d\r\n", mouse->buttons[1]);
		printf("B3 coord: %d\r\n", mouse->buttons[2]);
		//Other Application Duties
	}
}

void USBH_UserProcess(USBH_HandleTypeDef *phost, uint8_t id) {
	switch (id) {
		case HOST_USER_DISCONNECTION:
			//phost->gState = HOST_USER_DISCONNECTION;
			break;

		case HOST_USER_CLASS_ACTIVE:
			//phost->gState = HOST_USER_CLASS_ACTIVE;
			break;

		case HOST_USER_CONNECTION:
			//phost->gState = HOST_USER_CONNECTION;
			break;

		default:
			break;
	}
}


void HCD_IRQHandler(void) {
	HAL_HCD_IRQHandler(&hcdHandle);
}

