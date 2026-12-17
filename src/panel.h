#ifndef PANEL_H
#define PANEL_H
#include <gb/gb.h>
void dash_init(void) BANKED;
void dash(uint8_t lap,uint8_t pos,uint8_t speed,uint8_t status) BANKED;
void results(uint8_t *order,uint8_t final) BANKED;
void tone(uint16_t pitch);
#endif
