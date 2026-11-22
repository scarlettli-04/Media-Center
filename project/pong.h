#ifndef __pong_H
#define __pong_H
extern void drawBorder (void);
extern void drawLine (void);
extern void drawPaddle (void);
extern void drawBall (void);
extern void ballMovement (void);
extern void player1 (int KBDval);
extern void player2 (void);
extern void reset (void);
extern void pongMain (void);
#endif