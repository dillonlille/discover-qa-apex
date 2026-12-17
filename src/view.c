#include <gb/gb.h>
#include <gb/cgb.h>
#include <gb/metasprites.h>
#include "title/charge.h"
#include "tracks/park.h"
#include "tracks/azure.h"
#include "tracks/canyon.h"
extern uint8_t circuit;
static const uint8_t *map_data,*attributes;
static uint8_t map_bank;
#include "tracks/signals.h"
#include "field.h"

uint16_t cam_x,cam_y;
static uint8_t col,row;
void show_charge(void) NONBANKED {
    uint8_t saved = CURRENT_BANK; SWITCH_ROM(BANK(charge));
    set_bkg_palette(0, charge_PALETTE_COUNT, charge_palettes);
    set_bkg_data(0, charge_TILE_COUNT, charge_tiles);
    set_bkg_attributes(0, 0, 20, 18, charge_map_attributes);
    set_bkg_tiles(0, 0, 20, 18, charge_map); SWITCH_ROM(saved);
}
#define CIRCUIT(name) \
void show_##name(void) NONBANKED { \
    uint8_t saved = CURRENT_BANK; map_bank=BANK(name); SWITCH_ROM(map_bank); \
    map_data=name##_map;attributes=name##_map_attributes; \
    set_bkg_palette(0, name##_PALETTE_COUNT, name##_palettes); \
    set_bkg_data(0, name##_TILE_COUNT, name##_tiles); \
    set_bkg_submap_attributes(0,0,32,32,attributes,76); \
    set_bkg_submap(0,0,32,32,map_data,76); SWITCH_ROM(saved); \
}
CIRCUIT(park)
CIRCUIT(azure)
CIRCUIT(canyon)
static uint8_t signals_first_tile, signals_first_palette;
void load_signals(uint16_t first_tile, uint16_t first_palette) NONBANKED {
    uint8_t saved=CURRENT_BANK; SWITCH_ROM(BANK(signals));
    if(first_tile<=244 && first_palette<=7){signals_first_tile=first_tile;signals_first_palette=first_palette;
        set_sprite_palette(first_palette,signals_PALETTE_COUNT,signals_palettes);
        set_sprite_data(first_tile,signals_TILE_COUNT,signals_tiles);SPRITES_8x16;}
    SWITCH_ROM(saved);
}
void show_signals(uint16_t frame,uint8_t first,uint8_t x,uint8_t y) NONBANKED {
    uint8_t saved=CURRENT_BANK;SWITCH_ROM(BANK(signals));
    if(first<=34)hide_sprites_range(first+move_metasprite_ex(signals_metasprites[frame],signals_first_tile,signals_first_palette,first,x,y),first+6);
    SWITCH_ROM(saved);
}
static void strip(uint8_t x,uint8_t y,uint8_t w,uint8_t h){
    uint8_t saved=CURRENT_BANK;SWITCH_ROM(map_bank);
    set_bkg_submap_attributes(x,y,w,h,attributes,76);
    set_bkg_submap(x,y,w,h,map_data,76);SWITCH_ROM(saved);
}
void starting_grid(void){
    if(circuit==2)show_canyon();else if(circuit)show_azure();else show_park();
    cam_x=40;cam_y=288;col=5;row=36;
    strip(col,row,21,18);move_bkg(cam_x,cam_y);
    show_signals(0,8,88,24);
}
static int16_t approach(int16_t v,int16_t target,int16_t max){
    if(target<0)target=0;
    if(target>max)target=max;
    if(target>v+4)return v+4;
    if(target<v-4)return v-4;
    return target;
}
void camera(int16_t x,int16_t y){
    uint8_t c,r;
    cam_x=approach(cam_x,x-80,447);cam_y=approach(cam_y,y-64,495);
    c=cam_x>>3;r=cam_y>>3;
    if(c>col)strip(++col+20,row,1,18);
    else if(c<col)strip(--col,row,1,18);
    if(r>row)strip(col,++row+17,21,1);
    else if(r<row)strip(col,--row,21,1);
}
void draw_car(uint8_t n,uint8_t h,int16_t x,int16_t y){
    x-=cam_x;y-=cam_y;
    if(x<=-8||x>=168||y<=-8||y>=128){hide_sprites_range(n<<1,(n+1)<<1);return;}
    x+=8;y+=16;h=(uint8_t)(h+8)>>4;
    if(!n)show_scarlet(h,0,x,y);
    else if(n==1)show_cobalt(h,2,x,y);
    else if(n==2)show_sunburst(h,4,x,y);
    else show_mint(h,6,x,y);
}
