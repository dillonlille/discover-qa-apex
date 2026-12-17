#include <gb/gb.h>
#include <gb/cgb.h>
#include <gbdk/incbin.h>
#include <gb/metasprites.h>
#include "field.h"
#include "view.h"
#include "panel.h"
INCBIN_EXTERN(park_line)
INCBIN_EXTERN(park_surface)
INCBIN_EXTERN(azure_line)
INCBIN_EXTERN(azure_surface)
INCBIN_EXTERN(canyon_line)
INCBIN_EXTERN(canyon_surface)
static int16_t LENGTH, FINISH, QUARTER, half_lap;
static uint8_t route_bank,surface_bank;
static const uint16_t *surface;
uint8_t circuit;
enum { TITLE, LIGHTS, DRIVE, PAUSE, FLAG, CUP };
uint8_t race_state,heading,speed,lap,position,sector,grass,wrong,clock_ticks;
uint16_t px,py,fx,fy,elapsed,station;
int16_t progress[4];
uint8_t ranking[4];
uint8_t points[4],standings[4];
static const uint8_t awards[]={5,3,2,1};
static uint8_t speed_ai[4],fract[4];
static uint16_t line_index[4];
static int8_t lane[4];
static uint8_t before_pause;
static const uint8_t pace[]={0,114,104,94};
static const int8_t lines[]={0,-16,16,0};
static int8_t yield_to[4];
static const int8_t sine[]={0,6,12,19,24,30,36,41,45,49,53,56,59,61,63,64,64,64,63,61,59,56,53,49,45,41,36,30,24,19,12,6,0,-6,-12,-19,-24,-30,-36,-41,-45,-49,-53,-56,-59,-61,-63,-64,-64,-64,-63,-61,-59,-56,-53,-49,-45,-41,-36,-30,-24,-19,-12,-6,0,6,12,19,24,30,36,41,45,49,53,56,59,61,63,64};
typedef struct {uint16_t x,y;uint8_t angle;} Node;
static const Node *route;
#define NODE(i) (route+(i))
#define SELECT_ROUTE(name,len) do { \
    route_bank=BANK(name##_line);surface_bank=BANK(name##_surface); \
    route=(const Node *)name##_line;surface=(const uint16_t *)name##_surface;LENGTH=len; \
} while(0)
static uint8_t dir(uint8_t a){return (uint8_t)(a+2)>>2;}
static int16_t component(int8_t unit,int16_t length){return ((int16_t)unit*length)>>6;}

static void render(void){
    uint8_t i,saved=CURRENT_BANK;
    draw_car(0,heading,px,py);
    SWITCH_ROM(route_bank);
    for(i=1;i<4;i++){
        const Node *node=NODE(line_index[i]);uint8_t h=node->angle,k=dir(h);
        int8_t offset=lane[i];
        int16_t gap=(int16_t)line_index[i]-station;
        int16_t x,y;
        if(progress[i]>=FINISH){hide_sprites_range(i<<1,(i+1)<<1);continue;}
        if(gap>half_lap)gap-=LENGTH;
        if(gap< -half_lap)gap+=LENGTH;
        /* Rivals pick a side on approach and hold it until both wings are clear. */
        if(elapsed>12 && gap>-38 && gap<38){
            int16_t cross=component(sine[k+16],(int16_t)px-node->x)+component(sine[k],(int16_t)py-node->y);
            if(!yield_to[i] && cross>offset-17 && cross<offset+17)
                yield_to[i]=(cross>offset || cross>13)?-1:1;
            if(yield_to[i]){
                int16_t target=cross+yield_to[i]*18;
                if(target>29)target=29;
                if(target< -29)target=-29;
                if(offset<target)++offset;else if(offset>target)--offset;
            }
        }else if(elapsed){
            yield_to[i]=0;
            if(!(elapsed&3)){if(offset<lines[i])++offset;else if(offset>lines[i])--offset;}
        }
        lane[i]=offset;
        x=node->x+component(sine[k+16],offset);
        y=node->y+component(sine[k],offset);
        draw_car(i,h,x,y);
    }
    SWITCH_ROM(saved);
}
static void grid(void){
    uint8_t i;
    DISPLAY_OFF; HIDE_WIN; VBK_REG=0;
    if(circuit==2)SELECT_ROUTE(canyon,1920);
    else if(circuit)SELECT_ROUTE(azure,1384);
    else SELECT_ROUTE(park,1424);
    FINISH=3*LENGTH;QUARTER=LENGTH>>2;half_lap=LENGTH>>1;
    race_state=LIGHTS;clock_ticks=120;elapsed=0;
    heading=speed=grass=wrong=sector=0;lap=1;position=4;
    px=136;py=391;fx=px<<6;fy=py<<6;
    progress[0]=-75;station=LENGTH-75;
    for(i=1;i<4;i++){
        progress[i]=1-19*i;line_index[i]=LENGTH+progress[i];
        speed_ai[i]=fract[i]=yield_to[i]=0;lane[i]=(i==2)?16:-16;
    }
    starting_grid();dash_init();dash(1,4,0,1);render();
    SHOW_BKG;SHOW_SPRITES;DISPLAY_ON;tone(1748);
}
static void advance_ai(void){
    uint8_t i;
    for(i=1;i<4;i++){
        uint8_t step;
        if(progress[i]>=FINISH)continue;
        uint8_t target=pace[i];
        if(circuit==2){
            uint16_t s=line_index[i];
            if((s>=152 && s<370)||(s>=496 && s<714)||(s>=800 && s<1018))target-=16;
        }
        if(speed_ai[i]<target)speed_ai[i]+=2;
        else if(speed_ai[i]>target)speed_ai[i]-=2;
        fract[i]+=speed_ai[i];step=fract[i]>>6;fract[i]&=63;
        line_index[i]+=step;if(line_index[i]>=LENGTH)line_index[i]-=LENGTH;
        progress[i]+=step;
        if(progress[i]>=FINISH){progress[i]=FINISH;line_index[i]=0;}
        if(i==3 && elapsed<=60 && lane[i]<0 && !(elapsed&3))++lane[i];
    }
}
static void drive(uint8_t keys){
    uint8_t k,delta,road_dir,save=CURRENT_BANK;
    uint16_t cell,s;int16_t diff;
    if(keys&J_B)speed=speed>5?speed-5:0;
    else if(keys&J_A)speed=speed<126?speed+2:128;
    else if(speed)--speed;
    if(grass && speed>44)speed=speed>51?speed-7:44;
    if(keys&J_LEFT)--heading;
    else if(keys&J_RIGHT)++heading;
    else {
        /* Settle a nearly straight wheel without taking corners for the driver. */
        delta=heading&63;
        if(delta && delta<=10)--heading;
        else if(delta>=54)++heading;
    }
    k=dir(heading);fx+=component(sine[k],speed);fy-=component(sine[k+16],speed);
    px=fx>>6;py=fy>>6;
    SWITCH_ROM(surface_bank);
    cell=surface[(py>>3)*76+(px>>3)];
    grass=(cell&0x1000)!=0;s=cell&0xfff;
    /* Resolve the timing line to the pixel, not just the containing tile. */
    if(s<100 || s>LENGTH-100)s=py<=316?316-py:LENGTH+316-py;
    SWITCH_ROM(route_bank);
    road_dir=NODE(s)->angle;
    if(cell&0x2000){
        /* Outside the grass strip, bounce back toward asphalt before the stands. */
        int8_t offset=(cell&0x4000)?40:-40;
        k=dir(road_dir);px=NODE(s)->x+component(sine[k+16],offset);py=NODE(s)->y+component(sine[k],offset);
        fx=px<<6;fy=py<<6;speed=32;heading=road_dir+(offset>0?-15:15);
    }
    SWITCH_ROM(save);
    delta=heading-road_dir;wrong=(delta>76 && delta<180);
    diff=(int16_t)s-(int16_t)station;
    if(diff>half_lap)diff-=LENGTH;
    if(diff< -half_lap)diff+=LENGTH;
    station=s;
    /* A tile on the inner lip of a hairpin spans more stations than on a straight. */
    progress[0]+=diff;
    if(progress[0]< (lap-2)*LENGTH)progress[0]+=LENGTH;
    if(sector==0 && progress[0]>=(lap-1)*LENGTH+QUARTER)sector=1;
    if(sector==1 && progress[0]>=(lap-1)*LENGTH+2*QUARTER)sector=2;
    if(sector==2 && progress[0]>=(lap-1)*LENGTH+3*QUARTER)sector=3;
    if(sector==3 && progress[0]>=lap*LENGTH){
        if(lap<3){++lap;sector=0;tone(1923);}else race_state=FLAG;
    }
}
static void finish(void){
    uint8_t i,j;
    progress[0]=FINISH;
    for(i=0;i<4;i++){
        j=i;while(j && (progress[ranking[j-1]]<progress[i] || (i && progress[ranking[j-1]]==progress[i] && !ranking[j-1]))){ranking[j]=ranking[j-1];--j;}
        ranking[j]=i;
    }
    /* Stable insertion in race order keeps the final-round winner of each points tie ahead. */
    for(i=0;i<4;i++){
        uint8_t id=ranking[i];
        points[id]+=awards[i];
        j=i;
        while(j && points[standings[j-1]]<points[id]){standings[j]=standings[j-1];--j;}
        standings[j]=id;
    }
    DISPLAY_OFF;HIDE_SPRITES;NR22_REG=0;results(ranking,0);DISPLAY_ON;clock_ticks=0;
}
static void new_cup(void){
    circuit=0;
    for(uint8_t i=0;i<4;++i)points[i]=standings[i]=0;
    grid();
}
static void tick(uint8_t keys){
    uint8_t k,i,look,info;
    elapsed++;advance_ai();drive(keys);
    position=1;for(i=1;i<4;i++)if(progress[i]>progress[0] || progress[i]>=FINISH)++position;
    if(race_state==FLAG){finish();return;}
    motor(speed,0);
    k=dir(heading);look=12+(speed>>3);
    camera(px+component(sine[k],look),py-component(sine[k+16],look));
    render();
    info=wrong?3:grass?4:elapsed<36?5:0;
    dash(lap,position,speed,info);
}
void main(void){
    uint8_t held,last=0,pressed;
    cpu_fast();DISPLAY_OFF;HIDE_WIN;HIDE_SPRITES;
    NR52_REG=0x80;NR50_REG=0x77;NR51_REG=0xff;
    load_field();load_signals(80,4);show_charge();race_state=TITLE;
    SHOW_BKG; DISPLAY_ON;
    for(;;){
        vsync();if(race_state==DRIVE)move_bkg(cam_x,cam_y);
        held=joypad();pressed=held&~last;last=held;
        if(race_state==TITLE){if(pressed&J_START)new_cup();continue;}
        if(race_state==FLAG || race_state==CUP){
            if(clock_ticks<80)fanfare(clock_ticks++);
            if((pressed&J_START) && clock_ticks>20){
                if(race_state==CUP)new_cup();
                else if(circuit<2){++circuit;grid();}
                else {
                    DISPLAY_OFF;results(standings,1);DISPLAY_ON;
                    race_state=CUP;clock_ticks=0;
                }
            }
            continue;
        }
        if(pressed&J_START){
            if(race_state==PAUSE){race_state=before_pause;if(race_state==DRIVE)motor(speed,1);dash(lap,position,speed,race_state==LIGHTS?1:0);}
            else {before_pause=race_state;race_state=PAUSE;NR22_REG=0;NR12_REG=0;dash(lap,position,speed,2);}
            continue;
        }
        if(race_state==LIGHTS){
            if(!--clock_ticks){hide_sprites_range(8,14);race_state=DRIVE;tone(1923);motor(0,1);dash(1,4,0,5);}
            else if(clock_ticks==80||clock_ticks==40)tone(1748);
        }else if(race_state==DRIVE)tick(held);
    }
}
