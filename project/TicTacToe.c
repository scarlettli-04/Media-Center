#define osObjectsPublic                     // define objects in main module
// #include "osObjects.h"                      // RTOS object definitions
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "GLCD.h"
#include "KBD.h"

// Images for symbols and cursor
#include "Cursor.c"
#include "Blank.c"
#include "X.c"
#include "O.c"

#define __FI_Big			1
#define __FI_Small		0

extern void delay(int);
extern void LEDwin (void);

int a, b;
char text[20];

/* ---------------------------------------------- Game constants --------------------------------------------- */
// Veritcal lines
int vLine_y1 = 11;
int vLine_y2 = 197;
int vLine1_x1 = 127;
int vLine1_x2 = 130;
int vLine2_x1 = 190;
int vLine2_x2 = 193;

// Horizontal lines
int hLine_x1 = 67;
int hLine_x2 = 253;
int hLine1_y1 = 71;
int hLine1_y2 = 74;
int hLine2_y1 = 134;
int hLine2_y2 = 137;

char board[3][3];     	// 3x3 array to store positions
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Draw board ----------------------------------------------- */
void drawBoard (void) {
    GLCD_SetTextColor(Black);
    // Draw vertical lines
    for (a = vLine1_x1; a <= vLine1_x2; a++) {
        for (b = vLine_y1; b <= vLine_y2; b++) {
            GLCD_PutPixel(a, b);
        }
    }
    for (a = vLine2_x1; a <= vLine2_x2; a++) {
        for (b = vLine_y1; b <= vLine_y2; b++) {
            GLCD_PutPixel(a, b);
        }
    }
    
    // Draw horizontal lines
    for (b = hLine1_y1; b <= hLine1_y2; b++) {
        for (a = hLine_x1; a <= hLine_x2; a++) {
            GLCD_PutPixel(a, b);
        }
    }
    for (b = hLine2_y1; b <= hLine2_y2; b++) {
        for (a = hLine_x1; a <= hLine_x2; a++) {
            GLCD_PutPixel(a, b);
        }
    }
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Draw position ---------------------------------------------- */
void drawPosition (int cursorCol, int cursorRow) {
    // Put cursor in the position on the board based on the current selection
    int xPos, yPos;

    xPos = 68 + (cursorCol * 63);
    yPos = 12 + (cursorRow * 63);

    GLCD_Bitmap(xPos, yPos, CURSOR_WIDTH, CURSOR_HEIGHT, (unsigned char*)CURSOR_PIXEL_DATA);
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------- Erase prev. position ------------------------------------------ */
void erasePosition (int prevCursorCol, int prevCursorRow) {
    int xPos, yPos;

    xPos = 68 + (prevCursorCol * 63);
    yPos = 12 + (prevCursorRow * 63);
		
	// Check if prev. position has X or O
	if (board[prevCursorRow][prevCursorCol] == 'X') {
		GLCD_Bitmap(xPos, yPos, X_WIDTH, X_HEIGHT, (unsigned char*)X_PIXEL_DATA);
	} else if (board[prevCursorRow][prevCursorCol] == 'O') {
		GLCD_Bitmap(xPos, yPos, O_WIDTH, O_HEIGHT, (unsigned char*)O_PIXEL_DATA);
	} else {
		GLCD_Bitmap(xPos, yPos, BLANK_WIDTH, BLANK_HEIGHT, (unsigned char*)BLANK_PIXEL_DATA);
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ----------------------------------------------- Draw symbol ----------------------------------------------- */
void drawSymbol (int cursorCol, int cursorRow, char symbol) {
    // Draw the symbol (X or O) at the current position
    int xPos, yPos;

	xPos = 68 + (cursorCol * 63);
	yPos = 12 + (cursorRow * 63);
	
	if (symbol == 'X') {
		GLCD_Bitmap(xPos, yPos, X_WIDTH, X_HEIGHT, (unsigned char*)X_PIXEL_DATA);
	} else {
		GLCD_Bitmap(xPos, yPos, O_WIDTH, O_HEIGHT, (unsigned char*)O_PIXEL_DATA);
	}
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Check for win ---------------------------------------------- */
int checkWin (char currentPlayer) {
    // Check rows, columns, and diagonals for a win condition
    for (a = 0; a < 3; a++) {
        // Check rows
        if (board[a][0] == currentPlayer && board[a][1] == currentPlayer && board[a][2] == currentPlayer) {
            return 1;
        }
        // Check columns
        if (board[0][a] == currentPlayer && board[1][a] == currentPlayer && board[2][a] == currentPlayer) {
            return 1;
        }
    }
    // Check diagonals
    if (board[0][0] == currentPlayer && board[1][1] == currentPlayer && board[2][2] == currentPlayer) {
        return 1;
    }
    if (board[0][2] == currentPlayer && board[1][1] == currentPlayer && board[2][0] == currentPlayer) {
        return 1;
    }
    return 0;
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Main function ---------------------------------------------- */
void TicTacToe (void) {
	uint32_t KBDval;
	int cursorRow = 1;      // Initial position in the middle of board
	int cursorCol = 1;      // Initial position in the middle of board
	int prevCursorRow;			// Track previous row of cursor
	int prevCursorCol;			// Track previous column of cursor
	char player = 'O';      // Track current player (O plays first)
	int moves = 0;					// Track number of moves
<<<<<<< HEAD
	int exitLoop = 1;
=======
    int exitLoop = 1;
>>>>>>> 31f70cce8cc8dc706b40a51cb2ee0337d5d6fed5
	memset(board, 0, sizeof(board));	// Reset board

    GLCD_Clear(White);																// Clear graphical LCD display
    GLCD_SetBackColor(Purple);
    GLCD_SetTextColor(White);
    GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
    GLCD_DisplayString(26, 0, __FI_Small, "                                                     ");     // Line will display player's turn
    GLCD_DisplayString(27, 0, __FI_Small, "                                                     ");
    GLCD_DisplayString(28, 0, __FI_Small, "               PUSH to select position               ");
    GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");

    drawBoard();
	drawPosition(cursorCol, cursorRow);																		// Draw cursor on current placement (center of board default)

    while (exitLoop) {
        KBDval = get_button();
		delay(400000);
			
		prevCursorRow = cursorRow;
		prevCursorCol = cursorCol;

        sprintf(text, "Player %c's turn", player); 												// Format text for print out
		GLCD_SetBackColor(Purple);
		GLCD_SetTextColor(White);
        GLCD_DisplayString(26, 17, __FI_Small, text);

        // Check joystick position to move cursor
        switch (KBDval) {
            case KBD_LEFT :
                // Move position to the left
                if ((cursorCol > 0)) {
					erasePosition (prevCursorCol, prevCursorRow);
					cursorCol--;
					if ((board[cursorRow][cursorCol] != 'X') && (board[cursorRow][cursorCol] != 'O')){
						// Check if current position has been marked already
						drawPosition(cursorCol, cursorRow);										// Draw cursor on placement
					}
                }
                break;
            case KBD_RIGHT :
                // Move position to the right
                if ((cursorCol < 2)) {
					erasePosition (prevCursorCol, prevCursorRow);
					cursorCol++;
					if ((board[cursorRow][cursorCol] != 'X') && (board[cursorRow][cursorCol] != 'O')){
						drawPosition(cursorCol, cursorRow);										// Draw cursor on placement
<<<<<<< HEAD
=======
					} else if (cursorCol < 2) {
						cursorCol++; 																					// Skip to next if position is on X or O
>>>>>>> 31f70cce8cc8dc706b40a51cb2ee0337d5d6fed5
					}
                }
                break;
            case KBD_UP :
                // Move position up
                if ((cursorRow > 0)) {
					erasePosition (prevCursorCol, prevCursorRow);
					cursorRow--;
					if ((board[cursorRow][cursorCol] != 'X') && (board[cursorRow][cursorCol] != 'O')){
						drawPosition(cursorCol, cursorRow);										// Draw cursor on placement
<<<<<<< HEAD
=======
					} else if (cursorRow > 0) {
						cursorRow--; 																					// Skip to next if position is on X or O
>>>>>>> 31f70cce8cc8dc706b40a51cb2ee0337d5d6fed5
					}
                }
                break;
            case KBD_DOWN :
                // Move position down
                if ((cursorRow < 2)) {
					erasePosition (prevCursorCol, prevCursorRow);
					cursorRow++;
					if ((board[cursorRow][cursorCol] != 'X') && (board[cursorRow][cursorCol] != 'O')){
						drawPosition(cursorCol, cursorRow);										// Draw cursor on placement
<<<<<<< HEAD
=======
					} else if (cursorRow < 2) {
						cursorRow--; 																					// Skip to next if position is on X or O
>>>>>>> 31f70cce8cc8dc706b40a51cb2ee0337d5d6fed5
					}
                }
                break;
        }
				
		// Player selects position
        if (KBDval == KBD_SELECT) {
            // Select the current position
            if ((board[cursorRow][cursorCol] != 'X') && (board[cursorRow][cursorCol] != 'O')) {
                board[cursorRow][cursorCol] = player;
				moves++;
			
				// Check for win condition
				if (checkWin(player)) {
<<<<<<< HEAD
					sprintf(text, "Player %c wins!", player); 		// Format text for print out
					LEDwin();
					exitLoop = 0;
				} else if (moves == 9) {
					sprintf(text, " It's a draw!"); 		            				// Format text for print out
					LEDwin();
					exitLoop = 0;
				}
			
				if (player == 'O') {
					drawSymbol(cursorCol, cursorRow, player);				// Draw X
					player = 'X';																		// Switch to player X after O plays
				} else {
					drawSymbol(cursorCol, cursorRow, player);				// Draw O
					player = 'O';
=======
						sprintf(text, "Player %c wins!", player); 		// Format text for print out
						exitLoop = 0;
				} else if (moves == 9) {
						sprintf(text, " It's a draw!"); 		            				// Format text for print out
						exitLoop = 0;
				}
			
				if (player == 'O') {
						drawSymbol(cursorCol, cursorRow, player);				// Draw X
						player = 'X';																		// Switch to player X after O plays
				} else {
						drawSymbol(cursorCol, cursorRow, player);				// Draw O
						player = 'O';
>>>>>>> 31f70cce8cc8dc706b40a51cb2ee0337d5d6fed5
				}
            }
        }
    }

    GLCD_Clear(Black);											// Clear graphical LCD display
    GLCD_SetBackColor(Black);
    GLCD_SetTextColor(White);
	GLCD_DisplayString(3, 0, __FI_Big, "     GAME OVER      ");
	GLCD_DisplayString(5, 3, __FI_Big, text);
    GLCD_DisplayString(22, 0, __FI_Small, "       Move joystick to exit back to game menu       ");
		
    // Wait for user to move joystick to exit back to game menu
    while (1) {
        KBDval = get_button();
        if ((KBDval == KBD_LEFT) || (KBDval == KBD_RIGHT) || (KBDval == KBD_UP) || (KBDval == KBD_DOWN)) {
			GLCD_Clear(White);
            break;
        }
    }
}
/* ----------------------------------------------------------------------------------------------------------- */
