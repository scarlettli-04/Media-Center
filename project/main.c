#define osObjectsPublic                     // define objects in main module
#include "osObjects.h"                      // RTOS object definitions

#define __FI        1
#define __USE_LCD   0																/* Uncomment to use the LCD */

 
extern int Init_Thread (void);
 

/*
 * main: initialize and start the system
 */
int main (void) {
	osKernelInitialize ();                    // initialize CMSIS-RTOS
	Init_Thread ();
	osKernelStart ();                         // start thread execution 
	osDelay(osWaitForever);
}