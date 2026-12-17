#include <gb/gb.h>
#include <stdint.h>
uint16_t engine_period;
void tone(uint16_t pitch){NR10_REG=0;NR11_REG=0x80;NR12_REG=0x92;NR13_REG=pitch;NR14_REG=0x80|(pitch>>8);}
void motor(uint8_t v,uint8_t start){
    if(start){NR21_REG=0x40;NR22_REG=0x30;}
    engine_period=320u+((uint16_t)v<<3)+v+(v>>1);
    NR23_REG=engine_period;NR24_REG=(engine_period>>8)|(start?0x80:0);
}
void fanfare(uint8_t time){
    static const uint16_t notes[]={1798,1849,1881,1923,1881,1923,1943,1965};
    if(time<64 && !(time&7))tone(notes[time>>3]);
}
