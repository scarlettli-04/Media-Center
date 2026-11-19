#define osObjectsPublic
#include "osObjects.h"
#include "cmsis_os.h"							// CMSIS RTOS header file
#include "RTE_Components.h"				// Component selection
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "LPC17xx.h"
#include "KBD.h"
#include "GLCD.h"
#include "LED.h"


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

