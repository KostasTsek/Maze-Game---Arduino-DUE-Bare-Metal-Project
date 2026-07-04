#ifndef MAZE_H
#define MAZE_H

#include <stdint.h>

#define MAZE_COLS  8
#define MAZE_ROWS  4
#define CELL_W     16
#define CELL_H     16
#define MAZE_X0    0
#define MAZE_Y0    0

#define WALL_N     0x01
#define WALL_S     0x02
#define WALL_E     0x04
#define WALL_W     0x08

#define MAZE_START_COL  0
#define MAZE_START_ROW  0
#define MAZE_END_COL    (MAZE_COLS-1)
#define MAZE_END_ROW    (MAZE_ROWS-1)

void maze_init(void);                       //init maze
void maze_draw(void);                       //draw maze
uint8_t maze_check_collision(int x, int y); //checks if there is collision
uint8_t maze_check_win(int x, int y);       //check if win

#endif