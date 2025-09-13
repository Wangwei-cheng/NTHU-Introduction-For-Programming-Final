#include "yellow.h"
#define PI acos(-1.0)
#define YELLOW_MAX 1000
// the state of yellow
// the state of Boss
enum {STOP = 0, MOVE, ATK};
typedef struct Character
{
    int x, y; // the position of image
    int width, height; // the width and height of image
    float angle;
    bool dir; // left: false, right: true
    int state; // the state of Boss
    ALLEGRO_BITMAP *img_amo_yellow;
    bool active;
}Character;

Character yellow[YELLOW_MAX][20];
int c = 0 ;

void yellow_init(){
    //printf("%d\n", c);
    if(c >= YELLOW_MAX)    return;
    for(int i=1;i<=16;i++){
        if(i<=8) yellow[c][i].img_amo_yellow = al_load_bitmap("./image/02.png");
        if(i>8) yellow[c][i].img_amo_yellow = al_load_bitmap("./image/10.png");

        yellow[c][i].width = al_get_bitmap_width(yellow[c][i].img_amo_yellow);
        yellow[c][i].height = al_get_bitmap_height(yellow[c][i].img_amo_yellow);
        yellow[c][i].x = boss_x+80;
        yellow[c][i].y = boss_y+50;
        yellow[c][i].angle = PI*(i%8)/4;
        yellow[c][i].active = true;

        c++;
    }
}

void yellow_update(){
    float accerl=0.01   ;
    for(int i = 0; i < c; i++){
        for(int j=1;j<=8;j++){
            if(yellow[i][j].active){
                yellow[i][j].angle+=accerl;
                yellow[i][j].x+=5*cos(yellow[i][j].angle);
                yellow[i][j].y+=5*sin(yellow[i][j].angle);
                if(yellow[i][j].x > WIDTH || yellow[i][j].y > HEIGHT)
                    yellow[i][j].active = false;
            }
        }
        for(int j=9;j<=16;j++){
            if(yellow[i][j].active){
                yellow[i][j].angle-=accerl;
                yellow[i][j].x+=5*cos(yellow[i][j].angle);
                yellow[i][j].y+=5*sin(yellow[i][j].angle);
                if(yellow[i][j].x > WIDTH || yellow[i][j].y > HEIGHT)
                    yellow[i][j].active = false;
            }
        }
    }
}

void yellow_draw(){
    for(int i = 0; i < c; i++){
        for(int j=1;j<=16;j++){
            if(yellow[i][j].active){
                al_draw_bitmap(yellow[i][j].img_amo_yellow, yellow[i][j].x, yellow[i][j].y, 0);
                if(pow(yellow[i][j].x-location_chara_x,2)+pow(yellow[i][j].y-location_chara_y,2)<=1){
                   character_attacked(1.0);

                }
            }
        }
    }
}

void yellow_destroy(){
    for(int i = 0; i < c; i++){
        for(int j=0;j<20;j++){
            al_destroy_bitmap(yellow[i][j].img_amo_yellow);
        }
    }
    c = 0;
}

