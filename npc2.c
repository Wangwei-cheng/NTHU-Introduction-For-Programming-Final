#include "npc2.h"
#define max(x,y) ((x)>(y)?(x):(y))
#define NPC2_SPEED 1
// the state of npc2[k]
enum {STOP = 0, MOVE, ATK};
typedef struct
{
    int x, y; // the position of image
    int width, height; // the width and height of image
    bool dir; // left: false, right: true
    int state; // the state of npc2[k]
    ALLEGRO_BITMAP *img_move[2];
    ALLEGRO_BITMAP *img_atk[10];
    ALLEGRO_BITMAP *img_dead[10];
    ALLEGRO_SAMPLE_INSTANCE *atk_Sound;
    int anime; // counting the time of animation
    int anime_time; // indicate how long the animation
    bool dead;
    int life;
    int speed;
}NPC2;

NPC2 npc2[10];
//int number_npc2[k];
clock_t action_time2 = 1000, last_actTime2 = 0, curr_actTime2;
ALLEGRO_SAMPLE *sample_npc2[10];
int npc2_position[8][2] = {{50,50},{300,120},{600,450},{120,500},{300,400},{850,120},{850,140},{1020,300}};
int npc2_amount = 8;
clock_t t1_npc2[10], t2_npc2[10];

void npc2_init(){
    for(int k=0; k<8;k++){

        // load npc2[k] images
        for(int i = 1 ; i <= 2 ; i++){
            char temp[50];
            sprintf( temp, "./image/NPC2_move%d.png", i );
            npc2[k].img_move[i-1] = al_load_bitmap(temp);
        }

        for(int i = 1 ; i <= 8 ; i++){
            char temp[50];
            sprintf( temp, "./image/NPC2_atk%d.png", i );
            npc2[k].img_atk[i-1] = al_load_bitmap(temp);
        }

        // load effective sound
        sample_npc2[k] = al_load_sample("./sound/atk_sound.wav");
        npc2[k].atk_Sound  = al_create_sample_instance(sample_npc2[k]);
        al_set_sample_instance_playmode(npc2[k].atk_Sound, ALLEGRO_PLAYMODE_ONCE);
        al_attach_sample_instance_to_mixer(npc2[k].atk_Sound, al_get_default_mixer());

        // initial the geometric information of npc2[k]
        npc2[k].width = al_get_bitmap_width(npc2[k].img_move[0]);
        npc2[k].height = al_get_bitmap_height(npc2[k].img_move[0]);
        npc2[k].x = npc2_position[k][0];
        npc2[k].y = npc2_position[k][1];
        npc2[k].dir = false;

        // initial the animation component
        npc2[k].state = STOP;
        npc2[k].anime = 0;
        npc2[k].anime_time = 30;

        npc2[k].dead = false;
        npc2[k].life = 10;
        npc2[k].speed = 1;
    }
}

void npc2_process(ALLEGRO_EVENT event){
    for(int k=0; k<8;k++){
        if(npc2[k].dead)   continue;
        // process the animation
        if( event.type == ALLEGRO_EVENT_TIMER ){
            if( event.timer.source == fps ){
                npc2[k].anime++;
                npc2[k].anime %= npc2[k].anime_time;
            }
        // process the keyboard event
        }else if( event.type == ALLEGRO_EVENT_KEY_DOWN ){
            key_state[event.keyboard.keycode] = true;
            npc2[k].anime = 0;
        }else if( event.type == ALLEGRO_EVENT_KEY_UP ){
            key_state[event.keyboard.keycode] = false;
        }
    }
}

void npc2_action(){
    curr_actTime2 = clock();
    if(curr_actTime2 - last_actTime2 > action_time2){
        last_actTime2 = curr_actTime2;
        for(int k = 0; k < npc2_amount; k++){
            int ran = rand();
            if(ran%2){
                npc2[k].speed = 0;
            }
            else{
                npc2[k].speed = NPC2_SPEED;
            }
        }
    }
}

void npc2_update(){
    npc2_action();
    for(int k=0; k<8; k++){
        if(npc2[k].dead)   continue;
        // use the idea of finite state machine to deal with different state
        if( npc2[k].x-location_chara_x>=200){//left
            npc2[k].dir = false;
            if(map[npc2[k].x-npc2[k].speed][npc2[k].y]!=1) npc2[k].x -= npc2[k].speed;
            npc2[k].state = MOVE;
        }else if(npc2[k].x-location_chara_x<=-100){//right
            npc2[k].dir = true;
            if(map[npc2[k].x+npc2[k].speed][npc2[k].y]!=1) npc2[k].x += npc2[k].speed;
            npc2[k].state = MOVE;
        }
        if( npc2[k].y-location_chara_y>=200){//up
            if(map[npc2[k].x][npc2[k].y-npc2[k].speed]!=1) npc2[k].y -= npc2[k].speed;
            npc2[k].state = MOVE;
        }else if(npc2[k].y-location_chara_y<=-100){//right
            if(map[npc2[k].x][npc2[k].y+npc2[k].speed]!=1) npc2[k].y += npc2[k].speed;
            npc2[k].state = MOVE;
        }
        if( dis(npc2[k].x, location_chara_x)<150 && dis(npc2[k].y, location_chara_y)<300){
            t2_npc2[k]=clock();
        if(t2_npc2[k]-t1_npc2[k]>=3000){
            npc2[k].state = ATK;
            bullet_init(npc2[k].x, npc2[k].y);

            t1_npc2[k] = t2_npc2[k];
            }

                //character_dead();

        }else if( npc2[k].anime == npc2[k].anime_time-1 ){
            npc2[k].anime = 0;
            npc2[k].state = STOP;
        }else if ( npc2[k].anime == 0 ){
            npc2[k].state = STOP;
        }
        location_npc2_x[k] = npc2[k].x;
        location_npc2_y[k] = npc2[k].y;
        //printf("%d %d\n",npc2[k],npc2[k]);
    }
}

void npc2_draw(){
    for(int k=0; k<8; k++){
        if(npc2[k].dead == true) {continue;
        }
        // with the state, draw corresponding image
        if( npc2[k].state == STOP ){
            if( npc2[k].dir )
                al_draw_bitmap(npc2[k].img_move[0], npc2[k].x, npc2[k].y, 0);
            else
                al_draw_bitmap(npc2[k].img_move[0], npc2[k].x, npc2[k].y, ALLEGRO_FLIP_HORIZONTAL);
        }else if( npc2[k].state == MOVE ){
            if( npc2[k].dir ){
                if( npc2[k].anime < npc2[k].anime_time/2 ){
                    al_draw_bitmap(npc2[k].img_move[0], npc2[k].x, npc2[k].y, 0);
                }else{
                    al_draw_bitmap(npc2[k].img_move[1], npc2[k].x, npc2[k].y, 0);
                }
            }else{
                if( npc2[k].anime < npc2[k].anime_time/2 ){
                    al_draw_bitmap(npc2[k].img_move[0], npc2[k].x, npc2[k].y, ALLEGRO_FLIP_HORIZONTAL);
                }else{
                    al_draw_bitmap(npc2[k].img_move[1], npc2[k].x, npc2[k].y, ALLEGRO_FLIP_HORIZONTAL);
                }
            }
        }else if( npc2[k].state == ATK ){
            int base = npc2[k].anime_time/6;
            if( npc2[k].dir ){
                al_draw_bitmap(npc2[k].img_atk[npc2[k].anime/base], npc2[k].x, npc2[k].y, 0);
                /*
                if( npc2[k].anime < npc2[k].anime_time/2 ){
                    al_draw_bitmap(npc2[k].img_atk[0], npc2[k].x, npc2[k].y, ALLEGRO_FLIP_HORIZONTAL);
                }else{
                    al_draw_bitmap(npc2[k].img_atk[1], npc2[k].x, npc2[k].y, ALLEGRO_FLIP_HORIZONTAL);
                    al_play_sample_instance(npc2[k].atk_Sound);
                }
                */
            }else{
                al_draw_bitmap(npc2[k].img_atk[npc2[k].anime/base], npc2[k].x, npc2[k].y, ALLEGRO_FLIP_HORIZONTAL);
                /*
                if( npc2[k].anime < npc2[k].anime_time/2 ){
                    al_draw_bitmap(npc2[k].img_atk[0], npc2[k].x, npc2[k].y, 0);
                }else{
                    al_draw_bitmap(npc2[k].img_atk[1], npc2[k].x, npc2[k].y, 0);
                    al_play_sample_instance(npc2[k].atk_Sound);
                */
            }
        }
    }
}

void npc2_attacked(int damage,int index){
    npc2[index].life -= damage;
    if(npc2[index].life <= 0)  {
        /*
        for(int i=1; i<=3;i++){
             al_draw_bitmap(npc2[k].img_dead[i], npc2[k].x, npc2[k].y, ALLEGRO_FLIP_HORIZONTAL);
        }
        */
        npc2[index].dead = true;
   }
}
void npc2_destory(){
    for(int k=0; k<8; k++){
        for(int i=0; i<8; i++){
            al_destroy_bitmap(npc2[k].img_atk[i]);
        }
        al_destroy_bitmap(npc2[k].img_move[0]);
        al_destroy_bitmap(npc2[k].img_move[1]);
        al_destroy_sample_instance(npc2[k].atk_Sound);
    }
}
