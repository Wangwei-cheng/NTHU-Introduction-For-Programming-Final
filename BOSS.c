#include "BOSS.h"


// the state of Boss
enum {STOP = 0, MOVE, ATK,ATK2};
typedef struct Character
{
    int x, y; // the position of image
    int width, height; // the width and height of image
    bool dir; // left: false, right: true
    int state; // the state of Boss
    ALLEGRO_BITMAP *img_move[4];
    ALLEGRO_BITMAP *img_atk[4];
    ALLEGRO_BITMAP *img_atk2[4];
    ALLEGRO_BITMAP *img_amo_purple[4];
    ALLEGRO_SAMPLE_INSTANCE *atk_Sound;
    ALLEGRO_SAMPLE_INSTANCE *atk2_Sound;
    int anime; // counting the time of animation
    int anime_time; // indicate how long the animation
    int HP;
    bool dead;
}Character;
clock_t t2 ,t1;
int count=1;
Character Boss;
ALLEGRO_SAMPLE *sample_boss = NULL;
void Boss_init(){

    t1 = clock();

    // load boss images
    for(int i = 1 ; i <= 2 ; i++){
        char temp[50];
        sprintf( temp, "./image/BOSS_MOVE0%d.png", i );
        Boss.img_move[i-1] = al_load_bitmap(temp);

    }
    for(int i = 1 ; i <= 2 ; i++){
        char temp[50];
        sprintf( temp, "./image/BOSS_ATK10%d.png", i );
        Boss.img_atk[i-1] = al_load_bitmap(temp);
    }

     for(int i = 1 ; i <= 3; i++){
        char temp[50];
        sprintf( temp, "./image/BOSS_ATK2_0%d.png", i );
        Boss.img_atk2[i-1] = al_load_bitmap(temp);
    }


    // load effective sound
    sample_boss = al_load_sample("./sound/BOSS_sound.mp3");
    Boss.atk_Sound  = al_create_sample_instance(sample_boss);
    al_set_sample_instance_playmode(Boss.atk_Sound, ALLEGRO_PLAYMODE_ONCE);
    al_attach_sample_instance_to_mixer(Boss.atk_Sound, al_get_default_mixer());

    sample_boss = al_load_sample("./sound/Boss_atk2_sound.mp3");
    Boss.atk2_Sound  = al_create_sample_instance(sample_boss);
    al_set_sample_instance_playmode(Boss.atk2_Sound, ALLEGRO_PLAYMODE_ONCE);
    al_attach_sample_instance_to_mixer(Boss.atk2_Sound, al_get_default_mixer());

    // initial the geometric information of character
    Boss.width = al_get_bitmap_width(Boss.img_move[0]);
    Boss.height = al_get_bitmap_height(Boss.img_move[0]);
    Boss.x = WIDTH/2;
    Boss.y = HEIGHT/4;
    Boss.dir = false;
    Boss.HP=300;
    Boss.dead=false;

    // initial the animation component
    Boss.state = STOP;
    Boss.anime = 0;
    Boss.anime_time = 30;

}
void Boss_process(ALLEGRO_EVENT event){
    if(Boss.dead) return ;
    // process the animation
    if( event.type == ALLEGRO_EVENT_TIMER ){
        if( event.timer.source == fps ){
            Boss.anime++;
            Boss.anime %= Boss.anime_time;
        }
    // process the keyboard event
    }else if( event.type == ALLEGRO_EVENT_KEY_DOWN ){
        key_state[event.keyboard.keycode] = true;
        Boss.anime = 0;
    }else if( event.type == ALLEGRO_EVENT_KEY_UP ){
        key_state[event.keyboard.keycode] = false;
    }
}
void Boss_update(){
    // use the idea of finite state machine to deal with different state
    int s=1 ;
    t2 = clock();
    if((t2-t1)%3000<=20 && count%5 != 0){
        count++;
        Boss.state = ATK;
        //bullet_init(boss_x,boss_y);
        purple_init();
    }else if((t2-t1)%3000<=20 && count%5 ==0){
        count++;
        Boss.state = ATK2;
        yellow_init();

    }else if( Boss.anime == Boss.anime_time-1 ){
        Boss.anime = 0;
        Boss.state = STOP;
    }
    else if ( Boss.anime == 0 ){
        Boss.state = STOP;
    }
     if(!NULL){
        if((location_chara_x-40)-Boss.x<0) Boss.x -= s;
        else if(location_chara_x-Boss.x==0){}
        else Boss.x += s;
        if(location_chara_y-Boss.y<0) Boss.y -= s;
        else if(location_chara_y-Boss.y==0){}
        else Boss.y += s;
    }
    boss_x=Boss.x;
    boss_y=Boss.y;
}
void Boss_draw(){
    // with the state, draw corresponding image
    if( Boss.state == STOP ){
        al_draw_bitmap(Boss.img_move[0], Boss.x, Boss.y, 0);
    }else if( Boss.state == MOVE ){
        al_draw_bitmap(Boss.img_move[0], Boss.x, Boss.y, 0);
    }else if( Boss.state == ATK ){
        if( Boss.anime < Boss.anime_time/2  ){
            al_draw_bitmap(Boss.img_atk[0], Boss.x, Boss.y, 0);
        }else {
            al_draw_bitmap(Boss.img_atk[1], Boss.x, Boss.y, 0);
            al_play_sample_instance(Boss.atk_Sound);
        }
    }else if( Boss.state == ATK2 ){

            if( Boss.anime < Boss.anime_time/4 ){
                al_draw_bitmap(Boss.img_atk2[0], Boss.x, Boss.y, 0);
            }else if(Boss.anime < Boss.anime_time*2/4){
                al_draw_bitmap(Boss.img_atk2[1], Boss.x, Boss.y, 0);
                al_play_sample_instance(Boss.atk2_Sound);
            } else{
                al_draw_bitmap(Boss.img_atk2[2], Boss.x, Boss.y, 0);
            }
    }
}
void Boss_attacked(int damage){
    if(current_window != 13)    return;
    Boss.HP -= damage;
    Boss_HP=Boss.HP;
    if(Boss.HP <= 0)  {
        change_scene(6);
   }
}


void Boss_destory(){
    for(int i = 0; i < 4; i++){
        al_destroy_bitmap(Boss.img_atk[i]);
        al_destroy_bitmap(Boss.img_atk2[i]);
        al_destroy_bitmap(Boss.img_move[i]);
        al_destroy_bitmap(Boss.img_amo_purple[i]);
    }

    al_destroy_sample_instance(Boss.atk_Sound);
    al_destroy_sample_instance(Boss.atk2_Sound);
    Boss.HP = 300;
    boss_x = 4000;
    boss_y = 4000;
}



