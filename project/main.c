#define osObjectsPublic                     // define objects in main module
// #include "osObjects.h"                      // RTOS object definitions

#include "GLCD.h"
// #include "LED.h"
#include "KBD.h"
#include "mediaCenter.h"

#define __FI_Big			1
#define __FI_Small			0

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

int main (void) {
	uint32_t joystick;														// KBD value (i.e. joystick reading value)
	int select = 1;																// Track which option selected for any (default hover on first option)
	
	KBD_Init();
	GLCD_Init();																	// Initialize graphical LCD
	
	/* --------------- Initialize LEDs --------------- */
	LPC_SC->PCONP     |= (1 << 15);								// enable power to GPIO & IOCON
	LPC_GPIO1->FIODIR |= 0xB0000000; 							// LEDs on PORT1 are output
	LPC_GPIO2->FIODIR |= 0x0000007C; 							// LEDs on PORT2 are output
	/* ----------------------------------------------- */
	
	
	GLCD_Clear(White);								// Clear graphical LCD display
	
	while (1) {
		// delay(1000);
		joystick = get_button();
		
		mainMenu(select);
		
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
				if (select == 1) {
					// Running photo gallery 
					photoGallery();
				} else if (select == 2) {
					// Running MP3 player
					MP3player();
				} else {
					// Run game selection menu
					gameMenu();
				}
				break;
		}
	}
}

