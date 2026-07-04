#include "display.h"
#include "font.h"
#include "spi.h"
#include "tc.h"

#define CD   PIO_PC21 // set to 1/0 to send data/command
#define RST  PIO_PC22

uint8_t FrameBuffer[PAGES][WIDTH];

void display_init(){
	//necessary; need to uncomment 
	spi_init();

    //setup display PIO pins
	PIOC->PIO_PER  = CD;
    PIOC->PIO_OER  = CD;
    PIOC->PIO_IFDR = CD;
    PIOC->PIO_CODR = CD;
    PIOC->PIO_IDR  = CD;
    PIOC->PIO_MDDR = CD;
    PIOC->PIO_PUDR = CD;
    PIOC->PIO_OWDR = CD;
    PIOC->PIO_PER  = RST;
    PIOC->PIO_OER  = RST;
    PIOC->PIO_IFDR = RST;
    PIOC->PIO_CODR = RST;
    PIOC->PIO_IDR  = RST;
    PIOC->PIO_MDDR = RST;
    PIOC->PIO_PUDR = RST;
    PIOC->PIO_OWDR = RST;

	spi_setcs(0);  		   // select/enable the display	
    PIOC->PIO_CODR = RST;  // reset the display
    tc_spinus(TC0,1,180000);
    PIOC->PIO_SODR = RST;  // clear the reset signal 
    PIOC->PIO_CODR = CD;   // set command mode

	//necessary for initialization; need to uncomment
    spi_writebyte(0xaf); //0xaf/0xae: display ON/OFF
    spi_writebyte(0x2f); //0x2f: set all power circuits (booster, regulator, follower) ON
    spi_writebyte(0xa1); //0xa0/0xa1: set display column addresses to reverse/normal

	//other commands
    spi_writebyte(0xe2); //0xe2: internal reset
    spi_writebyte(0xa2); //0xa2/0xa3: set LCD bias to 1/9 or 1/7
    spi_writebyte(0x27); //0x27: set V5 voltage resistor ratio to large
    spi_writebyte(0x81); spi_writebyte(0x05); //0x81+00xxxxxx: set contrast (electronic volume value) to 00xxxxxx
    spi_writebyte(0xf8); spi_writebyte(0x00); //0xf8+0x00: set booster ratio to 4x
    spi_writebyte(0x40); //b01xxxxxx: set display RAM start line to xxxxxx
    spi_writebyte(0xb0); //0xb0: set page address 0
    spi_writebyte(0x10); spi_writebyte(0x00); //0x10+0x00: set column address 0
    spi_writebyte(0xc0); //0xc0/0xc1: set scan direction to normal/reverse
    spi_writebyte(0xa6); //0xa6/0xa7: set display to normal/reverse pixels 
    spi_writebyte(0xac); //0xac/0xad: set flushing OFF/ON
    spi_writebyte(0xe0); //0xe0/0xee: set/clear address auto-increment
    spi_writebyte(0xa5); //0xa4/0xa5: set all pixels OFF/ON

	return;
}


void display_update(void) {
    PIOC->PIO_CODR = CD;
    for (uint8_t p = 0; p < PAGES; p++) {
        spi_writebyte(0xb0 + p); 
        
        spi_writebyte(0x10);
        spi_writebyte(0x04);
        
        PIOC->PIO_SODR = CD;

        spi_write(FrameBuffer[p], WIDTH);
        PIOC->PIO_CODR = CD;
    }
    spi_writebyte(0xa4);
}

void display_clear(void){
    for(uint8_t p = 0; p < PAGES; p++){
        for(uint8_t w = 0; w < WIDTH; w++){
            FrameBuffer[p][w] = 0;
        }
    }
    display_update();
}

void display_setpixel(uint8_t i, uint8_t j, uint8_t value) {
    if (i >= WIDTH || j >= HEIGHT) return;  // ← FIXED
    uint8_t page = j / 8;
    uint8_t bit = j % 8;
    if (value) FrameBuffer[page][i] |= (1U << bit);
    else FrameBuffer[page][i] &= ~(1U << bit);
}

void display_char(uint8_t i, uint8_t j, char c) {
    int char_index = (c - ' ') * 6;
    for (int col = 0; col < 6; col++) {
        uint8_t byte = font[char_index + col];
        for (int bit = 0; bit < 8; bit++) {
            uint8_t pixel_on = (byte >> bit) & 1;
            display_setpixel(i + col, j + bit, pixel_on);
        }
    }
    display_update();
}


void display_str(uint8_t i, uint8_t j, char *str) {
    int index = 0;
    while (str[index] != '\0') {
        if (i > WIDTH - 6) break;
        display_char(i, j, str[index]);
        i += 6; 
        index++;
    }
    display_update();
}

void display_num(uint8_t i, uint8_t j, uint32_t num, uint8_t width)
{
    char buf[10]; 

    for(int k = width - 1; k >= 0; k--) {
        buf[k] = '0' + (num % 10);
        num /= 10;
    }

    for(int k = 0; k < width; k++) {
        display_char(i + k*6, j, buf[k]);
    }
    display_update();
}


uint8_t display_getpixel(uint8_t i, uint8_t j){
    if(i >= WIDTH || j >= HEIGHT) return 0;
    uint8_t page = j / 8;
    uint8_t bit  = j % 8;
    return (FrameBuffer[page][i] >> bit) & 1;
}