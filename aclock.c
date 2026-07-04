#include "display.h"
#include <math.h>

#define PI 3.14159265f

static void draw_line(uint8_t cx, uint8_t cy, uint8_t x, uint8_t y) {
    int dx = abs(x - cx), sx = cx < x ? 1 : -1;
    int dy = -abs(y - cy), sy = cy < y ? 1 : -1;
    int err = dx + dy, e2;
    while (1) {
        display_setpixel(cx, cy, 1);
        if (cx == x && cy == y) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; cx += sx; }
        if (e2 <= dx) { err += dx; cy += sy; }
    }
}

void aclock_frame(uint8_t cx, uint8_t cy, uint8_t r) {
    for(int angle = 0; angle < 360; angle++) {
        float rad = angle * PI / 180.0f;
        uint8_t x = cx + (uint8_t)(r * sin(rad));
        uint8_t y = cy - (uint8_t)(r * cos(rad));
        display_setpixel(x, y, 1);
    }
}

void aclock_hand(uint8_t cx, uint8_t cy, uint8_t r, uint16_t t) {
    float angle = t * 6.0f;  // 360/60
    float rad = angle * PI / 180.0f;
    uint8_t x = cx + (uint8_t)(r * sinf(rad));
    uint8_t y = cy - (uint8_t)(r * cosf(rad));
    draw_line(cx, cy, x, y);
}

void aclock_framesymbol(uint8_t cx, uint8_t cy, uint8_t r, uint16_t d) {
    float angle = d * 6.0f * PI / 180.0f;
    uint8_t x = cx + (uint8_t)(r * sin(angle));
    uint8_t y = cy - (uint8_t)(r * cos(angle));
    display_setpixel(x, y, 1);
    display_setpixel(x+1, y, 1);
    display_setpixel(x, y+1, 1);
    display_setpixel(x+1, y+1, 1);
}

void aclock_display(uint8_t cx, uint8_t cy, uint8_t r, uint8_t hh, uint8_t mm, uint8_t ss) {
    display_clear();
    aclock_frame(cx, cy, r);

    // hour markers
    for(int h = 0; h < 12; h++) {
        aclock_framesymbol(cx, cy, r, h*5);
    }

    // hands
    aclock_hand(cx, cy, r*0.6f, (hh%12)*5 + mm/12); // hour
    aclock_hand(cx, cy, r*0.8f, mm);                // minute
    aclock_hand(cx, cy, r*0.9f, ss);                // second

    display_update();
}