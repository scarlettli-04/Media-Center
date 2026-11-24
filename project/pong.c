#define osObjectsPublic                     // define objects in main module
// #include "osObjects.h"                      // RTOS object definitions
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

int SPEED = 6;

// Positive: move right or down
// Negative: move left or up
volatile int dx = 6;
volatile int dy = 6;

volatile int ball_x = 160;		// Track ball movement in x direction: initial position in the middle of board
volatile int ball_y = 100;		// Track ball movement in y direction: initial position in the middle of board
volatile int prev_ball_x = 160;	// Track previous ball direction
volatile int prev_ball_y = 100;	// Track previous ball direction

volatile int p1_y = 100;		// Track player 1 movement based on joystick: initial position in the middle of board
volatile int p2_y = 100;		// Track player 2 movement (auto controlled based on balls movement): initial position in the middle of board

volatile int erase_y1 = 0;		// Track y placement to erase paddle/ball position when movement occurs
volatile int erase_y2 = 0;		// Track y placement to erase paddle/ball position when movement occurs
volatile int erase_x1 = 0;		// Track x placement to erase ball position when movement occurs
volatile int erase_x2 = 0;		// Track x placement to erase ball position when movement 

volatile int gate = 0; 			// Track if ball enters gate

// Track scores
volatile int p1;
volatile int p2;
char score[20] = "Player 1: 0 | Player 2: 0";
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


/* ----------------------------------------------- Draw paddle ----------------------------------------------- */
void drawPaddle (int player, int position) {
	// Draw paddle
	for (y = player - PADDLE_H ; y < player + PADDLE_H ; y++) {
		for (x = position ; x < position + PADDLE_W ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Erase paddle ----------------------------------------------- */
void erasePaddleTop (int side) {
	// Erase previous top placement (if joystick is moved down) ex. 0 -> 10
	GLCD_SetTextColor(Green);
	for (y = erase_y1 ; y <= erase_y2 ; y++) {
		for (x = side ; x <= side + PADDLE_W ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}

void erasePaddleBottom (int side) {
	// Erase previous top placement (if joystick is moved up) ex. 10 -> 0
	GLCD_SetTextColor(Green);
	for (y = erase_y1 ; y >= erase_y2 ; y--) {
		for (x = side ; x <= side + PADDLE_W ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Draw ball ------------------------------------------------ */
void drawBall (void) {
	for (y = ball_y - BALL_SIZE ; y <= ball_y + BALL_SIZE ; y++) {
		for (x = ball_x - BALL_SIZE ; x <= ball_x + BALL_SIZE ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Erase ball ----------------------------------------------- */
void eraseBallTop (void) {
	// Erase previous top placement ex. 0 -> 10
	GLCD_SetTextColor(Green);
	for (y = erase_y1 ; y <= erase_y2 ; y++) {
		for (x = ball_x - BALL_SIZE ; x <= ball_x + BALL_SIZE ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}

void eraseBallBottom (void) {
	// Erase previous bottom placement ex. 10 -> 0
	GLCD_SetTextColor(Green);
	for (y = erase_y1 ; y >= erase_y2 ; y--) {
		for (x = ball_x - BALL_SIZE ; x <= ball_x + BALL_SIZE ; x++) {
			GLCD_PutPixel(x, y);
		}
	}
}

void eraseBallLeft (void) {
	// Erase previous left placement ex. 0 -> 10
	GLCD_SetTextColor(Green);
	for (x = erase_x1 ; x <= erase_x2 ; x++) {
		for (y = ball_y - BALL_SIZE ; y <= ball_y + BALL_SIZE ; y++) {
			GLCD_PutPixel(x, y);
		}
	}
}

void eraseBallRight (void) {
	// Erase previous right placement ex. 10 -> 0
	GLCD_SetTextColor(Green);
	for (x = erase_x1 ; x >= erase_x2 ; x--) {
		for (y = ball_y - BALL_SIZE ; y <= ball_y + BALL_SIZE ; y++) {
			GLCD_PutPixel(x, y);
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* -------------------------------------------- Player 1 movement -------------------------------------------- */
void player1 (int KBDval) {
	// Move paddle up
	if ((KBDval == KBD_UP) && ((p1_y - PADDLE_H - SPEED) >= TOP_WALL_y2)) {
		erase_y1 = p1_y + PADDLE_H; 		// Bottom of paddle
		p1_y = p1_y - SPEED;
		erase_y2 = p1_y + PADDLE_H;			// Updated bottom of paddle
		erasePaddleBottom(P1_X);
	}
	// Move paddle down
	if ((KBDval == KBD_DOWN) && ((p1_y + PADDLE_H + SPEED) <= BOTTOM_WALL_y1)) {
		erase_y1 = p1_y - PADDLE_H; 		// Top of paddle
		p1_y = p1_y + SPEED;
		erase_y2 = p1_y - PADDLE_H;			// Updated top of paddle
		erasePaddleTop(P1_X);
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* -------------------------------------------- Player 2 movement -------------------------------------------- */
void player2 (void) {
	// Note: movement is based on the balls movement up or down
	// Move paddle up
	if ((dy == -SPEED) && ((p2_y - PADDLE_H - SPEED) >= TOP_WALL_y2)) {
		erase_y1 = p2_y + PADDLE_H; 		// Bottom of paddle
		p2_y = p2_y - SPEED;
		erase_y2 = p2_y + PADDLE_H;			// Updated bottom of paddle
		erasePaddleBottom(P2_X);
	}
	// Move paddle down
	if ((dy == SPEED) && ((p2_y + PADDLE_H + SPEED) <= BOTTOM_WALL_y1)) {
		erase_y1 = p2_y - PADDLE_H; 		// Top of paddle
		p2_y = p2_y + SPEED;
		erase_y2 = p2_y - PADDLE_H;			// Updated top of paddle
		erasePaddleTop(P2_X);
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------- Reset ball and paddle positions ------------------------------------- */
void resetGame (void) {
	sprintf(score, "Player 1: %d | Player 2: %d", p1, p2); 		// Format text for print out

	GLCD_Clear(Green);											// Background colour
	GLCD_SetBackColor(Black);
	GLCD_SetTextColor(White);
	GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
	// Note: Score will go on this line (52 columns)
	GLCD_DisplayString(26,  14, __FI_Small,  (unsigned char *)score); 	// Display score
	GLCD_DisplayString(27, 0, __FI_Small, "             Control paddle: UP and DOWN             ");
	GLCD_DisplayString(28, 0, __FI_Small, "          LEFT to go back to game selection          ");
	GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");
	
	ball_x = 160;	// Reset ball position in x direction
	ball_y = 100;	// Reset ball position in y direction
	p1_y = 100;		// Reset player 1 position
	p2_y = 100;		// Reset player 2 position
	dx = SPEED;		// Reset ball movement in x direction
	dy = SPEED;		// Reset ball movement in y direction

	gate = 0;		// Reset gate detection
	
	drawBorder();
	
	GLCD_SetTextColor(Yellow);
	drawBall();
	
	GLCD_SetTextColor(Blue);
	drawPaddle(p1_y, P1_X);
	GLCD_SetTextColor(Magenta);
	drawPaddle(p2_y, P2_X);
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ----------------------------------------- Ball collision/movement ----------------------------------------- */
void ballMovement (void) {
	prev_ball_x = ball_x;								// Track previous ball position in x direction
	prev_ball_y = ball_y;								// Track previous ball position in y direction

	ball_x = ball_x + dx;								// Update ball movement in x direction
	ball_y = ball_y + dy;								// Update ball movement in y direction

	if (dx == SPEED) {
		// Ball is moving right, need to erase difference on the left from prev to next position
		erase_x1 = prev_ball_x - BALL_SIZE;
		erase_x2 = ball_x - BALL_SIZE;
		eraseBallLeft();
	} else if (dx == -SPEED) {
		// Ball is moving left, need to erase difference on the right from prev to next position
		erase_x1 = prev_ball_x + BALL_SIZE;
		erase_x2 = ball_x + BALL_SIZE;
		eraseBallRight();
	}

	if (dy == SPEED) {
		// Ball is moving down, need to erase difference at the top from prev to next position
		erase_y1 = prev_ball_y - BALL_SIZE;
		erase_y2 = ball_y - BALL_SIZE;
		eraseBallTop();
	} else if (dy == -SPEED) {
		// Ball is moving up, need to erase difference at the bottom from prev to next position
		erase_y1 = prev_ball_y + BALL_SIZE;
		erase_y2 = ball_y + BALL_SIZE;
		eraseBallBottom();
	}

	if (ball_y - BALL_SIZE - SPEED <= TOP_WALL_y2) {
		// Ball collision with top wall
		dy = SPEED;
	} else if (ball_y + BALL_SIZE + SPEED >= BOTTOM_WALL_y1) {
		// Ball collision with bottom wall
		dy = -SPEED;
	}
	// Check if ball goes through gate
	/* 
	TO DO: Gate detection does not work
	*/
	/* if ((ball_y - BALL_SIZE >= TOP_GATE) && (ball_y + BALL_SIZE <= BOTTOM_GATE)) {
		if (ball_x - BALL_SIZE <= LEFT_WALL_x2) {
			p1++;
			gate = 1;
			resetGame();
			return;
		} else if (ball_x + BALL_SIZE >= RIGHT_WALL_x1) {
			p2++;
			gate = 1;
			resetGame();
			return;
		}
	} else {
		gate = 0;
	}
	// If ball does not go through gate, it collides with wall
	if (gate == 0) {
		if (ball_x - BALL_SIZE - SPEED <= LEFT_WALL_x2) {
			// Left wall collision
			dx = SPEED;
		} else if (ball_x + BALL_SIZE + SPEED >= RIGHT_WALL_x1) {
			// Right wall collision
			dx = -SPEED;
		}
	} */

	// Check left and right wall collisions
	if (ball_x - BALL_SIZE - SPEED <= LEFT_WALL_x2) {
		// Check if ball goes through gate on left wall
		if ((ball_y - BALL_SIZE >= TOP_GATE) && (ball_y + BALL_SIZE <= BOTTOM_GATE)) {
			p1++;
			resetGame();
			return;
		}
		dx = SPEED;		// Change ball direction to right if it collides with left wall
	}
	else if (ball_x + BALL_SIZE + SPEED >= RIGHT_WALL_x1) {
		// Check if ball goes through gate on right wall
		if ((ball_y - BALL_SIZE >= TOP_GATE) && (ball_y + BALL_SIZE <= BOTTOM_GATE)) {
			p2++;
			resetGame();
			return;
		}
		dx = -SPEED;	// Change ball direction to left if it collides with right wall
	}
	// Left paddle collision
	if ((ball_x - BALL_SIZE <= P1_X + PADDLE_W) && (ball_x + BALL_SIZE >= P1_X) && (ball_y + BALL_SIZE >= p1_y - PADDLE_H) && (ball_y - BALL_SIZE <= p1_y + PADDLE_H)) {
		if (ball_x >= P1_X + PADDLE_W) {
			dx = SPEED; 	// Front of paddle hit
		} else {
			dx = -SPEED; 	// Back of paddle hit
		}
		if (ball_y < p1_y - PADDLE_H) {
			dy = -SPEED; 	// Top paddle hit
		} else if (ball_y > p1_y + PADDLE_H) {
			dy = SPEED;		// Bottom paddle hit
		}
	}
	// Right paddle collision
	if ((ball_x - BALL_SIZE <= P2_X + PADDLE_W) && (ball_x + BALL_SIZE >= P2_X) && (ball_y + BALL_SIZE >= p2_y - PADDLE_H) && (ball_y - BALL_SIZE <= p2_y + PADDLE_H)) {
		if (ball_x <= P2_X + PADDLE_W) {
			dx = -SPEED; 	// Front of paddle hit
		} else {
			dx = SPEED; 	// Back of paddle hit
		}
		if (ball_y < p2_y - PADDLE_H) {
			dy = -SPEED; 	// Top paddle hit
		} else if (ball_y > p2_y + PADDLE_H) {
			dy = SPEED;		// Bottom paddle hit
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Main function ---------------------------------------------- */
void pongMain (void) {
	GLCD_Clear(Green);											// Background colour
	GLCD_SetBackColor(Black);
	GLCD_SetTextColor(White);
	GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
	GLCD_DisplayString(26, 0, __FI_Small, "              Player 1: 0 | Player 2: 0              ");		// Note: Score will go on this line
	GLCD_DisplayString(27, 0, __FI_Small, "             Control paddle: UP and DOWN             ");
	GLCD_DisplayString(28, 0, __FI_Small, "          LEFT to go back to game selection          ");
	GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");
	
	p1 = 0;
	p2 = 0;
	
	drawBorder();
	
	GLCD_SetTextColor(Yellow);
	drawBall();
	
	while(1){
		KBDval = get_button();
		
		// GLCD_SetTextColor(Green);
		// drawBall();
		
		ballMovement();
		GLCD_SetTextColor(Yellow);
		drawBall();
		
		GLCD_SetTextColor(Blue);
		drawPaddle(p1_y, P1_X);
		player1(KBDval);
		GLCD_SetTextColor(Magenta);
		drawPaddle(p2_y, P2_X);
		player2();
		
		if (KBDval == KBD_LEFT) {
			break;
		}
	}
}
/* ----------------------------------------------------------------------------------------------------------- */