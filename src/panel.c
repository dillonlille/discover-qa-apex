#pragma bank 255
#include <gb/cgb.h>
#include "panel.h"
/* Console lettering: two inks on a dark field. */
#define ROW(a,b,c,d,e,f,g) a*4,b*4,c*4,d*4,e*4,f*4,g*4,0
static const uint8_t typeface[]={
 ROW(0,0,0,0,0,0,0),ROW(1,1,2,4,8,16,16),ROW(14,27,27,27,27,27,14),ROW(6,14,6,6,6,6,15),ROW(30,3,3,14,24,24,31),ROW(30,3,3,14,3,3,30),ROW(3,7,15,27,31,3,3),ROW(31,24,24,30,3,3,30),ROW(14,24,24,30,27,27,14),ROW(31,3,3,6,12,12,12),ROW(14,27,27,14,27,27,14),ROW(14,27,27,15,3,3,14),
 ROW(14,27,27,31,27,27,27),ROW(30,27,27,30,27,27,30),ROW(15,24,24,24,24,24,15),ROW(30,27,27,27,27,27,30),ROW(31,24,24,30,24,24,31),ROW(31,24,24,30,24,24,24),ROW(15,24,24,27,27,27,15),ROW(27,27,27,31,27,27,27),ROW(15,6,6,6,6,6,15),ROW(7,3,3,3,3,27,14),ROW(27,27,30,28,30,27,27),ROW(24,24,24,24,24,24,31),ROW(17,27,31,31,21,17,17),ROW(17,25,29,31,23,19,17),ROW(14,27,27,27,27,27,14),ROW(30,27,27,30,24,24,24),ROW(14,27,27,27,31,14,3),ROW(30,27,27,30,28,30,27),ROW(15,24,24,14,3,3,30),ROW(31,31,12,12,12,12,12),ROW(27,27,27,27,27,27,14),ROW(27,27,27,27,27,14,4),ROW(17,17,21,31,31,27,17),ROW(27,27,14,4,14,27,27),ROW(27,27,27,14,4,4,4),ROW(31,3,6,12,24,24,31),
 240,240,240,240,15,15,15,15,ROW(6,6,6,6,6,0,6),0,0,31,62,124,248,0,0
};
static const palette_color_t ink[]={RGB(2,3,6),RGB(6,8,13),RGB(31,26,7),RGB(31,31,28)};
static const uint8_t arrow[]={0x30,0x18,0x0c,0x06,0x0c,0x18,0x30,0};
extern uint16_t station;
extern uint8_t circuit;
static const uint8_t left_arrow[]={0x0c,0x18,0x30,0x60,0x30,0x18,0x0c,0};
static uint8_t old_state, old_pos, old_lap,old_speed,old_cue;
static void say(uint8_t x,uint8_t y,const char *s,uint8_t gold){
    while(*s){uint8_t c=*s++,t=0;
        if(c>='A')t=c-'A'+12;else if(c>='/' && c<='9')t=c-'/'+1;else if(c=='#')t=38;else if(c=='!')t=39;else if(c=='-')t=40;
        set_win_tile_xy(x++,y,t+gold);
    }
}
static void band(uint8_t y){for(uint8_t i=0;i<20;i++)set_win_tile_xy(i,y,(i&1)?102:38);}
static void clear_panel(void){
    set_bkg_palette(7,1,ink);
    VBK_REG=1;
    set_1bpp_colors(3,0);set_bkg_1bpp_data(0,41,typeface);
    set_1bpp_colors(2,0);set_bkg_1bpp_data(64,41,typeface);
    set_bkg_1bpp_data(105,1,arrow);old_cue=255;
    set_bkg_1bpp_data(106,1,left_arrow);
    set_1bpp_colors(1,0);set_bkg_1bpp_data(40,1,typeface+320);
    fill_win_rect(0,0,20,18,0x8f);
    VBK_REG=0;fill_win_rect(0,0,20,18,0);
    SHOW_WIN;
}
void dash_init(void) BANKED {
    clear_panel();move_win(7,128);old_state=old_pos=old_lap=old_speed=255;
    say(0,1,"#LAP",64);say(6,1,"/3",0);say(12,1,"POS",64);say(17,1,"/4",0);say(19,1,"#",64);
}
void dash(uint8_t lap,uint8_t pos,uint8_t speed,uint8_t status) BANKED {
    uint16_t s=station;
    uint8_t cue;
    if(circuit==0){
        if(s>=712)s-=712;
        if(s>=370)s-=332;
        cue=(s>=84 && s<236)?105:0;
    }else if(circuit==1){
        if(s>=424 && s<572)cue=106;
        else cue=((s>=84 && s<406)||(s>=572 && s<712)||(s>=740 && s<892)||(s>=1080 && s<1232))?105:0;
    }else{
        if(s>=460 && s<704)cue=106;
        else cue=((s>=116 && s<360)||(s>=764 && s<1008)||(s>=1260 && s<1396)||(s>=1616 && s<1752))?105:0;
    }
    if(status==3)cue=0;
    if(old_cue!=cue){set_win_tile_xy(9,1,cue);set_win_tile_xy(10,1,cue);old_cue=cue;}
    if(old_lap!=lap){set_win_tile_xy(5,1,lap+2);old_lap=lap;}
    if(old_pos!=pos){set_win_tile_xy(16,1,pos+2);old_pos=pos;}
    if(old_state!=status){
        old_state=status;old_speed=255;fill_win_rect(0,0,20,1,0);
        switch(status){
        case 1:if(!circuit)say(2,0,"// CLOVER PARK //",64);else say(2,0,circuit==1?"// PORT AZURE //":" // RED MESA //",64);break;
        case 2:say(4,0,"// PAUSED //",64);break;
        case 3:say(5,0,"WRONG WAY!",64);break;
        case 4:say(5,0,circuit==2?"ON SAND":"ON GRASS",64);break;
        case 5:say(6,0,"// GO! //",64);break;
        default:say(0,0,"--------------------",0);break;
        }
    }
    if(!status && old_speed!=speed){
        uint8_t n=(speed+(speed>>2))>>3;
        if(n)fill_win_rect(0,0,n,1,104);
        if(n<20)fill_win_rect(n,0,20-n,1,40);
        old_speed=speed;
    }
}
static const char * const names[]={"SCARLET","COBALT","SUNBURST","MINT"};
extern uint8_t points[4];
static const char * const venues[]={"CLOVER PARK","PORT AZURE","RED MESA"};
void results(uint8_t *order,uint8_t final) BANKED {
    uint8_t i; clear_panel();move_win(7,0);band(0);band(17);
    if(final){
        say(3,2,"APEX SPRINT GP",64);
        say(3,4,order[0]?"FINAL STANDINGS":" CUP CHAMPION!",0);
        say(1,6,"POS  DRIVER   PTS",64);
    }else{
        say(2,2,venues[circuit],64);set_win_tile_xy(15,2,67+circuit);say(16,2,"/3",64);
        say(order[0]?3:6,4,order[0]?"RACE COMPLETE":"YOU WIN!",0);
        say(1,6,"POS DRIVER   GP CUP",64);
    }
    for(i=0;i!=4;i++){
        uint8_t row=8+(i<<1), col=order[i]?0:64;
        uint8_t value=points[order[i]],x=final?16:18;
        set_win_tile_xy(2,row,3+i+col);say(5,row,names[order[i]],col);
        if(!final)set_win_tile_xy(14,row,col+(i==0?7:6-i));
        if(value>=10){set_win_tile_xy(x-1,row,col+3);value-=10;}
        set_win_tile_xy(x,row,col+2+value);
    }
    if(final)say(3,16,"START  NEW CUP",64);
    else say(2,16,circuit==2?"START  STANDINGS":"START  NEXT RACE",64);
}
