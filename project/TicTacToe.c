#define osObjectsPublic                     // define objects in main module
// #include "osObjects.h"                      // RTOS object definitions
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "GLCD.h"
#include "KBD.h"

#define __FI_Big			1
#define __FI_Small		0

int KBDjoystick;
int x, y;

/* ---------------------------------------------- Game constants --------------------------------------------- */
// Veritcal lines
int vLine_y1 = 8;
int vLine_y2 = 188;
int vLine1_x1 = 129;
int vLine1_x2 = 131;
int vLine2_x1 = 191;
int vLine2_x2 = 193;

// Horizontal lines
int hLine_x1 = 70;
int hLine_x2 = 250;
int hLine1_y1 = 69;
int hLine1_y2 = 71;
int hLine2_y1 = 131;
int hLine2_y2 = 133;

char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};     // 3x3 array to store position
int cursorRow = 0;
int cursorCol = 0;

char player = 'X';
int moves = 0;
int gameOver = 0;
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
    // Highlight the position on the board based on the current selection
    GLCD_SetTextColor(Red);

}
/* ----------------------------------------------------------------------------------------------------------- */


/* ----------------------------------------------- Draw symbol ----------------------------------------------- */
void drawSymbol (void) {
    // Draw the symbol (X or O) at the current position
    int row, col;
    int xPos, yPos;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {

            xPos = 85 + (col * 61);
            yPos = 25 + (row * 62);

            if (board[row][col] == 'X') {
                GLCD_SetTextColor(Blue);
                // GLCD_DisplayChar(yPos / 16, xPos / 8, __FI_Big, 'X');
            } else if (board[row][col] == 'O') {
                GLCD_SetTextColor(Red);
                // GLCD_DisplayChar(yPos / 16, xPos / 8, __FI_Big, 'O');
            }
        }
    }
}
/* ----------------------------------------------------------------------------------------------------------- */


/* ---------------------------------------------- Main function ---------------------------------------------- */
void TicTacToe (void) {
    GLCD_Clear(White);											// Clear graphical LCD display
    GLCD_SetBackColor(Purple);
    GLCD_SetTextColor(White);
    GLCD_DisplayString(25, 0, __FI_Small, "                                                     ");
    GLCD_DisplayString(26, 0, __FI_Small, "             UP to go to previous image              ");     // Line will display player's turn
    GLCD_DisplayString(27, 0, __FI_Small, "               PUSH to select position               ");
    GLCD_DisplayString(28, 0, __FI_Small, "        Move joystick off board to to go back        ");
    GLCD_DisplayString(29, 0, __FI_Small, "                                                     ");

    drawBoard();

    while (1) {
        KBDjoystick = get_button();

        drawPosition();
        
        if (KBDjoystick == KBD_LEFT) {
            // Move position to the left
        }
    }
}
/* ----------------------------------------------------------------------------------------------------------- */