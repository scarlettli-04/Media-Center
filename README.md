# Media Center
# I. Overview
This media center project uses the MCB1700 board and Kiel uVision (compiler version 5). Features include a photo gallery capable of displaying bmp files, an MP3 player that streams audio from the board via USB connection to PC with potentiometer for volume control, and a game center with options including Pong (single player) and Tic Tac Toe (multiplayer) that the user can play. All controls are from the joystick input located on the board. 

# II. Implementation 
**Figure 1**. Flow diagram of media center
![Alt text](https://github.com/scarlettli-04/Media-Center/blob/main/images/MediaCenterDiagram.png)

## A. Main Menu
The media center begins at the main menu as seen in **Fig. 1**. From the main menu, there are three options that the user can choose: Photo Gallery, MP3 Player, or Games. The user can move the joystick located on the MCB1700 board up and down to hover over options and press the joystick down to select.  

## B. Photo Gallery
The user can browse through the image carousel by pressing the joystick up or down. To exit and go back to the main menu, the joystick must be pushed left. To exit and go back to the main menu, the joystick must be pushed left.  

## C. MP3 Player
Any audio streamed on the PC will play through the speaker on the MCB1700 board via USB connection. The volume can be controlled by the potentiometer located on the board. If the potentiometer is turned clockwise, the volume is lowered. If it is turned counter clockwise, the volume is increased. If the user wishes to exit, the joystick must be pushed left. The USB will be disconnected and the program will return to the main menu.  

## D. Game Menu
The user is brought to a game selection menu similar to the main menu if the games option is selected. The usercan choose between Pong and Tic Tac Toe. The user can move the joystick up and down to hover over options and press the joystick down to select. To exit and go back to the main menu, the joystick must be pushed left.  

### _1) Game 1: pong_
If Pong is selected, the user will control the left paddle by moving the joystick up or down. The user can exit anytime by pushing the joystick left which will return them to the game selection menu. 

### _2) Game 2: tic tac toe_
If Tic Tac Toe is selected, the user will control the placement on the board using the joystick (up, down, left, right) and can select the current placement by pushing the joystick down. The game can be played with two people with one person as ‘O’ and the other as ‘X’. The game must be completed in order to exit and return to the game selection menu.  

# III. Design
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [usbdmain.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/usbdmain.c)
- [pong.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/pong.c)
- [TicTacToe.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/TicTacToe.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)
- [Font_6x8_h.h](https://github.com/scarlettli-04/Media-Center/blob/main/project/Font_6x8_h.h)
- [Font_16x24_h.h](https://github.com/scarlettli-04/Media-Center/blob/main/project/Font_16x24_h.h)

## A. Main Menu
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.vhd](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)

## B. Photo Gallery
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.vhd](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [chiikawa.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/chiikawa.c)
- [hachiware,c](https://github.com/scarlettli-04/Media-Center/blob/main/project/hachiware.c)
- [usagi.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/usagi.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)

## C. MP3 Player
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.vhd](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [usbdmain.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/usbdmain.c)
- [MP3Splash.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/MP3Splash.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)

## D. Game Menu
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.vhd](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)

### _1) Game 1: pong_
- [mediaCenter.vhd](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [pong.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/pong.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)

### _2) Game 2: tic tac toe_
- [mediaCenter.vhd](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [TicTacToe.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/TicTacToe.c)
- [Cursor.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/Cursor.c)
- [Blank.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/Blank.c)
- [O.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/O.c)
- [X.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/X.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)
