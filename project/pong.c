#define osObjectsPublic                     // define objects in main module
#include "osObjects.h"                      // RTOS object definitions
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "GLCD.h"
// #include "LED.h"
#include "KBD.h"
#include "mediaCenter.h"

#define __FI_Big			1
#define __FI_Small		0

int KBDval;
int x, y;

/* ---------------------------------------------- Game constants --------------------------------------------- */
// Dynamic elements
int BALL_SIZE = 2;		// HALF ball size
int PADDLE_H = 30;		// HALF paddle height
int PADDLE_W = 10;		// Paddle width
int P1_X = 30;				// left edge of paddle 1
int P2_X = 290; 			// left edge of paddle 2

// Border dimensions: Top and bottom wall length
int WALL_LENGTH_x1 = 10;
int WALL_LENGTH_x2 = 310;
// Border dimensions: Top and bottom wall width
int TOP_WALL_y1	= 10;
int TOP_WALL_y2	= 20;
int BOTTOM_WALL_y1 = 180;
int BOTTOM_WALL_y2 = 190;
// Border dimensions: Right and left wall length
int WALL_LENGTH_y1 = 20;
int WALL_LENGTH_y2 = 180; 
// Border dimensions: Right and left wall width
int LEFT_WALL_x1 = 10;
int LEFT_WALL_x2 = 20;
int RIGHT_WALL_x1 = 300;
int RIGHT_WALL_x2 = 310;

// Gate dimensions
// *Must interrupt the left and right walls
int TOP_GATE = 60;
int BOTTOM_GATE = 140;

int SPEED = 2;
int PAUSE = 30;
volatile int pause_cnt;

// Positive: move right or down
// Negative: move left or up
volatile int dx = 2;
volatile int dy = 2;

volatile int ball_x = 160;	// Track ball movement in x direction: initial position in the middle of board
volatile int ball_y = 120;	// Track ball movement in y direction: initial position in the middle of board

volatile int p1_y = 120;		// Track player 1 movement based on joystick: initial position in the middle of board
volatile int p2_y = 120;		// Track player 2 movement (auto controlled based on balls movement): initial position in the middle of board
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Draw borders ----------------------------------------------- */
void drawBorder (void) {
	GLCD_SetTextColor(White);
	// Draw top wall
	for (x = WALL_LENGTH_x1 ; x <= WALL_LENGTH_x2 ; x++) {
		for (y = TOP_WALL_y1 ; y <= TOP_WALL_y2 ; y++) {
			GLCD_PutPixel(x, y);
		}
	}
	//Draw bottom wall
	for (x = WALL_LENGTH_x1 ; x <= WALL_LENGTH_x2 ; x++) {
		for (y = BOTTOM_WALL_y1 ; y <= BOTTOM_WALL_y2 ; y++) {
			GLCD_PutPixel(x, y);
		}
	}
	// Draw left wall (top)
	for (y = WALL_LENGTH_y1 ; y <= TOP_GATE ; y++) {
		for (x = LEFT_WALL_x1 ; x <= LEFT_WALL_x2 ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
	// Draw left wall (bottom)
	for (y = BOTTOM_GATE ; y <= WALL_LENGTH_y2 ; y++) {
		for (x = LEFT_WALL_x1 ; x <= LEFT_WALL_x2 ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
	// Draw right wall (top)
	for (y = WALL_LENGTH_y1 ; y <= TOP_GATE ; y++) {
		for (x = RIGHT_WALL_x1 ; x <= RIGHT_WALL_x2 ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
	// Draw right wall (bottom)
	for (y = BOTTOM_GATE ; y <= WALL_LENGTH_y2 ; y++) {
		for (x = RIGHT_WALL_x1 ; x <= RIGHT_WALL_x2 ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* -------------------------------------------- Draw middle line --------------------------------------------- */
void drawLine (void) {
	
}
/* ----------------------------------------------------------------------------------------------------------- */


void pongMain (void) {
	GLCD_Clear(Green);											// Background colour
	GLCD_SetBackColor(Black);
	GLCD_SetTextColor(White);
	GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
	GLCD_DisplayString(26, 0, __FI_Small, "                                                     ");		// Note: Score will go on this line
	GLCD_DisplayString(27, 0, __FI_Small, "             Control paddle: UP and DOWN             ");
	GLCD_DisplayString(28, 0, __FI_Small, "          LEFT to go back to game selection          ");
	GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");
	
	while(1){
		KBDval = get_button();

		void drawBorder();
		
		/* ------------------------------------------- Player 1 (left) ------------------------------------------- */
		// Move paddle up
		if ((KBDval == KBD_UP) && ((p1_y - PADDLE_H - SPEED) >= TOP_WALL_y2)) {
			p1_y = p1_y - SPEED;
		}
		// Move paddle down
		if ((KBDval == KBD_DOWN) && ((p1_y + PADDLE_H + SPEED) >= BOTTOM_WALL_y1)) {
			p1_y = p1_y + SPEED;
		}
		/* ------------------------------------------------------------------------------------------------------- */
		
		/* ------------------------------------------- Player 2 (right) ------------------------------------------ */
		// Note: movement is based on the balls movement up or down
		// Move paddle up
		if ((dx == -SPEED) && ((p1_y - PADDLE_H - SPEED) >= TOP_WALL_y2)) {
			p2_y = p2_y - SPEED;
		}
		// Move paddle down
		if ((dx == SPEED) && ((p1_y + PADDLE_H + SPEED) >= BOTTOM_WALL_y1)) {
			p1_y = p1_y + SPEED;
		}
		/* ------------------------------------------------------------------------------------------------------- */
		
		if (KBDval == KBD_LEFT) {
			GLCD_Clear(Black);
			GLCD_SetBackColor(Black);
			GLCD_SetTextColor(White);
			GLCD_DisplayString(4, 0, __FI_Big, "     GAME OVER      ");
			GLCD_Clear(White);
			break;
		}
	}
}
