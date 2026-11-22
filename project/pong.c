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

extern void delay (volatile unsigned int count);

int KBDval;
int x, y;

/* ---------------------------------------------- Game constants --------------------------------------------- */
// Dynamic elements
int BALL_SIZE = 5;		// HALF ball size
int PADDLE_H = 20;		// HALF paddle height
int PADDLE_W = 10;		// Paddle width
int P1_X = 30;				// left edge of paddle 1
int P2_X = 280; 			// left edge of paddle 2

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

// Positive: move right or down
// Negative: move left or up
volatile int dx = 2;
volatile int dy = 2;

volatile int ball_x = 160;	// Track ball movement in x direction: initial position in the middle of board
volatile int ball_y = 100;	// Track ball movement in y direction: initial position in the middle of board

volatile int p1_y = 100;		// Track player 1 movement based on joystick: initial position in the middle of board
volatile int p2_y = 100;		// Track player 2 movement (auto controlled based on balls movement): initial position in the middle of board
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
	GLCD_SetTextColor(Black);
	for (x = 159 ; x <= 161 ; x++) {
		for (y = 24 ; y <= 41 ; y++) {
			GLCD_PutPixel(x, y);
		}
		for (y = 58 ; y <= 75 ; y++) {
			GLCD_PutPixel(x, y);
		}
		for (y = 92 ; y <= 109 ; y++) {
			GLCD_PutPixel(x, y);
		}
		for (y = 126 ; y <= 143 ; y++) {
			GLCD_PutPixel(x, y);
		}
		for (y = 160 ; y <= 177 ; y++) {
			GLCD_PutPixel(x, y);
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Draw paddles ----------------------------------------------- */
void drawPaddle (void) {
	// Draw paddle 1
	GLCD_SetTextColor(Blue);
	for (y = p1_y - PADDLE_H ; y <= p1_y + PADDLE_H ; y++) {
		for (x = P1_X ; x <= P1_X + PADDLE_W ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
	// Draw paddle 2
	GLCD_SetTextColor(Magenta);
	for (y = p2_y - PADDLE_H ; y <= p2_y + PADDLE_H ; y++) {
		for (x = P2_X ; x <= P2_X + PADDLE_W ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Draw ball ------------------------------------------------ */
void drawBall (void) {
	GLCD_SetTextColor(Yellow);
	for (y = ball_y - BALL_SIZE ; y <= ball_y + BALL_SIZE ; y++) {
		for (x = ball_x - BALL_SIZE ; x <= ball_x + BALL_SIZE ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* -------------------------------------------- Player 1 movement -------------------------------------------- */
void player1 (int KBDval) {
	// Move paddle up
	if ((KBDval == KBD_UP) && ((p1_y - PADDLE_H - SPEED) >= TOP_WALL_y2)) {
		p1_y = p1_y - SPEED;
	}
	// Move paddle down
	if ((KBDval == KBD_DOWN) && ((p1_y + PADDLE_H + SPEED) <= BOTTOM_WALL_y1)) {
		p1_y = p1_y + SPEED;
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* -------------------------------------------- Player 2 movement -------------------------------------------- */
void player2 (void) {
	// Note: movement is based on the balls movement up or down
	// Move paddle up
	if ((dx == -SPEED) && ((p2_y - PADDLE_H - SPEED) >= TOP_WALL_y2)) {
		p2_y = p2_y - SPEED;
	}
	// Move paddle down
	if ((dx == SPEED) && ((p2_y + PADDLE_H + SPEED) <= BOTTOM_WALL_y1)) {
		p2_y = p2_y + SPEED;
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ----------------------------------------- Ball collision/movement ----------------------------------------- */
void ballMovement (void) {
	ball_x = ball_x + dx;	// Update ball movement in x direction
	ball_y = ball_y + dy;	// Update ball movement in y direction
	
	// Ball collision with top wall
	if (ball_y - BALL_SIZE <= TOP_WALL_y2) {
		dy = SPEED;
	}
	// Ball collision with bottom wall
	if (ball_y + BALL_SIZE >= BOTTOM_WALL_y1) {
		dy = -SPEED;
	}
	// Ball collision with left wall
	if (ball_x - BALL_SIZE <= LEFT_WALL_x2) {
		dx = SPEED;
	}
	// Ball collision with right wall
	if (ball_x + BALL_SIZE >= RIGHT_WALL_x1) {
		dx = -SPEED;
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* --------------------------------------------- Goal detection ---------------------------------------------- */
void goal (void) {
	// Ball collision with left wall
	if (ball_x - BALL_SIZE <= LEFT_WALL_x2) {
		dx = SPEED;
	}
	// Ball collision with right wall
	if (ball_x + BALL_SIZE >= RIGHT_WALL_x1) {
		dx = -SPEED;
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------- Reset ball and paddle positions ------------------------------------- */
void reset (void) {
	delay(5000);	// Pause before resetting
	ball_x = 160;	// Reset ball position in x direction
	ball_y = 100;	// Reset ball position in y direction
	p1_y = 100;		// Reset player 1 position
	p2_y = 100;		// Reset player 2 position
	dx = SPEED;		// Reset ball movement in x direction
	dy = SPEED;		// Reset ball movement in y direction
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Main function ---------------------------------------------- */
void pongMain (void) {
	GLCD_Clear(Green);											// Background colour
	GLCD_SetBackColor(Black);
	GLCD_SetTextColor(White);
	GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
	GLCD_DisplayString(26, 0, __FI_Small, "                                                     ");		// Note: Score will go on this line
	GLCD_DisplayString(27, 0, __FI_Small, "             Control paddle: UP and DOWN             ");
	GLCD_DisplayString(28, 0, __FI_Small, "          LEFT to go back to game selection          ");
	GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");

	drawBorder();
	drawLine();
	
	while(1){
		KBDval = get_button();

		drawPaddle();
		drawBall();
		player1(KBDval);
		player2();
		
		if (KBDval == KBD_LEFT) {
			break;
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */
