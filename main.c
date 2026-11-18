#define osObjectsPublic                     // define objects in main module
#include "osObjects.h"                      // RTOS object definitions
#include "LPC17xx.h"
#include "Board_ADC.h" 
#include "KBD.h"
#include "GLCD.h"
#include "LED.h"
 
extern int Init_Thread (void);

/*
 * main: initialize and start the system
 */
int main (void) {
	osKernelInitialize ();      // initialize CMSIS-RTOS
 Init_Thread ();
 osKernelStart ();           // start thread execution 
 ADC_Initialize();           // ADC Initialization
 KBD_Init();                 // KBD Initialization
 osDelay(osWaitForever);
}
