#include "gyro.h"
#include "i2c.h"
#include "bmx160.h"
#include "tc.h"

struct gyroscope gyro;

void gyro_regwrite(uint8_t addr, uint8_t val){
    uint8_t data[2] = { addr, val };
    i2c_write(BMX160_I2CADDR, data, 2);
}

void gyro_regread(uint8_t addr, uint8_t *val, uint32_t len){
    i2c_write(BMX160_I2CADDR, &addr, 1);
    i2c_read(BMX160_I2CADDR, val, len);
}

void gyro_init(void){
    gyro_regwrite(BMX160_COMMAND_REG_ADDR, 0xb6);       //write in cmd register to perform a soft reset
    tc_spinus(TC0,1,15000);                             //10ms
    gyro_regwrite(BMX160_COMMAND_REG_ADDR, 0x15);       //write in cmd register to set gyro to normal mode in pmu
    tc_spinus(TC0,1,100000);                            //100ms
    gyro_regwrite(BMX160_GYRO_CONFIG_ADDR, 0x06);       //set sampling and filters on the gyro
    return;
}

uint8_t gyro_idread(void){
    uint8_t id = 0;
    gyro_regread(BMX160_CHIP_ID_ADDR, &id, 1);
    return id;
}

struct gyroscope gyro_read(void){
    uint8_t data[6];
    gyro_regread(BMX160_GYRO_DATA_ADDR, data, 6);

    gyro.xraw = (uint16_t)((data[1] << 8) | data[0]);
    gyro.yraw = (uint16_t)((data[3] << 8) | data[2]);
    gyro.zraw = (uint16_t)((data[5] << 8) | data[4]);

    gyro.x = (int16_t)gyro.xraw * BMX160_GSENS_2000DPS;
    gyro.y = (int16_t)gyro.yraw * BMX160_GSENS_2000DPS;
    gyro.z = (int16_t)gyro.zraw * BMX160_GSENS_2000DPS;

    return gyro;
}

void gyro_getpos(int16_t posx, int16_t posy, int16_t *z){
    posx = (int16_t)gyro.xraw;
    posy = (int16_t)gyro.yraw;
    *z   = (int16_t)gyro.zraw;
}