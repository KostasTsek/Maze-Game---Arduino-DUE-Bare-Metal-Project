#include "maze.h"
#include "display.h"

//4×8 copy of the maze
static uint8_t maze[MAZE_ROWS][MAZE_COLS];

//maze layout
static const uint8_t maze_template[MAZE_ROWS][MAZE_COLS] = {
    {
        WALL_N|WALL_W,
        WALL_N,
        WALL_N|WALL_E,
        WALL_N|WALL_W,
        WALL_N,
        WALL_N,
        WALL_N|WALL_E,
        WALL_N|WALL_E
    },
    {
        WALL_W|WALL_S,
        WALL_E,
        WALL_W|WALL_S,
        WALL_N,
        WALL_S,
        WALL_N,
        WALL_W,
        WALL_E
    },
    {
        WALL_W|WALL_N,
        WALL_S,
        WALL_N|WALL_W,
        WALL_E,
        WALL_N|WALL_W,
        WALL_S,
        WALL_E,
        WALL_E
    },
    {
        WALL_S|WALL_W,
        WALL_N|WALL_S,
        WALL_S,
        WALL_W|WALL_S,
        WALL_S,
        WALL_N|WALL_S,
        WALL_S,
        WALL_S|WALL_E
    }
};

//draw horizontal line of pixels
static void draw_hline(int x0, int x1, int y){
    int i;
    if(y < 0 || y >= HEIGHT){
        return;
    }

    for(i = x0; i <= x1; i++){
        if(i >= 0 && i < WIDTH){
            display_setpixel(i, y, 1);
        }
    }
}

//draw vertical line of pixels
static void draw_vline(int x, int y0, int y1){
    int i;
    if(x < 0 || x >= WIDTH){
        return;
    }
    for(i = y0; i <= y1; i++){
        if(i >= 0 && i < HEIGHT){
            display_setpixel(x, i, 1);
        }
    }
        
}

//copies the template into the working maze array cell by cell
void maze_init(void){
    uint8_t r, c;
    for(r = 0; r < MAZE_ROWS; r++){
        for(c = 0; c < MAZE_COLS; c++){
            maze[r][c] = maze_template[r][c];
        }      
    }   
}

//loops through every cell and calculates pixel
//coordinates of that cells corners
void maze_draw(void){
    uint8_t r, c;

    for(r = 0; r < MAZE_ROWS; r++){
        for(c = 0; c < MAZE_COLS; c++){
            int x0 = MAZE_X0 + c * CELL_W;
            int y0 = MAZE_Y0 + r * CELL_H;
            int x1 = x0 + CELL_W;
            int y1 = y0 + CELL_H;

            if(x1 >= WIDTH){
                x1 = WIDTH  - 1;
            }
            if(y1 >= HEIGHT){
                y1 = HEIGHT - 1;
            }

            if(maze[r][c] & WALL_N){
                draw_hline(x0, x1, y0);
            }
            if(maze[r][c] & WALL_S){
                draw_hline(x0, x1, y1);
            }
            if(maze[r][c] & WALL_W){
                draw_vline(x0, y0, y1);
            }
            if(maze[r][c] & WALL_E){
                draw_vline(x1, y0, y1);
            }
        }
    }
    display_update();
}

//check if theres collision
uint8_t maze_check_collision(int px, int py){
    int col = (px - MAZE_X0) / CELL_W;
    int row = (py - MAZE_Y0) / CELL_H;

    if(col < 0 || col >= MAZE_COLS || row < 0 || row >= MAZE_ROWS){
        return 1;
    }
        

    int lx = (px-MAZE_X0)-col*CELL_W;
    int ly = (py-MAZE_Y0)-row*CELL_H;
    int margin = 2;

    if((maze[row][col] & WALL_N) && ly <= margin)            return 1;
    if((maze[row][col] & WALL_S) && ly >= CELL_H - margin)   return 1;
    if((maze[row][col] & WALL_W) && lx <= margin)            return 1;
    if((maze[row][col] & WALL_E) && lx >= CELL_W - margin)   return 1;

    return 0;
}

uint8_t maze_check_win(int px, int py){
    int win_x = MAZE_X0 + MAZE_END_COL * CELL_W + CELL_W / 2;
    int win_y = MAZE_Y0 + MAZE_END_ROW * CELL_H + CELL_H / 2;
    int dx = px - win_x;
    int dy = py - win_y;
    if(dx < 0) dx = -dx;
    if(dy < 0) dy = -dy;
    return (dx <= 4 && dy <= 4) ? 1 : 0;
}