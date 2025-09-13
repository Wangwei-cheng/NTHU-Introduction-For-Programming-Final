#include "purple.h"
#define PI acos(-1.0)
#define PURPLE_MAX 1000
// the state of purple
// the state of Boss
enum {STOP = 0, MOVE, ATK};
typedef struct Character
{
    int x, y; // the position of image
    int width, height; // the width and height of image
    bool dir; // left: false, right: true
    int state; // the state of Boss
    ALLEGRO_BITMAP *img_amo_purple;
    ALLEGRO_SAMPLE_INSTANCE *amo_purple_Sound;
    int anime; // counting the time of animation
    int anime_time; // indicate how long the animation
    bool active;
}Character;

Character purple[PURPLE_MAX][10];
int cur = 0;

void purple_init(){
    if(cur >= PURPLE_MAX)    return;
    for(int i=1;i<=8;i++){
        purple[cur][i].img_amo_purple = al_load_bitmap("./image/05.png");

        purple[cur][i].width = al_get_bitmap_width(purple[cur][i].img_amo_purple);
        purple[cur][i].height = al_get_bitmap_height(purple[cur][i].img_amo_purple);
        purple[cur][i].x = boss_x;
        purple[cur][i].y = boss_y;
        purple[cur][i].active = true;

        cur++;
    }
}

void purple_update(){
    for(int i = 0; i < cur; i++){
        for(int j=1;j<=8;j++){
            if(purple[i][j].active){
                purple[i][j].x+=5*cos(PI*j/4);
                purple[i][j].y+=5*sin(PI*j/4);
                if(purple[i][j].x > WIDTH || purple[i][j].y > HEIGHT)
                    purple[i][j].active = false;
            }
        }
    }
}

void purple_draw(){
    for(int i = 0; i < cur; i++){
        for(int j=1;j<=8;j++){
            if(purple[i][j].active){
                if( j>=3 && j<=6) al_draw_bitmap(purple[i][j].img_amo_purple, purple[i][j].x, purple[i][j].y, ALLEGRO_FLIP_HORIZONTAL);
                else al_draw_bitmap(purple[i][j].img_amo_purple, purple[i][j].x, purple[i][j].y, 0);
                 if(pow(purple[i][j].x-location_chara_x,2)+pow(purple[i][j].y-location_chara_y,2)<=1){
                   character_attacked(1.0);
                }
            }
        }
    }
}

void purple_destroy(){
    for(int i = 0; i < cur; i++){
        for(int j=0;j<10;j++){
            al_destroy_bitmap(purple[i][j].img_amo_purple);
        }
    }
    cur = 0;
}

