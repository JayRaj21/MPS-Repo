//--------------------------------
// Microprocessor Systems Lab 6 - Part 2
//--------------------------------
/*
 * Register the USBH MSC Class with the USBH driver,
 * Link the USBH driver handle with the FatFs driver through the FATFS_LinkDriver() function,
 * Detect if connected device is USBH MSC Class or USBH HID Class,
 * Access the drive through the FatFs driver (starting with the f_mount() function).
 */

#include "init.h"
#include "usbh_conf.h"
#include "usbh_hid.h"
#include "usbh_core.h"
#include "ff_gen_drv.h"
#include "usbh_diskio.h"

USBH_HandleTypeDef husbh;
DIR dir;
HCD_HandleTypeDef hcdHandle;
FATFS fatFsHandle;
HID_MOUSE_Info_TypeDef* mouse;

int cx=0; //lasting cordinates x and y
int cy=0;
int x=0;
int y=0;
int callbackflag=0;
uint16_t flag = 0;
uint16_t mountFlag = 0;
char fileName[10];
char path[] = "0:/";
FRESULT result;
char* fileStr;
int16_t uartLength = 0;
char uartBuffer[100];
int nfile, ndir;

void USBH_UserProcess(USBH_HandleTypeDef *, uint8_t);
void USBH_HID_EventCallback(USBH_HandleTypeDef *);
void mouseAction(void);

int main(void){
	//System Initializations
	Sys_Init();
	USBH_LL_Init(&husbh);
	USBH_Init(&husbh, USBH_UserProcess, 0);
	USBH_RegisterClass(&husbh, &USBH_msc);
	USBH_RegisterClass(&husbh, USBH_HID_CLASS);
	FATFS_LinkDriver(&USBH_Driver, path);
	USBH_Start(&husbh);
	nfile = 0;
	ndir = 0;

	//Main Loop
	while(1){
//		printf("\033[c\033[40;37;0m\033[2J\033[;H\033[s");
		USBH_Process(&husbh);
		//mouseAction();
		if (flag == 2){
			result = f_opendir(&dir, path);

			//printf("Device Connected and Active\r\n");
			FILINFO fno;
			result = f_readdir(&dir, &fno);

//			if ((result != 0) || (fno.fname[0] == 0)) {
//				printf("Problems with reading file.\r\n");
//				break;
//			}
//			else {
//				printf("Successfully read file\r\n");
//			}
			if (fno.fattrib & AM_DIR) {            /* Directory */
				printf("Dir: <DIR>   %s\r\n", fno.fname);
				ndir++;
			} else {                               /* File */
				printf("File: %10u %s\r\n", fno.fsize, fno.fname);
				nfile++;
			}
			if (nfile >= 3 && ndir >= 1) {
				asm("nop");
				asm("nop");
				asm("nop");
				asm("nop");
				break;
			}
			//sprintf(fileStr, "%c%c%c%c %10d %s/%s", ((fno.fattrib & AM_DIR) ? 'D' : '-'), (int) fno.fsize, path, fno.fname);
			//(fileStr);
		}
		else if (flag == 1) {
			printf("Device Connected without being active\r\n");
		}
		else if (flag == 0) {
			printf("Device Disconnected\r\n");
		}
		else {
			printf("Weird things happening\r\n");
		}
		HAL_Delay(100);
	}
}

void mouseAction(void) {
	switch (flag){
		case 0:
			printf("\033[2J\033[;Hdevice disconnected\r\n");
			break;
		case 1:
			printf("\033[2J\033[;Hdevice connected\r\n");
			break;
		case 2:
			//printf("\033[2J\033[;Hdevice active\r\n");
			if(callbackflag){
				callbackflag = 0;
				mouse = USBH_HID_GetMouseInfo(&husbh);
				x=mouse->x;
				y=mouse->y;
				printf("x coord: %d\r\n", x);
				printf("y coord: %d\r\n", y);
				printf("B1: %d\r\n", mouse->buttons[0]);
				printf("B2: %d\r\n", mouse->buttons[1]);
				printf("B3: %d\r\n", mouse->buttons[2]);
				if(x>127){
					cx=cx+x-255;
				}else{
					cx+=x;
				}
				if(x>127){
					cy=cy+y-255;
				}else{
					cy+=y;
				}
				printf("current coords: %d,%d\r\n", cx, cy);
			}
			break;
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
			result = f_mount(&fatFsHandle, path, 1);
			break;

		default:
			break;
	}
}


void USBH_HID_EventCallback(USBH_HandleTypeDef *phost){
	callbackflag = 1;
}

