#include <stdio.h>
#include <string.h>
#include "system/sam3x8e.h"
#include "spi.h"
#include "tc.h"
#include "display.h"
#include "i2c.h"
#include "gyro.h"
#include "adc.h"
#include "game.h"
#include "sound.h"

int main(){
    SystemInit();
    SystemCoreClockUpdate();

    //init timers
    tc_init(TC0, 0, 0xFFFFFFFF);
    tc_enable(TC0, 0);
    tc_init(TC0, 1, 0xFFFFFFFF);
    tc_enable(TC0, 1);

    // Init display
    display_init();
    display_clear();

    //init I2C 
    i2c_init();

    //init gyro
    gyro_init();

    //init sound
    sound_init();

    //init ADC for joystick
    adc_init();

    //init and start game
    game_init();

    while(1){
        game_update();
    }

    return 0;
}
