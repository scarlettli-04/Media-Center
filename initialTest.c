#define osObjectsPublic
#include "osObjects.h"
#include "cmsis_os.h"							// CMSIS RTOS header file
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "LPC17xx.h"
#include "KBD.h"
#include "GLCD.h"
#include "LED.h"

#define __FI_Big			1
#define __FI_Small		0
#define __USE_LCD   	0						/* Uncomment to use the LCD */

// Bitband addresses to LEDs
#define ADDRESS(x) (*((volatile unsigned long *)(x)))
#define BitBand(x, y) ADDRESS(((unsigned long)(x) & 0xF0000000) | 0x02000000 |(((unsigned long)(x) & 0x000FFFFF) << 5) | ((y) << 2))
#define LED1 BitBand(&LPC_GPIO1->FIOPIN, 28)
#define LED2 BitBand(&LPC_GPIO1->FIOPIN, 29)
#define LED3 BitBand(&LPC_GPIO1->FIOPIN, 31)
#define LED4 BitBand(&LPC_GPIO2->FIOPIN, 2)
#define LED5 BitBand(&LPC_GPIO2->FIOPIN, 3)

/* -------------------------------------- Thread defintion and creation -------------------------------------- */
// Thread functions
void mainMenu (void const *argument);
void photoGalleryMenu (void const *argument);
void photoGallery (void const *argument);
void mp3Menu (void const *argument);
void mp3 (void const *argument);
void gameMenu (void const *argument);
void game1 (void const *argument);
void game2 (void const *argument);

// Thread object
osThreadId tid_mainMenu;
osThreadId tid_photoGalleryMenu;
osThreadId tid_photoGallery;
osThreadId tid_mp3Menu;
osThreadId tid_mp3;
osThreadId tid_gameMenu;
osThreadId tid_game1;
osThreadId tid_game2;

// Thread priority
osThreadDef (mainMenu, osPriorityNormal, 1, 0);
osThreadDef (photoGalleryMenu, osPriorityNormal, 1, 0);
osThreadDef (photoGallery, osPriorityNormal, 1, 0);
osThreadDef (mp3Menu, osPriorityNormal, 1, 0);
osThreadDef (mp3, osPriorityNormal, 1, 0);
osThreadDef (gameMenu, osPriorityNormal, 1, 0);
osThreadDef (game1, osPriorityNormal, 1, 0);
osThreadDef (game2, osPriorityNormal, 1, 0);

//Thread creation
int Init_Thread (void) {
	tid_mainMenu = osThreadCreate (osThread(mainMenu), NULL);
	tid_photoGalleryMenu = osThreadCreate (osThread(photoGalleryMenu), NULL);
	tid_photoGallery = osThreadCreate (osThread(photoGallery), NULL);
	tid_mp3Menu = osThreadCreate (osThread(mp3Menu), NULL);
	tid_mp3 = osThreadCreate (osThread(mp3), NULL);
	tid_gameMenu = osThreadCreate (osThread(gameMenu), NULL);
	tid_game1 = osThreadCreate (osThread(game1), NULL);
	tid_game2 = osThreadCreate (osThread(game2), NULL);
	if(!tid_mainMenu) return(-1);
	return(0);
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Variables ------------------------------------------------ */
uint32_t joystick;			// KBD value (i.e. joystick reading value)
int loopExit = 0;				// Variable to exit loop from switch case
int select = 1;					// Track which option selected for any (default hover on first option)

// Signal definitions for threads
#define signalMenu		    	0x01
#define signalGalleryMenu		0x02
#define signalGallery    		0x03
#define signalMp3Menu	  		0x04
#define signalMp3         	0x05
#define signalGameMenu	  	0x06
#define signalGame1        	0x07
#define signalGame2        	0x08
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Functions ------------------------------------------------ */
// Create delay
void delay (volatile unsigned int count) {
	while (count) {
		count--;
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Main menu ------------------------------------------------ */
/*	NOTE ON SMALL FONT USAGE:
		Every 3 rows for the small font is 1 row for the big font
		0: row 0-2
		1: row 3-5
		2: row 6-8
		3: row 9-11
		4: row 12-14
		5: row 15-17
		6: row 18-20
		7: row 21-23
		8: row 24-26
		9: row 27-29
*/
void mainMenu (void const *argument) {
	select = 1;
		#ifdef __USE_LCD
			GLCD_Clear(White);										// Clear graphical LCD display
			GLCD_SetBackColor(Purple);
			GLCD_SetTextColor(White);
			GLCD_DisplayString(0, 0, __FI_Big, "                    ");
			GLCD_DisplayString(1, 0, __FI_Big, "     Main Menu      ");
			GLCD_DisplayString(2, 0, __FI_Big, "                    ");
			GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
			GLCD_DisplayString(26, 0, __FI_Small, "      Browse options with joystick: UP and DOWN      ");
			GLCD_DisplayString(27, 0, __FI_Small, "                                                     ");
			GLCD_DisplayString(28, 0, __FI_Small, "                   PUSH TO SELECT                    ");
			GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");
		#endif
	for (;;) {
		if (select == 1){
			#ifdef __USE_LCD
				GLCD_SetBackColor(White);
				GLCD_SetTextColor(Magenta);
				GLCD_DisplayString(4, 0, __FI_Big, "  Photo Gallery <-  ");
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(5, 0, __FI_Big, "  MP3 Player        ");
				GLCD_DisplayString(6, 0, __FI_Big, "  Games             ");
			#endif
		} else if (select == 2) {
			#ifdef __USE_LCD
				GLCD_SetBackColor(White);
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(4, 0, __FI_Big, "  Photo Gallery     ");
				GLCD_SetTextColor(Magenta);
				GLCD_DisplayString(5, 0, __FI_Big, "  MP3 Player    <-  ");
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(6, 0, __FI_Big, "  Games             ");
			#endif
		} else {
			#ifdef __USE_LCD
				GLCD_SetBackColor(White);
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(4, 0, __FI_Big, "  Photo Gallery     ");
				GLCD_DisplayString(5, 0, __FI_Big, "  MP3 Player        ");
				GLCD_SetTextColor(Magenta);
				GLCD_DisplayString(6, 0, __FI_Big, "  Games         <-  ");
			#endif
		}
		
		joystick = get_button();									// Call function to get KBD value (i.e. joystick reading value) and store in variable
		
		// Read joystick value to see what user selects
		switch (joystick){
			case KBD_DOWN :
				// Go down menu options
				if (select < 3){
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
				// Select memu option --> signal specified option/thread to run
				if (select == 1) {
					osSignalSet(tid_photoGalleryMenu, signalGalleryMenu);
				} else if (select == 2) {
					osSignalSet(tid_mp3Menu, signalMp3Menu);
				} else {
					osSignalSet(tid_gameMenu, signalGameMenu);
				}
				break;
		}
		
		// osSignalWait(signalMenu, osWaitForever);					// Suspend main menu until it is signaled to run again
	}
}
/* ----------------------------------------------------------------------------------------------------------- */



/* ---------------------------------------------- Photo Gallery ---------------------------------------------- */
void photoGalleryMenu (void const *argument) {
	for (;;) {
		osSignalWait(signalGalleryMenu, osWaitForever);				// Photo gallery menu waits until it is signaled to run
		delay(15000000);
		// osSignalWait(signalGalleryMenu, osWaitForever);				// Suspend photo gallery menu until it is signaled to run again
	}
}


void photoGallery (void const *argument) {
	for (;;) {
		osSignalWait(signalGallery, osWaitForever);					// Photo gallery waits until it is signaled to run
		delay(15000000);
		// osSignalWait(signalGallery, osWaitForever);					// Suspend photo gallery until it is signaled to run again
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ MP3 Player ----------------------------------------------- */
void mp3Menu (void const *argument) {
	for(;;){
		osSignalWait(signalMp3Menu, osWaitForever);					// MP3 player waits until it is signaled to run
		delay(15000000);
		// osSignalWait(signalMp3Menu, osWaitForever);					// Suspend mp3 player menu until it is signaled to run again
	}
}
		
		
void mp3 (void const *argument) {
	for(;;){
		osSignalWait(signalMp3, osWaitForever);						// MP3 player waits until it is signaled to run
		delay(15000000);
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* -------------------------------------------------- Game --------------------------------------------------- */
void gameMenu (void const *argument) {
	for(;;){
		osSignalWait(signalGameMenu, osWaitForever);				// Game waits until it is signaled to run
		delay(15000000);
		// osSignalWait(signalGameMenu, osWaitForever);				// Suspend game menu until it is signaled to run again
	}
}


void game1 (void const *argument) {
	for(;;){
		osSignalWait(signalGame1, osWaitForever);					// Game waits until it is signaled to run
    delay(15000000);
	}
}


void game2 (void const *argument) {
	for(;;){
		osSignalWait(signalGame2, osWaitForever);					// Game waits until it is signaled to run
    delay(15000000);
	}
}
/* ----------------------------------------------------------------------------------------------------------- */
