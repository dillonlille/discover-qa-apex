#ifndef VIEW_H
#define VIEW_H
#include <gb/gb.h>
extern uint16_t cam_x,cam_y;
void show_charge(void) NONBANKED;
void load_signals(uint16_t tile,uint16_t pal) NONBANKED;
void starting_grid(void);
void camera(int16_t x,int16_t y);
void draw_car(uint8_t n,uint8_t h,int16_t x,int16_t y);
void motor(uint8_t v,uint8_t start);
void fanfare(uint8_t time);
#endif
