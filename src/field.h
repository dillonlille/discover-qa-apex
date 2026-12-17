#ifndef FIELD_H
#define FIELD_H
#include <gb/gb.h>
#include <stdint.h>
void load_field(void);
void show_scarlet(uint16_t frame,uint8_t first,uint8_t x,uint8_t y) NONBANKED;
void show_cobalt(uint16_t frame,uint8_t first,uint8_t x,uint8_t y) NONBANKED;
void show_sunburst(uint16_t frame,uint8_t first,uint8_t x,uint8_t y) NONBANKED;
void show_mint(uint16_t frame,uint8_t first,uint8_t x,uint8_t y) NONBANKED;
#endif
