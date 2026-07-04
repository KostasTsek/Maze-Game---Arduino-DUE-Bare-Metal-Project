#include "game.h"
#include "maze.h"
#include "ball.h"
#include "gyro.h"
#include "display.h"
#include "led.h"
#include "adc.h"
#include "tc.h"
#include "sound.h"

#define SENSITIVITY     10.0f   //deg/s per pixel
#define DEADZONE        20.0f   //ignore gyro below this deg/s
#define MAX_SPEED       3       //max pixels per frame to prevent jumping through walls
#define JOYSTICK_CH     7

//current fsm state
static game_state state;

// limiting movement to 3 pixels per frame so taht the ball can never skip over a wall pixel 
// so collision detection works 
static int clamp_speed(int v){
    if(v >  MAX_SPEED) return  MAX_SPEED;
    if(v < -MAX_SPEED) return -MAX_SPEED;
    return v;
}

//show initial menu
static void show_menu(void){
    display_clear();
    display_str(20, 10, "MAZE GAME");
    display_str(10, 30, "PRESS JOYSTICK");
    display_update();
}

//what to do when win
static void show_win(void){
    display_clear();
    display_str(25, 20, "YOU WIN!");
    display_str(10, 40, "PRESS JOYSTICK");
    display_update();

    //make winning sound
    sound(523, 100, 180);
    sound(659, 100, 180);
    sound(784, 100, 350);

    //blink led
    led_on();
    tc_spinus(TC0, 1, 500000);
    led_off();
    tc_spinus(TC0, 1, 500000);
    led_on();
    tc_spinus(TC0, 1, 500000);
    led_off();
}

//handle joystick 
static uint8_t joystick_pressed(void){
    adc_start();
    uint32_t val = adc_read(JOYSTICK_CH);
    return (val > 1000 && val < 2000) ? 1 : 0;
}

//init game 
void game_init(void){
    adc_enable(JOYSTICK_CH);
    led_init();
    maze_init();
    ball_init();
    state = STATE_MENU;
    show_menu();
}

//update game 
void game_update(void){

    //menu state
    if(state == STATE_MENU){
        if(joystick_pressed()){
            tc_spinus(TC0, 1, 200000);
            display_clear();
            maze_draw();
            ball_draw();
            display_update();
            state = STATE_PLAYING;
        }
        return;
    }

    //win state
    if(state == STATE_WIN){
        if(joystick_pressed()){
            tc_spinus(TC0, 1, 200000);
            maze_init();
            ball_init();
            display_clear();
            maze_draw();
            ball_draw();
            display_update();
            state = STATE_PLAYING;
        }
        return;
    }

    //playing state
    if(state == STATE_PLAYING){
        struct gyroscope g = gyro_read();

        //if g.x is between -20 and +20 deg/streat it as 0 to ignore drift
        float gx = (g.x>DEADZONE||g.x<-DEADZONE) ? -g.x : 0.0f;
        float gy = (g.y>DEADZONE||g.y<-DEADZONE) ? g.y : 0.0f;

        //divides gyro value by SENSITIVITY to get pixel movement amount
        int dx = clamp_speed((int)(gx / SENSITIVITY));
        int dy = clamp_speed((int)(gy / SENSITIVITY));

        //move only if there's actual movement
        if(dx != 0 || dy != 0){
            uint8_t hit = ball_move(dx, dy);
            if(hit){
                sound(200, 30, 10);
            }
        }

        //always draw ball 
        ball_draw();
        display_update();

        //ball must reach center of bottom-right cell to win 
        if(maze_check_win(ball_getx(), ball_gety())){
            state = STATE_WIN;
            show_win();
            return;
        }

        //joystick resets game
        if(joystick_pressed()){
            tc_spinus(TC0, 1, 200000);
            maze_init();
            ball_init();
            display_clear();
            maze_draw();
            ball_draw();
            display_update();
        }
    }
}