#include "npc1.h"
#define max(x,y) ((x)>(y)?(x):(y))
#define NPC1_SPEED 2
// the state of npc1[k]
enum {STOP = 0, MOVE, ATK};
typedef struct
{
    int x, y; // the position of image
    int width, height; // the width and height of image
    bool dir; // left: false, right: true
    int state; // the state of npc1[k]
    ALLEGRO_BITMAP *img_move[2];
    ALLEGRO_BITMAP *img_atk[10];
    ALLEGRO_BITMAP *img_dead[10];
    ALLEGRO_SAMPLE_INSTANCE *atk_Sound;
    int anime; // counting the time of animation
    int anime_time; // indicate how long the animation
    bool dead;
    int life;
    int speed;
    double atk_value;
}NPC1;

NPC1 npc1[10];
int npc1_amount = 8;
//int number_npc1[k];
clock_t action_time = 1000, last_actTime = 0, curr_actTime;

ALLEGRO_SAMPLE *sample_npc1[10];
int npc1_position[8][2] = {{100,100},{300,120},{600,450},{120,500},{300,400},{850,120},{850,140},{1020,300}};

void npc1_init(){
    for(int k=0; k<npc1_amount; k++){
        // load npc1[k] images
        for(int i = 1 ; i <= 2 ; i++){
            char temp[50];
            sprintf( temp, "./image/NPC1_move%d.png", i );
            npc1[k].img_move[i-1] = al_load_bitmap(temp);
        }
        for(int i = 1 ; i <= 7 ; i++){
            char temp[50];
            sprintf( temp, "./image/NPC1_atk%d.png", i );
            npc1[k].img_atk[i-1] = al_load_bitmap(temp);
        }
        for(int i = 1 ; i <= 3 ; i++){
            char temp[50];
            sprintf( temp, "./image/NPC1_dead%d.png", i );
            npc1[k].img_dead[i-1] = al_load_bitmap(temp);
        }

        // load effective sound
        sample_npc1[k] = al_load_sample("./sound/atk_sound.wav");
        npc1[k].atk_Sound  = al_create_sample_instance(sample_npc1[k]);
        al_set_sample_instance_playmode(npc1[k].atk_Sound, ALLEGRO_PLAYMODE_ONCE);
        al_attach_sample_instance_to_mixer(npc1[k].atk_Sound, al_get_default_mixer());

        // initial the geometric information of npc1[k]
        npc1[k].width = al_get_bitmap_width(npc1[k].img_move[0]);
        npc1[k].height = al_get_bitmap_height(npc1[k].img_move[0]);
        npc1[k].x = npc1_position[k][0];
        npc1[k].y = npc1_position[k][1];
        npc1[k].dir = false;

        // initial the animation component
        npc1[k].state = STOP;
        npc1[k].anime = 0;
        npc1[k].anime_time = 30;

        npc1[k].dead = false;
        npc1[k].life = 10;
        npc1[k].speed = NPC1_SPEED;
        npc1[k].atk_value = 0.5;
    }
}

void npc1_process(ALLEGRO_EVENT event){
    for(int k=0; k<npc1_amount;k++){
        if(npc1[k].dead)   continue;
        // process the animation
        if( event.type == ALLEGRO_EVENT_TIMER ){
            if( event.timer.source == fps ){
                npc1[k].anime++;
                npc1[k].anime %= npc1[k].anime_time;
            }
        // process the keyboard event
        }else if( event.type == ALLEGRO_EVENT_KEY_DOWN ){
            key_state[event.keyboard.keycode] = true;
            npc1[k].anime = 0;
        }else if( event.type == ALLEGRO_EVENT_KEY_UP ){
            key_state[event.keyboard.keycode] = false;
        }
    }
}

void npc1_action(){
    curr_actTime = clock();
    if(curr_actTime - last_actTime > action_time){
        last_actTime = curr_actTime;
        for(int k = 0; k < npc1_amount; k++){
            int ran = rand();
            if(ran%2){
                npc1[k].speed = 0;
            }
            else{
                npc1[k].speed = NPC1_SPEED;
            }
        }
    }
}

int dis(int a, int b){
    return max(a-b,b-a);
}
void npc1_update(){
    npc1_action();
    for(int k=0; k<npc1_amount; k++){
        if(npc1[k].dead)   continue;
        // use the idea of finite state machine to deal with different state
        if( npc1[k].x-location_chara_x>=50){//left
            npc1[k].dir = false;
            if(map[npc1[k].x-npc1[k].speed][npc1[k].y]!=1) npc1[k].x -= npc1[k].speed;
            npc1[k].state = MOVE;
        }else if(npc1[k].x-location_chara_x<=5){//right
            npc1[k].dir = true;
            if(map[npc1[k].x+npc1[k].speed][npc1[k].y]!=1) npc1[k].x += npc1[k].speed;
            npc1[k].state = MOVE;
        }
        if( npc1[k].y-location_chara_y>=30 ){//up
            if(map[npc1[k].x][npc1[k].y-npc1[k].speed]!=1) npc1[k].y -= npc1[k].speed;
            npc1[k].state = MOVE;
        }else if(npc1[k].y-location_chara_y<=0){//down
            if(map[npc1[k].x][npc1[k].y+npc1[k].speed]!=1) npc1[k].y += npc1[k].speed;
            npc1[k].state = MOVE;
        }
        if( dis(npc1[k].x,location_chara_x)<71 && dis(npc1[k].y,location_chara_y)<100){
            npc1[k].state = ATK;
            if(dis(npc1[k].x,location_chara_x)<30 && dis(npc1[k].y,location_chara_y)<50){
                character_attacked(npc1[k].atk_value);
                //character_dead();
            }
        }else if( npc1[k].anime == npc1[k].anime_time-1 ){
            npc1[k].anime = 0;
            npc1[k].state = STOP;
        }else if ( npc1[k].anime == 0 ){
            npc1[k].state = STOP;
        }
        location_npc1_x[k] = npc1[k].x;
        location_npc1_y[k] = npc1[k].y;
    }
}
void npc1_draw(){
    for(int k=0; k<npc1_amount; k++){
        if(npc1[k].dead == true) {continue;
        }
        // with the state, draw corresponding image
        if( npc1[k].state == STOP ){
            if( npc1[k].dir )
                al_draw_bitmap(npc1[k].img_move[0], npc1[k].x, npc1[k].y, 0);
            else
                al_draw_bitmap(npc1[k].img_move[0], npc1[k].x, npc1[k].y, ALLEGRO_FLIP_HORIZONTAL);
        }else if( npc1[k].state == MOVE ){
            if( npc1[k].dir ){
                if( npc1[k].anime < npc1[k].anime_time/2 ){
                    al_draw_bitmap(npc1[k].img_move[0], npc1[k].x, npc1[k].y, 0);
                }else{
                    al_draw_bitmap(npc1[k].img_move[1], npc1[k].x, npc1[k].y, 0);
                }
            }else{
                if( npc1[k].anime < npc1[k].anime_time/2 ){
                    al_draw_bitmap(npc1[k].img_move[0], npc1[k].x, npc1[k].y, ALLEGRO_FLIP_HORIZONTAL);
                }else{
                    al_draw_bitmap(npc1[k].img_move[1], npc1[k].x, npc1[k].y, ALLEGRO_FLIP_HORIZONTAL);
                }
            }
        }else if( npc1[k].state == ATK ){
            int base = npc1[k].anime_time/6;
            if( npc1[k].dir ){
                al_draw_bitmap(npc1[k].img_atk[npc1[k].anime/base], npc1[k].x, npc1[k].y, 0);
                /*
                if( npc1[k].anime < npc1[k].anime_time/2 ){
                    al_draw_bitmap(npc1[k].img_atk[0], npc1[k].x, npc1[k].y, ALLEGRO_FLIP_HORIZONTAL);
                }else{
                    al_draw_bitmap(npc1[k].img_atk[1], npc1[k].x, npc1[k].y, ALLEGRO_FLIP_HORIZONTAL);
                    al_play_sample_instance(npc1[k].atk_Sound);
                }
                */
            }else{
                al_draw_bitmap(npc1[k].img_atk[npc1[k].anime/base], npc1[k].x, npc1[k].y, ALLEGRO_FLIP_HORIZONTAL);
                /*
                if( npc1[k].anime < npc1[k].anime_time/2 ){
                    al_draw_bitmap(npc1[k].img_atk[0], npc1[k].x, npc1[k].y, 0);
                }else{
                    al_draw_bitmap(npc1[k].img_atk[1], npc1[k].x, npc1[k].y, 0);
                    al_play_sample_instance(npc1[k].atk_Sound);
                */
            }
        }
    }
}

void npc1_attacked(int damage,int index){
    npc1[index].life -= damage;
    if(npc1[index].life <= 0)  {
        /*
        for(int i=1; i<=3;i++){
             al_draw_bitmap(npc1[k].img_dead[i], npc1[k].x, npc1[k].y, ALLEGRO_FLIP_HORIZONTAL);
        }
        */
        npc1[index].dead = true;
   }
}
void npc1_destory(){
    for(int k=0; k<npc1_amount; k++){
        for(int i=0; i<7; i++){
            al_destroy_bitmap(npc1[k].img_atk[i]);
        }
        al_destroy_bitmap(npc1[k].img_move[0]);
        al_destroy_bitmap(npc1[k].img_move[1]);
        al_destroy_sample_instance(npc1[k].atk_Sound);
    }
}
