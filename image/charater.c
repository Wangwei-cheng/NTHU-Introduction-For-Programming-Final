#include "charater.h"

// the state of character
enum {STOP = 0, MOVE, ATK,ATK2};
typedef struct character
{
    int x, y; // the position of image
    int width, height; // the width and height of image
    bool dir; // left: false, right: true
    int state; // the state of character
    ALLEGRO_BITMAP *img_move[4];
    ALLEGRO_BITMAP *img_atk[4];
    ALLEGRO_BITMAP *img_atk2[4];
    ALLEGRO_SAMPLE_INSTANCE *atk_Sound;
    int anime; // counting the time of animation
    int anime_time; // indicate how long the animation
}Character;
int chara_index=1;
Character chara[2];
ALLEGRO_SAMPLE *sample = NULL;
void character_init(){
    // load character images
    for(int i = 1 ; i <= 4 ; i++){
        char temp[50];
        sprintf( temp, "./image/adventurer-run-0%d.png", i );
        chara[chara_index].img_move[i-1] = al_load_bitmap(temp);

    }
    for(int i = 1 ; i <= 3 ; i++){
        char temp[50];
        sprintf( temp, "./image/adventurer-attack1-0%d.png", i );
        chara[chara_index].img_atk[i-1] = al_load_bitmap(temp);
    }

     for(int i = 1 ; i <= 5 ; i++){
        char temp[50];
        sprintf( temp, "./image/adventurer-attack3-0%d.png", i );
        chara[chara_index].img_atk2[i-1] = al_load_bitmap(temp);
    }

    // load effective sound
    sample = al_load_sample("./sound/sword-slash-sound-effects-mani-creation.mp3");
    chara[chara_index].atk_Sound  = al_create_sample_instance(sample);
    al_set_sample_instance_playmode(chara[chara_index].atk_Sound, ALLEGRO_PLAYMODE_ONCE);
    al_attach_sample_instance_to_mixer(chara[chara_index].atk_Sound, al_get_default_mixer());

    // initial the geometric information of character
    chara[chara_index].width = al_get_bitmap_width(chara[chara_index].img_move[0]);
    chara[chara_index].height = al_get_bitmap_height(chara[chara_index].img_move[0]);
    chara[chara_index].x = WIDTH/2;
    chara[chara_index].y = HEIGHT/2;
    chara[chara_index].dir = false;

    // initial the animation component
    chara[chara_index].state = STOP;
    chara[chara_index].anime = 0;
    chara[chara_index].anime_time = 30;

}
void charater_process(ALLEGRO_EVENT event){
    // process the animation
    if( event.type == ALLEGRO_EVENT_TIMER ){
        if( event.timer.source == fps ){
            chara[chara_index].anime++;
            chara[chara_index].anime %= chara[chara_index].anime_time;
        }
    // process the keyboard event
    }else if( event.type == ALLEGRO_EVENT_KEY_DOWN ){
        key_state[event.keyboard.keycode] = true;
        chara[chara_index].anime = 0;
    }else if( event.type == ALLEGRO_EVENT_KEY_UP ){
        key_state[event.keyboard.keycode] = false;
    }
}
void charater_update(){
    // use the idea of finite state machine to deal with different state
    if( key_state[ALLEGRO_KEY_W] ){
        chara[chara_index].y -= 5;
        chara[chara_index].state = MOVE;
        printf("%d %d\n",chara[chara_index].x,chara[chara_index].y);
    }else if( key_state[ALLEGRO_KEY_A] ){
        chara[chara_index].dir = false;//false=left
        chara[chara_index].x -= 5;
        chara[chara_index].state = MOVE;
    }else if( key_state[ALLEGRO_KEY_S] ){
        chara[chara_index].y += 5;
        chara[chara_index].state = MOVE;
    }else if( key_state[ALLEGRO_KEY_D] ){
        chara[chara_index].dir = true;//true=right
        chara[chara_index].x += 5;
        chara[chara_index].state = MOVE;
    }else if( key_state[ALLEGRO_KEY_SPACE] ){
        chara[chara_index].state = ATK;
    }else if( key_state[ALLEGRO_KEY_E] ){
        chara[chara_index].state = ATK2;
    }else if( chara[chara_index].anime == chara[chara_index].anime_time-1 ){
        chara[chara_index].anime = 0;
        chara[chara_index].state = STOP;
    }else if ( chara[chara_index].anime == 0 ){
        chara[chara_index].state = STOP;
    }
}
void character_draw(){
    // with the state, draw corresponding image

    if( chara[chara_index].state == STOP ){
        if( chara[chara_index].dir )
            al_draw_bitmap(chara[chara_index].img_move[0], chara[chara_index].x, chara[chara_index].y,0);
        else
            al_draw_bitmap(chara[chara_index].img_move[0], chara[chara_index].x, chara[chara_index].y,  ALLEGRO_FLIP_HORIZONTAL);
    }else if( chara[chara_index].state == MOVE ){

        if( chara[chara_index].dir ){

            if( chara[chara_index].anime < chara[chara_index].anime_time/3 ){
                al_draw_bitmap(chara[chara_index].img_move[1], chara[chara_index].x, chara[chara_index].y, 0);
            }else if( chara[chara_index].anime < chara[chara_index].anime_time*2/3 ){
                al_draw_bitmap(chara[chara_index].img_move[2], chara[chara_index].x, chara[chara_index].y, 0);
            }
            else{
                al_draw_bitmap(chara[chara_index].img_move[3], chara[chara_index].x, chara[chara_index].y, 0);
            }
        }else{
            if( chara[chara_index].anime < chara[chara_index].anime_time/3 ){
                al_draw_bitmap(chara[chara_index].img_move[1], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
            }else if( chara[chara_index].anime < chara[chara_index].anime_time*2/3 ){
                al_draw_bitmap(chara[chara_index].img_move[2], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
            }
            else{
                al_draw_bitmap(chara[chara_index].img_move[3], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
            }
        }
    }else if( chara[chara_index].state == ATK ){
        if( chara[chara_index].dir ){
            if( chara[chara_index].anime < chara[chara_index].anime_time/3 ){
                al_draw_bitmap(chara[chara_index].img_atk[0], chara[chara_index].x, chara[chara_index].y, 0);
            }else if( chara[chara_index].anime < chara[chara_index].anime_time*2/3 ){
                al_draw_bitmap(chara[chara_index].img_atk[1], chara[chara_index].x, chara[chara_index].y, 0);
                al_play_sample_instance(chara[chara_index].atk_Sound);
            }else{
                al_draw_bitmap(chara[chara_index].img_atk[2], chara[chara_index].x, chara[chara_index].y, 0);
            }

        }else{
            if( chara[chara_index].anime < chara[chara_index].anime_time/3 ){
                al_draw_bitmap(chara[chara_index].img_atk[0], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
            }else if( chara[chara_index].anime < chara[chara_index].anime_time*2/3 ){
                al_draw_bitmap(chara[chara_index].img_atk[1], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
                al_play_sample_instance(chara[chara_index].atk_Sound);
            }else{
                al_draw_bitmap(chara[chara_index].img_atk[2], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
            }
        }
    }else if( chara[chara_index].state == ATK2 ){
        if( chara[chara_index].dir ){
            if( chara[chara_index].anime < chara[chara_index].anime_time/5 ){
                al_draw_bitmap(chara[chara_index].img_atk2[0], chara[chara_index].x, chara[chara_index].y, 0);
            }else if(chara[chara_index].anime < chara[chara_index].anime_time*2/5){
                al_draw_bitmap(chara[chara_index].img_atk2[1], chara[chara_index].x, chara[chara_index].y, 0);
                al_play_sample_instance(chara[chara_index].atk_Sound);
            }else if(chara[chara_index].anime < chara[chara_index].anime_time*3/5){
                al_draw_bitmap(chara[chara_index].img_atk2[2], chara[chara_index].x, chara[chara_index].y, 0);
            } else{
                al_draw_bitmap(chara[chara_index].img_atk2[3], chara[chara_index].x, chara[chara_index].y, 0);
            }
        }else{
            if( chara[chara_index].anime < chara[chara_index].anime_time/5 ){
                al_draw_bitmap(chara[chara_index].img_atk2[0], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
            }else if(chara[chara_index].anime < chara[chara_index].anime_time*2/5){
                al_draw_bitmap(chara[chara_index].img_atk2[1], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
                al_play_sample_instance(chara[chara_index].atk_Sound);
            }else if(chara[chara_index].anime < chara[chara_index].anime_time*3/5){
                al_draw_bitmap(chara[chara_index].img_atk2[2], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
            }else{
                al_draw_bitmap(chara[chara_index].img_atk2[3], chara[chara_index].x, chara[chara_index].y, ALLEGRO_FLIP_HORIZONTAL);
            }
        }
    }
}
void character_destory(){
    al_destroy_bitmap(chara[chara_index].img_atk[0]);
    al_destroy_bitmap(chara[chara_index].img_atk[1]);
    al_destroy_bitmap(chara[chara_index].img_move[0]);
    al_destroy_bitmap(chara[chara_index].img_move[1]);
    al_destroy_sample_instance(chara[chara_index].atk_Sound);
}

