#define osObjectsPublic
#include "osObjects.h"
#include "cmsis_os.h"							// CMSIS RTOS header file
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "LPC17xx.h"
#include "Board_ADC.h" 
#include "KBD.h"
#include "GLCD.h"
#include "LED.h"
#include "games.h"
// Images for photo gallery
#include "sphere.c"
#include "rubixcube.c"
#include "canadadry.c"

#define __FI        1
#define __USE_LCD   0							/* Uncomment to use the LCD */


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
	if(!tid_Thread) return(-1);
	return(0);
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Variables ------------------------------------------------ */
uint32_t joystick;			// KBD value (i.e. joystick reading value)
int loopExit = 0			// Variable to exit loop from switch case
int select = 1;				// Track which option selected for any (default hover on first option)

// Signal definitions for threads
#define signalMenu		    0x01
#define signalGalleryMenu	0x02
#define signalGallery    	0x03
#define signalMp3yMenu	  	0x04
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


/* ------------------------------------------------ Main Menu ------------------------------------------------ */
void mainMenu (void const *argument) {
	for (;;) {
		select = 1;
		
		#define __USE_LCD
			GLCD_Init();											// Initialize graphical LCD (if enabled)
			GLCD_Clear(White);										// Clear graphical LCD display
			GLCD_SetBackColor(Blue);
			GLCD_SetTextColor(Yellow);
			GLCD_DisplayString(0, 0, __FI, "    Media Center    ");
			GLCD_SetTextColor(White);
			GLCD_DisplayString(1, 0, __FI, "     Main Menu      ");
			GLCD_SetBackColor(White);
		#endif
		
		if (select = 1){
			#define __USE_LCD
				GLCD_SetTextColor(Red);
				GLCD_DisplayString(4, 0, __FI, " Photo Gallery");
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(6, 0, __FI, " MP3 Player");
				GLCD_DisplayString(8, 0, __FI, " Pong");
			#endif
		} else if (select = 2) {
			#define __USE_LCD
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(4, 0, __FI, " Photo Gallery");
				GLCD_SetTextColor(Red);
				GLCD_DisplayString(6, 0, __FI, " MP3 Player");
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(8, 0, __FI, " Pong");
			#endif
		} else {
			#define __USE_LCD
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(4, 0, __FI, " Photo Gallery");
				GLCD_DisplayString(6, 0, __FI, " MP3 Player");
				GLCD_SetTextColor(Red);
				GLCD_DisplayString(8, 0, __FI, " Pong");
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
				if (select = 1) {
					osSignalSet(tid_photoGalleryMenu, signalGalleryMenu);
				} else if (select = 2) {
					osSignalSet(tid_mp3Menu, signalMp3Menu);
				} else {
					osSignalSet(tid_gameMenu, signalGameMenu);
				}
				break;
		}
		
		osSignalWait(signalMenu, osWaitForever);					// Suspend main menu until it is signaled to run again
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Photo Gallery ---------------------------------------------- */
void photoGalleryMenu (void const *argument) {
	for (;;) {
		osSignalWait(signalGalleryMenu, osWaitForever);				// Photo gallery menu waits until it is signaled to run
		select = 1;
		loopExit = 0;
		joystick = get_button();									// Call function to get KBD value (i.e. joystick reading value) and store in variable
		
		// Instruction menu 
		#define __USE_LCD
			GLCD_Clear(White);										// Clear graphical LCD display
			GLCD_SetBackColor(Blue);
			GLCD_SetTextColor(Yellow);
			GLCD_DisplayString(0, 0, __FI, "   Photo Gallery    ");
			GLCD_SetBackColor(White);
			GLCD_SetTextColor(Black);
			GLCD_DisplayString(4, 0, __FI, " UP   : Previous");
			GLCD_DisplayString(5, 0, __FI, " DOWN : Next");
			GLCD_DisplayString(6, 0, __FI, " LEFT : Main menu");
			GLCD_SetTextColor(Red);
			GLCD_DisplayString(8, 0, __FI, "         OK         ");
		#endif
		
		if (joystick == KBD_SELECT){
			while (!loopExit) {
				#define __USE_LCD
					GLCD_Clear(White);										// Clear graphical LCD display
					GLCD_SetBackColor(Blue);
					GLCD_SetTextColor(Yellow);
					GLCD_DisplayString(0, 0, __FI, "   Photo Gallery    ");
					GLCD_SetBackColor(White);
				#endif
				
				if (select = 1){
					#define __USE_LCD
						GLCD_SetTextColor(Red);
						GLCD_DisplayString(4, 0, __FI, " sphere.c");
						GLCD_SetTextColor(Black);
						GLCD_DisplayString(6, 0, __FI, " rubixcube.c");
						GLCD_DisplayString(8, 0, __FI, " canadadry.c");
					#endif
				} else if (select = 2) {
					#define __USE_LCD
						GLCD_SetTextColor(Black);
						GLCD_DisplayString(4, 0, __FI, " sphere.c");
						GLCD_SetTextColor(Red);
						GLCD_DisplayString(6, 0, __FI, " rubixcube.c");
						GLCD_SetTextColor(Black);
						GLCD_DisplayString(8, 0, __FI, " canadadry.c");
					#endif
				} else {
					#define __USE_LCD
						GLCD_SetTextColor(Black);
						GLCD_DisplayString(4, 0, __FI, " sphere.c");
						GLCD_DisplayString(6, 0, __FI, " rubixcube.c");
						GLCD_SetTextColor(Red);
						GLCD_DisplayString(8, 0, __FI, " canadadry.c");
					#endif
				}
				
				joystick = get_button();							// Call function to get KBD value (i.e. joystick reading value) and store in variable
				
				switch (joystick) {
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
						// Select memu option --> signal photo gallery to run with specified image
						osSignalSet(tid_photoGallery, signalGallery);
						loopExit = 1;
						break;
					case KBD_LEFT :
						// Go back to main menu
						osSignalSet(tid_mainMenu, signalMenu);
						loopExit = 1;
						break;
				}
			}
		}
		
		osSignalWait(signalGalleryMenu, osWaitForever);				// Suspend photo gallery menu until it is signaled to run again
	}
}


void photoGallery (void const *argument) {
	for (;;) {
		osSignalWait(signalGallery, osWaitForever);					// Photo gallery waits until it is signaled to run
		loopExit = 0;
		
		while (!loopExit) {
			// Display images
			if (select == 1) {
				GLCD_Clear(White);									// Clear graphical LCD display
				GLCD_Bitmap(0, 0, SPHERE_WIDTH, SPHERE_HEIGHT, (unsigned char*)SPHERE_PIXEL_DATA);
			} else if (select == 2) {
				GLCD_Clear(White);									// Clear graphical LCD display
				GLCD_Bitmap(0, 0, RUBIXCUBE_WIDTH, RUBIXCUBE_HEIGHT, (unsigned char*)RUBIXCUBE_PIXEL_DATA);
			} else {
				GLCD_Clear(White);									// Clear graphical LCD display
				GLCD_Bitmap(0, 0, CANADADRY_WIDTH, CANADADRY_HEIGHT, (unsigned char*)CANADADRY_PIXEL_DATA);
			}

			joystick = get_button();								// Call function to get KBD value (i.e. joystick reading value) and store in variable
			
			switch (joystick) {
				case KBD_DOWN :
					// Go to next image
					if (select < 3){
						select++;
					}
					break;
				case KBD_UP :
					// Go to previous image
					if (select > 1){
						select--;
					}
					break;
				case KBD_LEFT :
					// Go back to photo gallery menu
					osSignalSet(tid_photoGalleryMenu, signalGalleryMenu);
					loopExit = 1;
					break;
			}
		}
		
		osSignalWait(signalGallery, osWaitForever);					// Suspend photo gallery until it is signaled to run again
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ MP3 Player ----------------------------------------------- */
void mp3Menu (void const *argument) {
	for(;;){
		osSignalWait(signalMp3Menu, osWaitForever);					// MP3 player waits until it is signaled to run
		joystick = get_button();									// Call function to get KBD value (i.e. joystick reading value) and store in variable
		
		// Instruction menu 
		#define __USE_LCD
			GLCD_Clear(White);										// Clear graphical LCD display
			GLCD_SetBackColor(Blue);
			GLCD_SetTextColor(Yellow);
			GLCD_DisplayString(0, 0, __FI, "   Photo Gallery    ");
			GLCD_SetBackColor(White);
			GLCD_SetTextColor(Black);
			GLCD_DisplayString(2, 0, __FI, " UP   : Previous");
			GLCD_DisplayString(3, 0, __FI, " DOWN : Next");
			GLCD_DisplayString(4, 0, __FI, " LEFT : Main menu");
			GLCD_DisplayString(5, 0, __FI, " CW   : Volume up");
			GLCD_DisplayString(6, 0, __FI, " CCW  : Volume down");
			GLCD_SetTextColor(Red);
			GLCD_DisplayString(8, 0, __FI, "         OK         ");
		#endif
		
		if (joystick == KBD_SELECT){
			osSignalSet(tid_mp3, signalMp3);
		}
		
		osSignalWait(signalMp3Menu, osWaitForever);					// Suspend mp3 player menu until it is signaled to run again
	}
}
		
		
void mp3 (void const *argument) {
	for(;;){
		osSignalWait(signalMp3, osWaitForever);						// MP3 player waits until it is signaled to run
		select = 1;
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ----------------------------------------------- Game: Pong ------------------------------------------------ */
void gameMenu (void const *argument) {
	for(;;){
		osSignalWait(signalGameMenu, osWaitForever);				// Game waits until it is signaled to run
		select = 1;

		// Instruction menu 
		#define __USE_LCD
			GLCD_Clear(White);										// Clear graphical LCD display
			GLCD_SetBackColor(Blue);
			GLCD_SetTextColor(Yellow);
			GLCD_DisplayString(0, 0, __FI, "     Game Menu      ");
			GLCD_SetBackColor(White);
			GLCD_SetTextColor(Black);
			GLCD_DisplayString(4, 0, __FI, " Pong");
			GLCD_DisplayString(6, 0, __FI, " UNDECIDED");
			GLCD_SetBackColor(White);
		#endif

		if (select = 1){
			#define __USE_LCD
				GLCD_SetTextColor(Red);
				GLCD_DisplayString(4, 0, __FI, " Pong");
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(6, 0, __FI, " UNDECIDED");
			#endif
		} else {
			#define __USE_LCD
				GLCD_SetTextColor(Black);
				GLCD_DisplayString(4, 0, __FI, " Pong");
				GLCD_SetTextColor(Red);
				GLCD_DisplayString(6, 0, __FI, " UNDECIDED");
			#endif
		}
		
		joystick = get_button();									// Call function to get KBD value (i.e. joystick reading value) and store in variable
		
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
				// Select memu option --> signal specified game to run
				if (select = 1) {
					osSignalSet(tid_game1, signalGame1);
				} else {
					osSignalSet(tid_game2, signalGame2);
				}
				loopExit = 1;
				break;
			case KBD_LEFT :
				// Go back to main menu
				osSignalSet(tid_mainMenu, signalMenu);
				loopExit = 1;
				break;
		}
		
		osSignalWait(signalGameMenu, osWaitForever);				// Suspend game menu until it is signaled to run again
	}
}


void game1 (void const *argument) {
	for(;;){
		osSignalWait(signalGame1, osWaitForever);					// Game waits until it is signaled to run
	}
}


void game2 (void const *argument) {
	for(;;){
		osSignalWait(signalGame2, osWaitForever);					// Game waits until it is signaled to run
	}
}
/* ----------------------------------------------------------------------------------------------------------- */
