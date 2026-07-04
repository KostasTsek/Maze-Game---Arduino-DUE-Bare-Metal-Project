#include "ball.h"
#include "maze.h"
#include "display.h"

// Start at center of top-left cell
#define BALL_START_X  (MAZE_X0 + CELL_W / 2)
#define BALL_START_Y  (MAZE_Y0 + CELL_H / 2)
#define BALL_RADIUS   1
#define BALL_MIN_X    (BALL_RADIUS + 1)
#define BALL_MIN_Y    (BALL_RADIUS + 1)
#define BALL_MAX_X    (WIDTH  - BALL_RADIUS - 2)
#define BALL_MAX_Y    (HEIGHT - BALL_RADIUS - 2)

static int ball_x;
static int ball_y;

//init ball 
void ball_init(void){   
    ball_x = BALL_START_X;
    ball_y = BALL_START_Y;
}

//erase ball
void ball_erase(void){
    int dx, dy;
    for(dx = -BALL_RADIUS; dx <= BALL_RADIUS; dx++){
        for(dy = -BALL_RADIUS; dy <= BALL_RADIUS; dy++){
            display_setpixel(ball_x + dx, ball_y + dy, 0);
        }
    }
}

//draw ball
void ball_draw(void){
    int dx, dy;
    for(dx = -BALL_RADIUS; dx <= BALL_RADIUS; dx++){
        for(dy = -BALL_RADIUS; dy <= BALL_RADIUS; dy++){
            display_setpixel(ball_x + dx, ball_y + dy, 1);
        }
    }
}

//move ball
uint8_t ball_move(int dx, int dy){
    int new_x = ball_x + dx;
    int new_y = ball_y + dy;
    int ddx, ddy;

    //ball can never leave screen
    if(new_x < BALL_MIN_X) new_x = BALL_MIN_X;
    if(new_x > BALL_MAX_X) new_x = BALL_MAX_X;
    if(new_y < BALL_MIN_Y) new_y = BALL_MIN_Y;
    if(new_y > BALL_MAX_Y) new_y = BALL_MAX_Y;

    ball_erase();

    //check all pixels of ball at new position
    for(ddx = -BALL_RADIUS; ddx <= BALL_RADIUS; ddx++){
        for(ddy = -BALL_RADIUS; ddy <= BALL_RADIUS; ddy++){
            if(display_getpixel(new_x + ddx, new_y + ddy)){
                //if wall is hit then restore ball at old position
                ball_draw();
                return 1;
            }
        }
    }

    //no collision so move ball 
    ball_x = new_x;
    ball_y = new_y;
    ball_draw();
    return 0;
}

//x,y getters
int ball_getx(void){ 
    return ball_x; 
}

int ball_gety(void){ 
    return ball_y; 
}