#ifndef GAME_H
#define GAME_H

#include <stdint.h>

//fsm for game states
typedef enum { STATE_MENU, STATE_PLAYING, STATE_WIN } game_state;

void game_init(void);    //initialize all components
void game_update(void);  //called in every frame reads gyro, moves ball, checks win

#endif
