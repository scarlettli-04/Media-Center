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
#include "X.c"
#include "O.c"

#define __FI_Big			1
#define __FI_Small		0

int KBDjoystick;
int x, y;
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

char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};     // 3x3 array to store position
int cursorRow = 1;      // Initial position in the middle of board
int cursorCol = 1;      // Initial position in the middle of board

char player = 'O';      // Track current player (O plays first)
int moves = 0;
/* ----------------------------------------------------------------------------------------------------------- */


/* ------------------------------------------------ Draw board ----------------------------------------------- */
void drawBoard (void) {
    GLCD_SetTextColor(Black);
    // Draw vertical lines
    for (x = vLine1_x1; x <= vLine1_x2; x++) {
        for (y = vLine_y1; y <= vLine_y2; y++) {
            GLCD_PutPixel(x, y);
        }
    }
    for (x = vLine2_x1; x <= vLine2_x2; x++) {
        for (y = vLine_y1; y <= vLine_y2; y++) {
            GLCD_PutPixel(x, y);
        }
    }
    
    // Draw horizontal lines
    for (y = hLine1_y1; y <= hLine1_y2; y++) {
        for (x = hLine_x1; x <= hLine_x2; x++) {
            GLCD_PutPixel(x, y);
        }
    }
    for (y = hLine2_y1; y <= hLine2_y2; y++) {
        for (x = hLine_x1; x <= hLine_x2; x++) {
            GLCD_PutPixel(x, y);
        }
    }
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Draw position ---------------------------------------------- */
void drawPosition (void) {
    // Put cursor in the position on the board based on the current selection
    int xPos, yPos;

    xPos = 67 + (cursorCol * 63);
    yPos = 11 + (cursorRow * 63);

    GLCD_Bitmap(xPos, yPos, CURSOR_WIDTH, CURSOR_HEIGHT, (unsigned char*)CURSOR_PIXEL_DATA);
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ----------------------------------------------- Draw symbol ----------------------------------------------- */
void drawSymbol (void) {
    // Draw the symbol (X or O) at the current position
    int xPos, yPos;

    for (y = 0; y < 3; y++) {
        for (x = 0; x < 3; x++) {
            xPos = 67 + (cursorCol * 63);
            yPos = 11 + (cursorRow * 63);

            if (board[y][x] == 'X') {
                GLCD_Bitmap(xPos, yPos, X_WIDTH, X_HEIGHT, (unsigned char*)X_PIXEL_DATA);
            } else if (board[y][x] == 'O') {
                GLCD_Bitmap(xPos, yPos, O_WIDTH, O_HEIGHT, (unsigned char*)O_PIXEL_DATA);
            }
        }
    }
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Check for win ---------------------------------------------- */
void checkWin (char currentPlayer) {
    // Check rows, columns, and diagonals for a win condition
    for (int i = 0; i < 3; i++) {
        // Check rows
        if (board[i][0] == currentPlayer && board[i][1] == currentPlayer && board[i][2] == currentPlayer) {
            return 1;
        }
        // Check columns
        if (board[0][i] == currentPlayer && board[1][i] == currentPlayer && board[2][i] == currentPlayer) {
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
    int exitLoop = 1;

    GLCD_Clear(White);											// Clear graphical LCD display
    GLCD_SetBackColor(Purple);
    GLCD_SetTextColor(White);
    GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
    GLCD_DisplayString(26, 0, __FI_Small, "                                                     ");     // Line will display player's turn
    GLCD_DisplayString(27, 0, __FI_Small, "               PUSH to select position               ");
    GLCD_DisplayString(28, 0, __FI_Small, "        Move joystick off board to to go back        ");
    GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");

    drawBoard();

    while (exitLoop) {
        KBDjoystick = get_button();

        sprintf(text, "Player %c's turn", player); 		// Format text for print out
        GLCD_DisplayString(26, 17, __FI_Small, text);

        // Check joystick position to move cursor
        switch (KBDjoystick) {
            case KBD_LEFT :
                // Move position to the left
                if (cursorCol > 0) {
                    cursorCol--;
                } else {
                    // If cursor is at the leftmost position, exit the game
                    GLCD_Clear(White);
                    exitLoop = 0;
                }
                break;
            case KBD_RIGHT :
                // Move position to the right
                if (cursorCol < 2) {
                    cursorCol++;
                } else {
                    // If cursor is at the rightmost position, exit the game
                    GLCD_Clear(White);
                    exitLoop = 0;
                }
                break;
            case KBD_UP :
                // Move position up
                if (cursorRow > 0) {
                    cursorRow--;
                } else {
                    // If cursor is at the topmost position, exit the game
                    GLCD_Clear(White);
                    exitLoop = 0;
                }
                break;
            case KBD_DOWN :
                // Move position down
                if (cursorRow < 2) {
                    cursorRow++;
                } else {
                    // If cursor is at the bottommost position, exit the game
                    GLCD_Clear(White);
                    exitLoop = 0;
                }
                break;
        }

        drawPosition();

        // Player selects position
        if (KBDjoystick == KBD_SELECT) {
            // Select the current position
            if ((board[cursorRow][cursorCol] != 'X') && (board[cursorRow][cursorCol] != 'O')) {
                board[cursorRow][cursorCol] = player;
                drawSymbol();
                player = 'X';  // Switch to player X after O plays
                moves++;

                // Check for win condition
                if (checkWin(player)) {
                    sprintf(text, "Player %c wins!", player); 		// Format text for print out
                    exitLoop = 0;
                } else if (moves == 9) {
                    sprintf(text, "It's a draw!"); 		            // Format text for print out
                    exitLoop = 0;
                }
            }
        }
    }

    GLCD_Clear(Black);											// Clear graphical LCD display
    GLCD_SetBackColor(Black);
    GLCD_SetTextColor(White);
	GLCD_DisplayString(3, 0, __FI_Big, "     GAME OVER      ");
	GLCD_DisplayString(5, 2, __FI_Big, text);
    GLCD_DisplayString(21, 0, __FI_Small, "       Move joystick to exit back to game menu       ");

    // Wait for user to move joystick to exit back to game menu
    while (1) {
        KBDjoystick = get_button();
        if ((KBDjoystick == KBD_SELECT) || (KBDjoystick == KBD_LEFT) || (KBDjoystick == KBD_RIGHT) || (KBDjoystick == KBD_UP) || (KBDjoystick == KBD_DOWN)) {
            break;
        }
    }
}
/* ----------------------------------------------------------------------------------------------------------- */