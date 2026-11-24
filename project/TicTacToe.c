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

#define __FI_Big			1
#define __FI_Small		0

int KBDjoystick;
int x, y;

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

            if (board[row][col] == 'X') {
                GLCD_Bitmap(xPos, yPos, X_WIDTH, X_HEIGHT, (unsigned char*)X_PIXEL_DATA);
            } else if (board[row][col] == 'O') {
                GLCD_Bitmap(xPos, yPos, O_WIDTH, O_HEIGHT, (unsigned char*)O_PIXEL_DATA);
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