#include "charater.h"

// the state of character
enum {STOP = 0, MOVE, ATK,ATK2, HURT};
typedef struct character
{
    int x, y; // the position of image
    int width, height; // the width and height of image
    bool dir; // left: false, right: true
    int state; // the state of character
    ALLEGRO_BITMAP *img_move[6];
    ALLEGRO_BITMAP *img_atk[4];
    ALLEGRO_BITMAP *img_atk2[6];
    ALLEGRO_BITMAP *img_hurt[4];
    ALLEGRO_SAMPLE_INSTANCE *atk_Sound;
    ALLEGRO_SAMPLE_INSTANCE *atk2_Sound;
    ALLEGRO_SAMPLE_INSTANCE *HURT_Sound;
    int anime; // counting the time of animation
    int anime_time; // indicate how long the animation
    int atk1_value;
    int atk2_value;
    bool super_mode;
}Character;

int s=5;
int chara_index=1;
Character chara;
ALLEGRO_SAMPLE *sample = NULL;
clock_t t3=0,t4, t5=0, t6;
clock_t super_start, super_time = 2000, curr_time;
ALLEGRO_BITMAP *img_water[8];

void character_init(){
    // load character images
    for(int i = 1 ; i <= 5 ; i++){
        char temp[50] = {};
        sprintf( temp, "./image/adventurer-run-0%d.png", i );
        chara.img_move[i-1] = al_load_bitmap(temp);
    }
    for(int i = 1 ; i <= 3 ; i++){
        char temp[50];
        sprintf( temp, "./image/adventurer-attack1-0%d.png", i );
        chara.img_atk[i-1] = al_load_bitmap(temp);
    }

    for(int i = 1 ; i <= 5 ; i++){
        char temp[50] = {};
        sprintf( temp, "./image/adventurer-attack3-0%d.png", i );
        chara.img_atk2[i-1] = al_load_bitmap(temp);
    }

    for(int i = 1 ; i <= 8 ; i++){
        char temp[50] = {};
        sprintf( temp, "./image/water0%d.png", i );
        img_water[i-1] = al_load_bitmap(temp);
    }

     for(int i = 1 ; i <= 3 ; i++){
        char temp[50] = {};
        sprintf( temp, "./image/adventurer-die-0%d.png", i );
        chara.img_hurt[i-1] = al_load_bitmap(temp);
    }


    // load effective sound
    sample = al_load_sample("./sound/sword-slash-sound-effects-mani-creation.mp3");
    chara.atk_Sound  = al_create_sample_instance(sample);
    al_set_sample_instance_playmode(chara.atk_Sound, ALLEGRO_PLAYMODE_ONCE);
    al_attach_sample_instance_to_mixer(chara.atk_Sound, al_get_default_mixer());
    sample = al_load_sample("./sound/sword-draw-sound-effect.mp3");
    chara.atk2_Sound  = al_create_sample_instance(sample);
    al_set_sample_instance_playmode(chara.atk2_Sound, ALLEGRO_PLAYMODE_ONCE);
    al_attach_sample_instance_to_mixer(chara.atk2_Sound, al_get_default_mixer());

     sample = al_load_sample("./sound/ough.mp3");
    chara.HURT_Sound  = al_create_sample_instance(sample);
    al_set_sample_instance_playmode(chara.HURT_Sound, ALLEGRO_PLAYMODE_ONCE);
    al_attach_sample_instance_to_mixer(chara.HURT_Sound, al_get_default_mixer());

    // initial the geometric information of character
    chara.width = al_get_bitmap_width(chara.img_move[0]);
    chara.height = al_get_bitmap_height(chara.img_move[0]);
    chara.x = WIDTH/2;
    chara.y = HEIGHT/2;
    chara.dir = false;
    HP = 5;

    // initial the animation component
    chara.state = STOP;
    chara.anime = 0;
    chara.anime_time = 60;

    chara.atk1_value = 1;
    chara.atk2_value = 10;
    chara.super_mode = false;
}
void charater_process(ALLEGRO_EVENT event){
    // process the animation
    if( event.type == ALLEGRO_EVENT_TIMER ){
        if( event.timer.source == fps ){
            chara.anime++;
            chara.anime %= chara.anime_time;
        }
    // process the keyboard event
    }else if( event.type == ALLEGRO_EVENT_KEY_DOWN ){
        key_state[event.keyboard.keycode] = true;
        chara.anime = 0;
    }else if( event.type == ALLEGRO_EVENT_KEY_UP ){
        key_state[event.keyboard.keycode] = false;
    }
}
void charater_update(){
    // use the idea of finite state machine to deal with different state
    t4=clock();
    cd_t=t4-t3;
    t6=clock();
    if(key_state[ALLEGRO_KEY_V]){
        if(t4-t3>=10000){
            t5=t6;
            HP=5;
        }
    }
    if( chara.y && key_state[ALLEGRO_KEY_W] ){
        if(map[chara.x][chara.y-s]!=1) chara.y -= s;
        chara.state = MOVE;
        //printf("%d %d\n",chara.x,chara.y);
    }
    if( chara.x && key_state[ALLEGRO_KEY_A] ){
        chara.dir = false;//false=left
        if(map[chara.x-s][chara.y]!=1) chara.x -= s;
        chara.state = MOVE;
    }
    if( key_state[ALLEGRO_KEY_S] ){
        if(map[chara.x][chara.y+s]!=1) chara.y += s;
        chara.state = MOVE;
    }
    if( key_state[ALLEGRO_KEY_D] ){
        chara.dir = true;//true=right
        if(map[chara.x+s][chara.y]!=1) chara.x += s;
        chara.state = MOVE;
    }
    if( key_state[ALLEGRO_KEY_SPACE] ){
        chara.state = ATK;
        //BOSS ATTACKED
        if(chara.dir == true){
            if(boss_x-location_chara_x<300  && boss_x-location_chara_x>-300){
                if(boss_y-location_chara_y<300 && boss_y-location_chara_y>=-300){
                    Boss_attacked(chara.atk1_value);
               }
            }
        }else{
            if(-(boss_x-location_chara_x)<300  && -(boss_x-location_chara_x)>-300){
                if(boss_y-location_chara_y<300 && boss_y-location_chara_y>=-300){
                    Boss_attacked(chara.atk1_value);
                }
            }
        }
        //npc attacked
        for(int k=0; k<8; k++){
            if(chara.dir == true){
                if(location_npc1_x[k]-location_chara_x<100  && location_npc1_x[k]-location_chara_x>0){
                    if(location_npc1_y[k]-location_chara_y<100 && location_npc1_y[k]-location_chara_y>=-100){
                       npc1_attacked(chara.atk1_value,k);
                   }
                }
                if(location_npc2_x[k]-location_chara_x<100  && location_npc2_x[k]-location_chara_x>0){
                    if(location_npc2_y[k]-location_chara_y<100 && location_npc2_y[k]-location_chara_y>=-100){
                       npc2_attacked(chara.atk1_value,k);
                   }
                }

            }
            else{
                if(-(location_npc1_x[k]-location_chara_x)<100  && -(location_npc1_x[k]-location_chara_x)>-20){
                   if(location_npc1_y[k]-location_chara_y<100 && location_npc1_y[k]-location_chara_y>=-100){
                      npc1_attacked(chara.atk1_value,k);
                   }
                    //printf("%d",npc1_attacked);
                   if(-(location_npc2_x[k]-location_chara_x)<100  && -(location_npc2_x[k]-location_chara_x)>-20){
                       if(location_npc2_y[k]-location_chara_y<100 && location_npc2_y[k]-location_chara_y>=-100){
                        npc2_attacked(chara.atk1_value,k);
                       }
                   }
                }
            }
        }
    }
    if( key_state[ALLEGRO_KEY_SPACE] ){
        chara.state = ATK;
        //BOSS ATTACKED
        if(chara.dir == true){
            if(boss_x-location_chara_x<300  && boss_x-location_chara_x>-300){
                if(boss_y-location_chara_y<300 && boss_y-location_chara_y>=-300){
                    Boss_attacked(chara.atk1_value);
               }
            }
        }else{
            if(-(boss_x-location_chara_x)<300  && -(boss_x-location_chara_x)>-300){
                if(boss_y-location_chara_y<300 && boss_y-location_chara_y>=-300){
                    Boss_attacked(chara.atk1_value);
                }
            }
        }
        //npc attacked
        for(int k=0; k<8; k++){
            if(chara.dir == true){
                if(location_npc1_x[k]-location_chara_x<100  && location_npc1_x[k]-location_chara_x>0){
                    if(location_npc1_y[k]-location_chara_y<100 && location_npc1_y[k]-location_chara_y>=-100){
                       npc1_attacked(chara.atk1_value,k);
                   }
                }
                if(location_npc2_x[k]-location_chara_x<100  && location_npc2_x[k]-location_chara_x>0){
                    if(location_npc2_y[k]-location_chara_y<100 && location_npc2_y[k]-location_chara_y>=-100){
                       npc2_attacked(chara.atk1_value,k);
                   }
                }

            }
            else{
                if(-(location_npc1_x[k]-location_chara_x)<100  && -(location_npc1_x[k]-location_chara_x)>0){
                   if(location_npc1_y[k]-location_chara_y<100 && location_npc1_y[k]-location_chara_y>=-100){
                      npc1_attacked(chara.atk1_value,k);
                   }
                    //printf("%d",npc1_attacked);
                   if(-(location_npc2_x[k]-location_chara_x)<100  && -(location_npc2_x[k]-location_chara_x)>0){
                       if(location_npc2_y[k]-location_chara_y<100 && location_npc2_y[k]-location_chara_y>=-100){
                        npc2_attacked(chara.atk1_value,k);
                       }
                   }
                }
            }
        }
    }
    if( key_state[ALLEGRO_KEY_E] ){

        if(cd_t>=5000){
            chara.state = ATK2;
            t3=t4;
             //BOSS ATTACKED
            if(chara.dir == true){
                if(boss_x-location_chara_x<300  && boss_x-location_chara_x>-300){
                    if(boss_y-location_chara_y<300 && boss_y-location_chara_y>=-300){
                        Boss_attacked(chara.atk1_value);
                   }
                }
            }else{
                if(-(boss_x-location_chara_x)<300  && -(boss_x-location_chara_x)>-300){
                    if(boss_y-location_chara_y<300 && boss_y-location_chara_y>=-300){
                        Boss_attacked(chara.atk1_value);
                    }
                }
            }
            //NPC attacked
            for(int k=0; k<8; k++){
                if(location_npc1_x[k]-location_chara_x<171  && location_npc1_x[k]-location_chara_x>-100){
                    if(location_npc1_y[k]-location_chara_y<100 && location_npc1_y[k]-location_chara_y>=-100){
                            //printf("1\n");
                       npc1_attacked(chara.atk2_value,k);
                   }
                }
                if(location_npc2_x[k]-location_chara_x<100  && location_npc2_x[k]-location_chara_x>0){
                    if(location_npc2_y[k]-location_chara_y<200 && location_npc2_y[k]-location_chara_y>=0){
                        //printf("2\n");
                       npc2_attacked(chara.atk2_value,k);
                   }
                }
            }
        }
    }

    if( chara.anime == chara.anime_time-1 ){
        chara.anime = 0;
        chara.state = STOP;
    }
    if ( chara.anime == 0 ){
        chara.state = STOP;
    }

    location_chara_x=chara.x;
    location_chara_y=chara.y;

    if(chara.super_mode){
        curr_time = clock();
        if(curr_time - super_start > super_time){
            chara.super_mode = false;
        }
    }

    switch(current_window){
    case 1:
        if(location_chara_x >= 890 && location_chara_x <=900 && location_chara_y == 0){
            character_setPosition(WIDTH/2, HEIGHT);
            change_scene(11);
        }
        break;
    case 11:
    case 12:
        if(location_chara_x > WIDTH){
            character_setPosition(0, chara.y);
            change_scene(current_window+1);
            break;
        }
    }
}

void character_draw(){
    // with the state, draw corresponding image
    if( chara.state == STOP ){
        if( chara.dir )
            al_draw_bitmap(chara.img_move[0], chara.x, chara.y,0);
        else
            al_draw_bitmap(chara.img_move[0], chara.x, chara.y,  ALLEGRO_FLIP_HORIZONTAL);
    }else if( chara.state == MOVE ){
        if( chara.dir ){
            if( chara.anime < chara.anime_time/3 ){
                al_draw_bitmap(chara.img_move[1], chara.x, chara.y, 0);
            }else if( chara.anime < chara.anime_time*2/3 ){
                al_draw_bitmap(chara.img_move[2], chara.x, chara.y, 0);
            }
            else{
                al_draw_bitmap(chara.img_move[3], chara.x, chara.y, 0);
            }
        }else{
            if( chara.anime < chara.anime_time/3 ){
                al_draw_bitmap(chara.img_move[2], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }else if( chara.anime < chara.anime_time*2/3 ){
                al_draw_bitmap(chara.img_move[3], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }
            else{
                al_draw_bitmap(chara.img_move[4], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }
        }
    }else if( chara.state == ATK ){
        if( chara.dir ){
            if( chara.anime < chara.anime_time/5 ){
                al_draw_bitmap(chara.img_atk[0], chara.x, chara.y, 0);
            }else if( chara.anime < chara.anime_time*2/5 ){
                al_draw_bitmap(chara.img_atk[2], chara.x, chara.y, 0);
                al_play_sample_instance(chara.atk_Sound);
            }else if( chara.anime < chara.anime_time*3/5 ){
                al_draw_bitmap(chara.img_atk[2], chara.x, chara.y, 0);
            }else if( chara.anime < chara.anime_time*4/5 ){
                al_draw_bitmap(chara.img_atk[1], chara.x, chara.y, 0);
            }else{
                al_draw_bitmap(chara.img_atk[1], chara.x, chara.y, 0);
            }

        }else{
             if( chara.anime < chara.anime_time/5 ){
                al_draw_bitmap(chara.img_atk[0], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }else if( chara.anime < chara.anime_time*2/5 ){
                al_draw_bitmap(chara.img_atk[2], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
                al_play_sample_instance(chara.atk_Sound);
            }else if( chara.anime < chara.anime_time*3/5 ){
                al_draw_bitmap(chara.img_atk[2], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }else if( chara.anime < chara.anime_time*4/5 ){
                al_draw_bitmap(chara.img_atk[1], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }else{
                al_draw_bitmap(chara.img_atk[1], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }
            }
        }else if( chara.state == ATK2 ){
        if( chara.dir ){
            if( chara.anime < chara.anime_time/5 ){
                al_draw_bitmap(chara.img_atk2[0], chara.x, chara.y, 0);
            }else if(chara.anime < chara.anime_time*2/5){
                al_draw_bitmap(chara.img_atk2[1], chara.x, chara.y, 0);
                al_play_sample_instance(chara.atk2_Sound);
            }else if(chara.anime < chara.anime_time*3/5){
                al_draw_bitmap(chara.img_atk2[2], chara.x, chara.y, 0);
            } else{
                al_draw_bitmap(chara.img_atk2[3], chara.x, chara.y, 0);
            }
        }else{
            if( chara.anime < chara.anime_time/5 ){
                al_draw_bitmap(chara.img_atk2[0], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }else if(chara.anime < chara.anime_time*2/5){
                al_draw_bitmap(chara.img_atk2[1], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
                al_play_sample_instance(chara.atk2_Sound);
            }else if(chara.anime < chara.anime_time*3/5){
                al_draw_bitmap(chara.img_atk2[2], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }else{
                al_draw_bitmap(chara.img_atk2[3], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }
        }

        double water_base = chara.anime_time/8;
        int water_order = (chara.anime/water_base >= 7) ? 7 : chara.anime/water_base;
        //al_draw_bitmap(img_water[water_order], chara.x - 10, chara.y, 0);
        al_draw_bitmap(img_water[water_order], chara.x - 50, chara.y - 20, 0);
        al_draw_bitmap(img_water[water_order], chara.x + 30, chara.y - 20, 0);
    }else if( chara.state == HURT ){
            int base = chara.anime_time/3;
            if( chara.dir ){
                al_draw_bitmap(chara.img_hurt[chara.anime/base], chara.x, chara.y, 0);
            }else{
                al_draw_bitmap(chara.img_hurt[chara.anime/base], chara.x, chara.y, ALLEGRO_FLIP_HORIZONTAL);
            }
        }

    }


void character_setPosition(int posX, int posY){
    chara.x = posX;
    chara.y = posY;
}

void character_attacked(double damage){
    if(!chara.super_mode){
        al_play_sample_instance(chara.HURT_Sound);
        chara.state = HURT ;
        super_start = clock();
        chara.super_mode = true;
        HP -= damage;
        if(HP <= 0){
           change_scene(5);
        }
    }
}

void character_destory(){
    for(int i = 0; i < 4; i++){
        al_destroy_bitmap(chara.img_atk[i]);
        al_destroy_bitmap(chara.img_hurt[i]);
    }
    for(int i = 0; i < 6; i++){
        al_destroy_bitmap(chara.img_move[i]);
        al_destroy_bitmap(chara.img_atk2[i]);
    }
    for(int i = 0; i < 8; i++){
        al_destroy_bitmap(img_water[i]);
    }

    al_destroy_sample_instance(chara.atk_Sound);
    al_destroy_sample_instance(chara.atk2_Sound);
    al_destroy_sample_instance(chara.HURT_Sound);
}
