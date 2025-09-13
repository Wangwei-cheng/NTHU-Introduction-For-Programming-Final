#include "bullet.h"
#define MAX_SIZE_BULLET 1000

// the state of Boss
enum {STOP = 0, MOVE, ATK,ATK2};
typedef struct _bullet
{
    double x, y; // the position of image
    int width, height; // the width and height of image
    double moveX, moveY;
    double speed;
    int state; // the state of bullet
    ALLEGRO_BITMAP *img_idle;
    ALLEGRO_BITMAP *img_move[4];
    ALLEGRO_BITMAP *img_atk[4];
    ALLEGRO_BITMAP *img_atk2[4];
    ALLEGRO_BITMAP *img_amo_purple[4];
    ALLEGRO_SAMPLE_INSTANCE *atk_Sound;
    int anime; // counting the time of animation
    int anime_time; // indicate how long the animation
    bool active;
}Bullet;

Bullet bullet[MAX_SIZE_BULLET];
int curr = 0;

void bullet_init(int initX, int initY){

    if(curr >= MAX_SIZE_BULLET)    return;
    //printf("%d %d %d\n",curr,initX,initY);
    bullet[curr].img_idle = al_load_bitmap("./image/snowball.png");
    bullet[curr].width = al_get_bitmap_width(bullet[curr].img_idle);
    bullet[curr].height = al_get_bitmap_height(bullet[curr].img_idle);
    bullet[curr].x = initX;
    bullet[curr].y = initY;
    bullet[curr].speed = 5;
    double dx = (location_chara_x+35) - initX;
    double dy = (location_chara_y+50) - initY;
    double r = sqrt(dx*dx + dy*dy);
    bullet[curr].moveX = dx / r;
    bullet[curr].moveY = dy / r;
    bullet[curr].active = true;
     //printf("%d\n",curr);
    curr++;

    // initial the animation component
    //Boss.state = STOP;
    //Boss.anime = 0;
    //Boss.anime_time = 30;
}

void bullet_update(){
    for(int i = 0; i < curr; i++){
        if(bullet[i].active){
            bullet[i].x += bullet[i].speed * bullet[i].moveX;
            bullet[i].y += bullet[i].speed * bullet[i].moveY;
            if(bullet[i].x > WIDTH || bullet[i].y > HEIGHT){
                bullet[i].active = false;
            }
        }
    }
}

void bullet_draw(){
    for(int i = 0; i < curr; i++){
        if(bullet[i].active){
            al_draw_bitmap(bullet[i].img_idle, bullet[i].x, bullet[i].y, 0);
            if(pow(bullet[i].x-(location_chara_x+35),2)+pow(bullet[i].y-(location_chara_y+50),2)<=1600){
                   character_attacked(1.0);
            }
        }
    }
}

void bullet_destroy(){
    for(int i = 0; i < curr; i++){
        al_destroy_bitmap(bullet[i].img_idle);
    }
    curr = 0;
}
