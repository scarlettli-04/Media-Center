# Media Center
[I. Overview](https://github.com/scarlettli-04/Media-Center/tree/main#i-overview)  
[II. Implementation](https://github.com/scarlettli-04/Media-Center/tree/main#ii-implementation)
- [A. Main Menu](https://github.com/scarlettli-04/Media-Center/tree/main#a-main-menu)
- [B. Photo Gallery](https://github.com/scarlettli-04/Media-Center/tree/main#b-photo-gallery)
- [C. MP3 Player](https://github.com/scarlettli-04/Media-Center/tree/main#c-mp3-player)
- [D. Game Menu](https://github.com/scarlettli-04/Media-Center/tree/main#d-game-menu)

[III. Design](https://github.com/scarlettli-04/Media-Center/tree/main#iii-design)
- [A. Main Menu and Main Function](https://github.com/scarlettli-04/Media-Center/tree/main#a-main-menu-and-main-function)
- [B. Photo Gallery](https://github.com/scarlettli-04/Media-Center/tree/main#b-photo-gallery-1)
- [C. MP3 Player](https://github.com/scarlettli-04/Media-Center/tree/main#c-mp3-player-1)
- [D. Game Menu](https://github.com/scarlettli-04/Media-Center/tree/main#d-game-menu-1)
- [_1) Game 1: pong_](https://github.com/scarlettli-04/Media-Center/tree/main#1-game-1-pong-1)
- [_2) Game 2: tic tac toe_](https://github.com/scarlettli-04/Media-Center/tree/main#2-game-2-tic-tac-toe-1)

[IV. On Board Results](https://github.com/scarlettli-04/Media-Center/tree/main#iv-on-board-results)
- [A. Main Menu](https://github.com/scarlettli-04/Media-Center/tree/main#a-main-menu-1)
- [B. Photo Gallery](https://github.com/scarlettli-04/Media-Center/tree/main#b-photo-gallery-2)
- [C. MP3 Player](https://github.com/scarlettli-04/Media-Center/tree/main#c-mp3-player-2)
- [D. Game Menu](https://github.com/scarlettli-04/Media-Center/tree/main#d-game-menu-2)
- [_1) Game 1: pong_](https://github.com/scarlettli-04/Media-Center/tree/main#1-game-1-pong-2)
- [_2) Game 2: tic tac toe_](https://github.com/scarlettli-04/Media-Center/tree/main#2-game-2-tic-tac-toe-2)

# I. Overview
This media center project uses the MCB1700 board and Kiel uVision (compiler version 5). Features include a photo gallery capable of displaying bmp files, an MP3 player that streams audio from the board via USB connection to PC with potentiometer for volume control, and a game center with options including Pong (single player) and Tic Tac Toe (multiplayer) that the user can play. All controls are from the joystick input located on the board. 

# II. Implementation 
This project implements bit banding and peripheral programming.

**Figure 1**. Flow diagram of media center.
![System flow digram](https://github.com/scarlettli-04/Media-Center/blob/main/images/MediaCenterDiagram.png)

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
Each component as seen in **Fig. 1** has its own function which the main file, main.c, will call. In particular, the Main Menu, Photo Gallery, MP3 Player, and Game Menu are separate functions written in the file mediaCenter.c. The Game Menu will call separate functions for the selected game.  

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

## A. Main Menu and Main Function
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)

The main menu is first called within the main file. The function for the main menu itself takes in an integer parameter which is an integer variable used to track which line of the menu the user is on. Within the main file, a switch case based on the joystick direction is used to increase or decrease the variable tracking the menu line (variable is limited between one to three). In particular, when the joystick goes up, the variable is decreased by one. When the joystick goes down, the variable is increased by one. When the joystick is pressed down, based on the value of the menu line variable one of the three functions are called as previously discussed. The following is the pseudo code for the main file:  
```
Loop forever
  	Get joystick value
  	Call function for Main Menu
  	switch joystick
  		case 1: joystick is pushed up
  			if main line > 1
  				main line++
  			end if
  		case 2: joystick is pushed down
  			if main line < 3
  				main line--
  			end if
  		case 3: joystick is selected
  			if main line == 1
  				Call function for Photo Gallery
  			else if main line == 2
  				Call function for MP3 Player
  			else
  				Call function for Game Menu
  			end if
  	end switch
```
The function for the main menu that is first called controls the LCD. It will first output constant labels to the LCD. It will then compare the integer parameter (i.e. the menu line) and output the menu line as a magenta with an arrow pointing to it to indicate that it is currently being hovered on. The following is the pseudo code for the Main Menu function:  
```
Display menu label and instructions on LCD
if main line == 1
	Display first option as magenta with arrow on LCD
else if main line == 2
	Display second option as magenta with arrow on LCD
else
	Display third option as magenta with arrow on LCD
end if
```

## B. Photo Gallery
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [chiikawa.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/chiikawa.c)
- [hachiware,c](https://github.com/scarlettli-04/Media-Center/blob/main/project/hachiware.c)
- [usagi.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/usagi.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)

The specific sizing used in the Photo Gallery can be seen in **Fig. 2**. In particular, the image sizing used is 195×195 pixels.

**Figure 2**. Photo gallery measurements.
![Photo gallery](https://github.com/scarlettli-04/Media-Center/blob/main/images/Photo%20Gallery.png)

The Photo Gallery function does not take in any parameters. Similar to the main file, it has an integer variable to track the image index the user is currently viewing. It uses a switch case statement for the joystick value to either increase or decrease the image index or to exit back to the main menu. In particular, when the joystick goes up, the index is increased by one and will loop back to the lowest index once it reaches the highest value. When the joystick goes down, the index is decreased by one and will loop back to the highest index once it reaches the lowest value. When the joystick is pushed left, the function ends and returns back to the main file where the Main Menu is run. Based on the image index value, the function GLCD_Bitmap is used to draw the image onto the LCD. The image file is declared at the top of the file as a .c file. The following is the pseudocode for the Photo Gallery function:  
```
loopExit ← 1
imageIndex ← 0
Display instructions on LCD
while loopExit
	Get joystick value
	if  imageIndex == 1
		Call GLCD_Bitmap function for first image
	else if imageIndex == 2
		Call GLCD_Bitmap function for second image
	else
		Call GLCD_Bitmap function for third image
	end if
	switch joystick
		case 1: joystick is pushed up
			if imageIndex < 3
				imageIndex++
			else if imageIndex == 3
				imageIndex = 1
		case 2: joystick is pushed down
			if imageIndex > 1
				imageIndex--
			else if imageIndex == 1
				imageIndex = 3
		case 3: joystick is pushed left
			Clear LCD to white
			loopExit ← 0
	end switch
```

## C. MP3 Player
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [usbdmain.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/usbdmain.c)
- [MP3Splash.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/MP3Splash.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)

The MP3 Player function is a void function that displays a splash art onto the LCD by calling the GLCD_Bitmap function. To stream audio via USB from the PC to the MCB1700 board, the function audioMain() is called within the usbdmain.c file as seen in Appendix E. This function initializes the USB connection and the volume control via the potentiometer. The following is the pseudo code for the MP3 Player function:  
```
Call GLCD_Bitmap function for splash art
Call function for audio player
```
The user is also able to push the joystick left to exit back to the main menu. This is done by implementing an if statement within the end of the TIMER0_IRQHandler() function that checks if the joystick is pushed left. Once it is, the USB connection is disconnected and the system is reset by calling the function NVIC_SystemReset(). This brings the user back to the Main Menu. The pseudo code for this implementation is as follows:  
```
Get joystick value
if joystick is pushed left
	USB_Connect(FALSE)
	NVIC_SystemReset()
end if
```

## D. Game Menu
List of main project files:
- [main.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/main.c)
- [mediaCenter.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)

The Game Selection Menu is similar to the Main Menu but does not take in any parameters. A variable is used to track which option the user is hovering over based on if the joystick is pushed up or down. If the joystick is selected, the option being hovered over will call a function to the game it corresponds to. The option being hovered over is magenta with an arrow pointing to it. The following is the pseudo code for the Game Menu:  
```
loopExit ← 1
select ← 1
Clear LCD to white
Display menu label and instructions on LCD
while loopExit
	Get joystick value
	if select line == 1
		Display first option as magenta with arrow on LCD
	else if select line == 2
		Display second option as magenta with arrow on LCD
	end if
	switch joystick
		case 1: joystick is pushed up
			if main line > 1
				select++
			end if
		case 2: joystick is pushed down
			if main line < 2
				select--
			end if
		case 3: joystick is selected
			if main line == 1
				Call function for Pong
			else if main line == 2
				Call function for Tic Tac Toe
			end if
		case 4: joystick is pushed left
			Clear LCD to white
			loopExit ← 0
	end switch
```

### _1) Game 1: pong_
- [mediaCenter.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [pong.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/pong.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)

The game file for pong as seen in Appendix C includes functions for drawing the game field borders, drawing the left and right paddles, drawing the ball, logic for both paddle movements, logic for the ball movement, LED flashes, and resetting the game board. Measurements for the game board in pixels can be seen in **Fig. 3**. 

**Figure 3**. Diagram of Pong field with components and measurements.
![Pong field](https://github.com/scarlettli-04/Media-Center/blob/main/images/Pong.png)

The functions that draw and erase elements on the board use the GLCD_PutPixel function. Player 1 (left, blue paddle) is controlled by the user by pushing the joystick up and down. The function to determine Player 1’s movement takes in an integer parameter which is the joystick’s input. If the joystick is moved up, then the paddle is also moved up and vice versa. The function to determine Player 2’s movement does not take in any parameter. Its movement is based on the ball’s movement in the y-direction (i.e. if the ball moves up, so does the paddle). A function to erase the distance between the previous position and the updated position for both paddles is called rather than erasing the whole paddle and redrawing it with the updated position.  Paddle movement is also limited to between the upper and lower borders of the board.  

The function for the ball’s movement does not take in any parameters. The ball initially starts its movement toward the bottom right of the board. If it hits the bottom border, then it changes its y-direction to go up and vice versa. If the ball hits the left wall or the paddle (does not pass through the gate), then the ball changes its x-direction to go right and vice versa. If the ball hits either paddle, then the speed of the ball is doubled. If the ball goes through the gate, then all LEDs on the MCB1700 board will flash twice, the score is updated, and the game board is reset with an updated score display. To update the ball’s position on the LCD, the previous position of the ball is erased then is redrawn to the updated position.  

The function pongMain() is the main function for the game file and calls the previous functions to run the game and to check for the user's exit condition (joystick is pushed left). If the joystick is pushed left, then the LCD will display GAME OVER with the winner as the player with the highest score. The following is the pseudo code for pongMain():  
```
loopExit ← 1
Clear LCD to green
Display instructions and score board on LCD
Player 1 Score ← 0
Player 2 Score ← 0
Call function to draw game border 
Call function to draw ball
Loop forever
	Get joystick value
	Call function to erase ball
	Call function to update ball movement
	Call function to draw ball
	Call function to draw Player 1 paddle
	Call function to update Player 1 movement
	Call function to draw Player 2 paddle
	Call function to update Player 2 movement
	if joystick is pushed left
		Clear LCD to black
		Display GAME OVER screen to LCD 
		while loopExit
			Get joystick value
			if Player 1 Score > Player 2 Score
				Display Player 1 Wins to LCD
			else if Player 2 Score > Player 1 Score
				Display Player 2 Wins to LCD
			else
				Display Draw to LCD
			end if
			if joystick is pushed up OR down OR left OR right
				loopExit ← 0
			end if
		Clear LCD to white
		Break loop
	end if
```

### _2) Game 2: tic tac toe_
- [mediaCenter.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/mediaCenter.c)
- [TicTacToe.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/TicTacToe.c)
- [Cursor.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/Cursor.c)
- [Blank.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/Blank.c)
- [O.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/O.c)
- [X.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/X.c)
- [GLCD_SPI_LPC1700.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/GLCD_SPI_LPC1700.c)
- [KBD.c](https://github.com/scarlettli-04/Media-Center/blob/main/project/KBD.c)

The game file for tic tac toe as seen in Appendix D includes functions for drawing the game board grid, drawing and erasing the cursor on the user’s position, drawing the symbols, and checking for win conditions. Measurements for the game board in pixels can be seen in **Fig. 4**.  

**Figure 4**. Diagram of Tic Tac Toe board with components and measurements.
![Tic Tac Toe field](https://github.com/scarlettli-04/Media-Center/blob/main/images/Tic%20tac%20toe.png)

Similar to pong, the function that draws the board grid uses the GLCD_PutPixel function. The functions that draw and erase game elements use the GLCD_Bitmap function and take in the parameters for the row and column positions.  

The symbols on the board are kept track by a 2D array (3×3). The player’s current position is also tracked by a column and row variable. The main function of the file is TicTacToe(). Within the main function, the player's movement is tracked based on the joystick input. The previous position is also tracked in order to erase the previous cursor position and the cursor is drawn again at the current position. When a position on the board is selected, the symbol ‘X’ or ‘O’ is drawn based on which player’s turn it is. After a symbol is placed, the number of moves and win conditions are checked. The player’s turn also switches (if ‘X’ plays, the next turn is ‘O’ and vice versa) and the LCD is updated to show which player’s turn it is. If either ‘X’ or ‘O’ wins, the GAME OVER screen will show the player who wins. If the number of moves reaches nine, neither player wins and the GAME OVER screen will show a draw. For either case, the LEDs on the MCB1700 board will flash twice. The following is the pseudo code for TicTacToe():  
```
Row ← 1
Column ← 1
Player ← ‘O’
Moves ← 0
exitLoop ← 0
Clear the 3×3 2D array
Clear LCD to white
Display instructions on LCD
Call function to draw game border grid
Call function to draw cursor
while exitLoop
	Get joystick value
	PreviousRow ← Row
	PreviousColumn ← Column 
	Display which player’s turn it is on LCD
	switch joystick
		case 1: joystick is pushed left
			if Column > 0
				Call function to erase previous position
				Column--
				if position on 2D array does not contain ‘X’ or ‘O’
					Call function to draw cursor on position
				end if
			end if
		case 2: joystick is pushed right
			if Column < 2
				Call function to erase previous position
				Column++
				if position on 2D array does not contain ‘X’ or ‘O’
					Call function to draw cursor on position
				end if
			end if
		case 3: joystick is pushed up
			if Row > 0
				Call function to erase previous position
				Row--
				if position on 2D array does not contain ‘X’ or ‘O’
					Call function to draw cursor on position
				end if
			end if
		case 4: joystick is pushed down
			if Row < 2
				Call function to erase previous position
				Row++
				if position on 2D array does not contain ‘X’ or ‘O’
					Call function to draw cursor on position
				end if
			end if
	end switch
	if joystick is selected
		if position on 2D array does not contain ‘X’ or ‘O’
			Place ‘X’ or ‘O’ based on players turn in array
			Moves++ 
			if a player wins
				Call function to flash LEDs
				exitLoop ← 0
			else if moves == 9
				Call function to flash LEDs
				exitLoop ← 0
			end if
		end if
	end if
Clear LCD to black
Display GAME OVER screen and winner outcome on LCD
Loop forever
	Get joystick value
		if joystick is pushed up OR down OR left OR right
		Clear LCD to white
		Break loop
```

## IV. On Board Results
## A. Main Menu
**Figure 5**. LCD display for the Main Menu options.  
![Main Menu Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/MainMenu.png)

## B. Photo Gallery
**Figure 6**. First image displayed in the LCD for the photo gallery.  
![Photo Gallery Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/PhotoGallery1.png)

**Figure 7**. Second image displayed in the LCD for the photo gallery.  
![Photo Gallery Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/PhotoGallery2.png)

**Figure 8**. Third image displayed in the LCD for the photo gallery.  
![Photo Gallery Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/PhotoGallery3.png)

## C. MP3 Player
**Figure 9**. LCD display for the MP3 Player.  
![MP3 Player Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/MP3Player.png)

## D. Game Menu
**Figure 10**. LCD display for the Game Menu options.  
![Game Menu Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/GameMenu.png)

### 1) Game 1: pong
**Figure 11**. Pong game field display on LCD.  
![Pong Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/Pong1.png)

**Figure 12**. Game over display for Pong on LCD.  
![Pong Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/Pong2.png)

### 2) Game 2: tic tac toe
**Figure 13**. Tic Tac Toe game board display on LCD (setup for player 'O').  
![Tic Tac Toe Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/TicTacToe1.png)

**Figure 14**. Tic Tac Toe game board display on LCD (setup for player 'X').  
![Tic Tac Toe Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/TicTacToe3.png)

**Figure 15**. Game over display for Tic Tac Toe on LCD for player 'O' win.  
![Tic Tac Toe Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/TicTacToe2.png)

**Figure 16**. Game over display for Tic Tac Toe on LCD for player 'X' win.  
![Tic Tac Toe Display](https://github.com/scarlettli-04/Media-Center/blob/main/images/TicTacToe3.png)
