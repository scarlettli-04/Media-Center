#define osObjectsPublic
// #include "osObjects.h"
// #include "cmsis_os.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "type.h"
#include "LPC17xx.h"
#include "KBD.h"
#include "GLCD.h"
// Images for photo gallery
// #include "sphere.c"
// #include "rubixcube.c"
// #include "canadadry.c"
#include "chiikawa.c"
#include "hachiware.c"
#include "usagi.c"
// Audio files
#include "usb.h"
#include "usbcfg.h"
#include "usbhw.h"
#include "usbcore.h"
#include "usbaudio.h"

#define __FI_Big			1
#define __FI_Small		0

#define Pink           0x9e276d

// Bitband addresses to LEDs
#define ADDRESS(x) (*((volatile unsigned long *)(x)))
#define BitBand(x, y) ADDRESS(((unsigned long)(x) & 0xF0000000) | 0x02000000 |(((unsigned long)(x) & 0x000FFFFF) << 5) | ((y) << 2))
#define LED1 BitBand(&LPC_GPIO1->FIOPIN, 28)
#define LED2 BitBand(&LPC_GPIO1->FIOPIN, 29)
#define LED3 BitBand(&LPC_GPIO1->FIOPIN, 31)
#define LED4 BitBand(&LPC_GPIO2->FIOPIN, 2)
#define LED5 BitBand(&LPC_GPIO2->FIOPIN, 3)
#define LED6 BitBand(&LPC_GPIO2->FIOPIN, 4)
#define LED7 BitBand(&LPC_GPIO2->FIOPIN, 5)
#define LED8 BitBand(&LPC_GPIO2->FIOPIN, 6)

// Global variables
uint32_t joystick;										// KBD value (i.e. joystick reading value)
int loopExit;													// Variable to exit loop from switch case
int goBack;														// Variable to exit back to main menu (user must press 2x)
int select;														// Variable to track indices

extern int audioMain (void);
extern void pongMain (void);

/* ------------------------------------------------ Functions ------------------------------------------------ */
// Create delay
void delay (volatile unsigned int count) {
	while (count) {
		count--;
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Main menu ------------------------------------------------ */
void mainMenu (int select) {
	GLCD_SetBackColor(Pink); 					// Background pink --> purple
	GLCD_SetTextColor(White);
	GLCD_DisplayString(0, 0, __FI_Big, "                    ");
	GLCD_DisplayString(1, 0, __FI_Big, "     Main Menu      ");
	GLCD_DisplayString(2, 0, __FI_Big, "                    ");
	GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
	GLCD_DisplayString(26, 0, __FI_Small, "      Browse options with joystick: UP and DOWN      ");
	GLCD_DisplayString(27, 0, __FI_Small, "                                                     ");
	GLCD_DisplayString(28, 0, __FI_Small, "                   PUSH to select                    ");
	GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");
	
	if (select == 1){
		GLCD_SetBackColor(White);
		GLCD_SetTextColor(Magenta);
		GLCD_DisplayString(4, 0, __FI_Big, "  Photo Gallery <-  ");
		GLCD_SetTextColor(Black);
		GLCD_DisplayString(5, 0, __FI_Big, "  MP3 Player        ");
		GLCD_DisplayString(6, 0, __FI_Big, "  Games             ");
	} else if (select == 2) {
		GLCD_SetBackColor(White);
		GLCD_SetTextColor(Black);
		GLCD_DisplayString(4, 0, __FI_Big, "  Photo Gallery     ");
		GLCD_SetTextColor(Magenta);
		GLCD_DisplayString(5, 0, __FI_Big, "  MP3 Player    <-  ");
		GLCD_SetTextColor(Black);
		GLCD_DisplayString(6, 0, __FI_Big, "  Games             ");
	} else {
		GLCD_SetBackColor(White);
		GLCD_SetTextColor(Black);
		GLCD_DisplayString(4, 0, __FI_Big, "  Photo Gallery     ");
		GLCD_DisplayString(5, 0, __FI_Big, "  MP3 Player        ");
		GLCD_SetTextColor(Magenta);
		GLCD_DisplayString(6, 0, __FI_Big, "  Games         <-  ");
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Photo gallery ---------------------------------------------- */
void photoGallery (void) {	
	loopExit = 1;
	goBack = 0;
	select = 1; 														// Track image index
	
	GLCD_Clear(Purple);											// Clear graphical LCD display
	GLCD_SetBackColor(Purple);
	GLCD_SetTextColor(White);
	GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
	GLCD_DisplayString(26, 0, __FI_Small, "             UP to go to previous image              ");
	GLCD_DisplayString(27, 0, __FI_Small, "              DOWN to go to next image               ");
	GLCD_DisplayString(28, 0, __FI_Small, "           LEFT to exit back to main menu            ");
	GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");
	
	while (loopExit){
		// delay(1000);
		joystick = get_button();

		if (select == 1){
			//GLCD_Bitmap(60, 0, SPHERE_WIDTH, SPHERE_HEIGHT, (unsigned char*)SPHERE_PIXEL_DATA);
			GLCD_Bitmap(60, 0, CHIIKAWA_WIDTH, CHIIKAWA_HEIGHT, (unsigned char*)CHIIKAWA_PIXEL_DATA);
		} else if (select == 2) {
			// GLCD_Bitmap(60, 0, RUBIXCUBE_WIDTH, RUBIXCUBE_HEIGHT, (unsigned char*)RUBIXCUBE_PIXEL_DATA);
			GLCD_Bitmap(60, 0, HACHIIWARE_WIDTH, HACHIIWARE_HEIGHT, (unsigned char*)HACHIIWARE_PIXEL_DATA);
		} else {
			// GLCD_Bitmap(60, 0, CANADADRY_WIDTH, CANADADRY_HEIGHT, (unsigned char*)CANADADRY_PIXEL_DATA);
			GLCD_Bitmap(60, 0, USAGI_WIDTH, USAGI_HEIGHT, (unsigned char*)USAGI_PIXEL_DATA);
		}
		
		switch (joystick) {
			case KBD_UP :
				// Go to previous index
				if (select < 3){
					select++;
				} else if (select == 3) {
					select = 1;
				}
				break;
			case KBD_DOWN :
				// Go to next index
				if (select > 1){
					select--;
				} else if (select == 1) {
					select = 3;
				}
				break;
			case KBD_LEFT :
				// Clear LCD, exit loop, exit function, and go back to main
				GLCD_Clear(White);
				loopExit = 0;
				break;
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ----------------------------------------------- MP3 player ------------------------------------------------ */
void MP3player (void) {
	GLCD_Clear(White);											// Clear graphical LCD display
	GLCD_SetBackColor(Purple);
	GLCD_SetTextColor(White);
	GLCD_DisplayString(27, 0, __FI_Small, "                                                     ");
	GLCD_DisplayString(28, 0, __FI_Small, "           LEFT to exit back to main menu            ");
	GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");
	
	audioMain();
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------ Game menu, pong, and tic tac toe ------------------------------------- */
void gameMenu (void) {
	select = 1; 														// Track joystick
	loopExit = 1;
	
	GLCD_Clear(White);											// Clear graphical LCD display
		
	while (loopExit) {
		// delay(1000);
		joystick = get_button();
		
		GLCD_SetBackColor(Purple);
		GLCD_SetTextColor(White);
		GLCD_DisplayString(0, 0, __FI_Big, "                    ");
		GLCD_DisplayString(1, 0, __FI_Big, "     Game Menu      ");
		GLCD_DisplayString(2, 0, __FI_Big, "                    ");
		GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
		GLCD_DisplayString(26, 0, __FI_Small, "      Browse options with joystick: UP and DOWN      ");
		GLCD_DisplayString(27, 0, __FI_Small, "                   PUSH to select                    ");
		GLCD_DisplayString(28, 0, __FI_Small, "           LEFT to exit back to main menu            ");
		GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");
		
		if (select == 1){
			GLCD_SetBackColor(White);
			GLCD_SetTextColor(Black);
			GLCD_DisplayString(4, 0, __FI_Big, " Single player:     ");
			GLCD_SetTextColor(Magenta);
			GLCD_DisplayString(5, 0, __FI_Big, "  Pong          <-  ");
			GLCD_SetTextColor(Black);
			GLCD_DisplayString(6, 0, __FI_Big, " Multiplayer:       ");
			GLCD_DisplayString(7, 0, __FI_Big, "  Tic tac toe       ");
		} else {
			GLCD_SetBackColor(White);
			GLCD_SetTextColor(Black);
			GLCD_DisplayString(4, 0, __FI_Big, " Single player:     ");
			GLCD_DisplayString(5, 0, __FI_Big, "  Pong              ");
			GLCD_DisplayString(6, 0, __FI_Big, " Multiplayer:       ");
			GLCD_SetTextColor(Magenta);
			GLCD_DisplayString(7, 0, __FI_Big, "  Tic tac toe   <-  ");
		}
		
		// Read joystick value to see what user selects
		switch (joystick){
			case KBD_DOWN :
				// Go down menu options
				if (select < 2){
					select++;
				}
				break;
			case KBD_UP :
				// Go up menu options
				if (select > 1){
					select--;
				}
				break;
			case KBD_SELECT :
				if (select == 1) {
					// Run pong
					pongMain();
				} else {
					// Run tic tac toe
					TicTacToe();
				}
				break;
			case KBD_LEFT :
				// Clear LCD, exit loop, exit function, and go back to main
				GLCD_Clear(White);
				loopExit = 0;
				break;
			}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */
