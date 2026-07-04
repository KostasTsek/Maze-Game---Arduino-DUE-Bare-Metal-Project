#ifndef BALL_H
#define BALL_H

#include <stdint.h>

void ball_init(void);                    // initialize ball at start position
void ball_erase(void);                   // erase ball from display
void ball_draw(void);                    // draw ball on display
uint8_t ball_move(int dx, int dy);       // move ball, returns 1 if collision
int ball_getx(void);                     // get current x position
int ball_gety(void);                     // get current y position

#endif
