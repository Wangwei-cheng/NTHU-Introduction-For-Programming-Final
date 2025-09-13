#include "scene.h"

ALLEGRO_FONT *font = NULL;
ALLEGRO_FONT *font2 = NULL;
ALLEGRO_FONT *font3 = NULL;
ALLEGRO_FONT *font4 = NULL;
ALLEGRO_FONT *txt_start = NULL;
ALLEGRO_FONT *txt_exit = NULL;
ALLEGRO_FONT *txt_help = NULL;
ALLEGRO_FONT *txt_setting = NULL;
ALLEGRO_BITMAP *background = NULL;
ALLEGRO_BITMAP *heart_full = NULL;
ALLEGRO_BITMAP *heart_half = NULL;
ALLEGRO_BITMAP *heart_empty = NULL;
ALLEGRO_SAMPLE_INSTANCE *Boss_theme;
ALLEGRO_SAMPLE_INSTANCE *ggsong;
ALLEGRO_SAMPLE *sample0 = NULL;

// 0 exit, 1 start, 2 help, 3 setting,
int menu_choice = 1;
int txtTrans[6] = {255, 255, 255, 255, 255, 255};
int txtTransRate = 5;
int terminal_command = 0;

void hp_init(){
    heart_full = al_load_bitmap("./image/ui_heart_full.png");
    heart_half = al_load_bitmap("./image/ui_heart_half.png");
    heart_empty = al_load_bitmap("./image/ui_heart_empty.png");
}
void hp_draw(){
    double count = HP;
    for(int i = 0; i < 5; i++){
        if(count >= 1){
            al_draw_scaled_bitmap(heart_full, 0, 0, 16, 16, 75 + 28*i, 35, 24, 24, 0);
            count--;
        }
        else if(count >= 0.5){
            al_draw_scaled_bitmap(heart_half, 0, 0, 16, 16, 75 + 28*i, 35, 24, 24, 0);
            count = 0;
        }
        else{
            al_draw_scaled_bitmap(heart_empty, 0, 0, 16, 16, 75 + 28*i, 35, 24, 24, 0);
        }
    }
}
void hp_destroy(){
    al_destroy_bitmap(heart_full);
    al_destroy_bitmap(heart_half);
    al_destroy_bitmap(heart_empty);
}

void menu_init(){
    font = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);
    txt_start = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);
    txt_exit = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);
    txt_help = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);
    txt_setting = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);
    background = al_load_bitmap("./image/start_background.jpg");
}
void menu_process(ALLEGRO_EVENT event){
    if( event.type == ALLEGRO_EVENT_KEY_UP && event.keyboard.keycode == ALLEGRO_KEY_ENTER ){
        switch(menu_choice){
        case 0:
            terminal_command = 1;
            break;
        case 1:
            change_scene(1);
            break;
        case 2:
            change_scene(4);
            break;
        case 3:
            break;
        }
    }
    else if( event.type == ALLEGRO_EVENT_KEY_UP && event.keyboard.keycode == ALLEGRO_KEY_W ){
        (menu_choice == 0)? menu_choice = 3 : menu_choice--;
        for(int i = 0; i < 4; i++){
            if(i != menu_choice)    txtTrans[i] = 255;
        }
    }
    else if( event.type == ALLEGRO_EVENT_KEY_UP && event.keyboard.keycode == ALLEGRO_KEY_S ){
        (menu_choice == 3)? menu_choice = 0 : menu_choice++;
        for(int i = 0; i < 4; i++){
            if(i != menu_choice)    txtTrans[i] = 255;
        }
    }

    //透明
    if(txtTrans[menu_choice] + txtTransRate <= 0){
        txtTransRate = 5;
    }
    else if(txtTrans[menu_choice] + txtTransRate >= 255){
        txtTransRate = -5;
    }
    txtTrans[menu_choice] += txtTransRate;
}
void menu_draw(){
    al_draw_scaled_bitmap(background, 0, 0, 640, 360, 0, 0, 1350, 900, 0);
    al_draw_text(font, al_map_rgba(153, 153, 153, 153), WIDTH/2, HEIGHT/2+250 , ALLEGRO_ALIGN_CENTRE, "Press 'W', 'S' to change. Press 'Enter' to select.");
    al_draw_text(txt_start, al_map_rgba(txtTrans[1], txtTrans[1], txtTrans[1], txtTrans[1]), WIDTH/2, HEIGHT/2+30 , ALLEGRO_ALIGN_CENTRE, "Game start");
    al_draw_text(txt_help, al_map_rgba(txtTrans[2], txtTrans[2], txtTrans[2], txtTrans[2]), WIDTH/2, HEIGHT/2+60 , ALLEGRO_ALIGN_CENTRE, "Help");
    al_draw_text(txt_setting, al_map_rgba(txtTrans[3], txtTrans[3], txtTrans[3], txtTrans[3]), WIDTH/2, HEIGHT/2+90 , ALLEGRO_ALIGN_CENTRE, "Setting");
    al_draw_text(txt_exit, al_map_rgba(txtTrans[0], txtTrans[0], txtTrans[0], txtTrans[0]), WIDTH/2, HEIGHT/2+120 , ALLEGRO_ALIGN_CENTRE, "Exit");
}
void menu_destroy(){
    al_destroy_bitmap(background);
    al_destroy_font(font);
    al_destroy_font(txt_start);
    al_destroy_font(txt_exit);
    al_destroy_font(txt_help);
    al_destroy_font(txt_setting);
}

// function of menu
void choose_character_init(){

    character_init();
    hp_init();
    cd_init();
    background = al_load_bitmap("./image/menu_background.png");
}
void choose_character_draw(){
    al_draw_scaled_bitmap(background, 0, 0, 960, 640, 0, 0, 1350, 900, 0);
    character_draw();
    hp_draw();
    cd_draw();

    //boundary
    memset(map,0,sizeof(map));
    for(int i=0;i<=1350;i++){
        map[i][780]=1;
        if(i<=575) map[i][190]=1;
        if(i>=105 && i<=575) map[i][525]=1;
    }
    for(int j=0;j<=780;j++){
        map[1300][j]=1;
        if(j<=525) map[635][j]=1;
    }
}
void choose_character_destroy(){
    al_destroy_bitmap(background);
}

// function of game_scene
void level_1_1_init(){
    character_init();
    npc1_init();
    //npc2_init();
    hp_init();
    background = al_load_bitmap("./image/level1-1.png");
}
void level_1_1_draw(){

    al_draw_scaled_bitmap(background, 0, 0, 960, 640, 0, 0, 1350, 900, 0);
    cd_draw();
    npc1_draw();
    //npc2_draw();
    character_draw();
    hp_draw();
    //bullet_draw();



    //boundary 1-1
    memset(map,0,sizeof(map));
    for(int i=0;i<=1350;i++){
        if(i<=600 || i>=650) map[i][780]=1;
    }
    for(int j=0;j<=780;j++){
        if(j<=365 || j>=430) map[1250][j]=1;
    }
    for(int i=850;i<=1020;i++){
        for(int j=375;j<=615;j++){
            map[i][j]=1;
        }
    }
    for(int i=250;i<=430;i++){
        for(int j=145;j<=315;j++){
            map[i][j]=1;
        }
    }
    for(int i=0;i<=100;i++){
        map[i+1250][365]=1;
        map[i+1250][430]=1;
        map[600][i+780]=1;
        map[650][i+780]=1;
   }

}
void level_1_1_destroy(int next){
    al_destroy_bitmap(background);
    npc1_destory();
    //npc2_destory();
    //bullet_destroy();

    if(next == 5){
        character_destory();
        hp_destroy();
        cd_destroy();
    }
}

//==== LV 1 - 2 ======
void level_1_2_init(){
    npc1_init();
    npc2_init();
    background = al_load_bitmap("./image/level1-2.png");
}
void level_1_2_draw(){
    al_draw_scaled_bitmap(background, 0, 0, 960, 640, 0, 0, 1350, 900, 0);
    npc1_draw();
    npc2_draw();
    character_draw();
    hp_draw();
    cd_draw();
    bullet_draw();

     //boundary 1-2
    memset(map,0,sizeof(map));
    for(int i=0;i<=1400;i++){
        if(i<=600 || i>=650) map[i][780]=1;
        for(int j=0;j<=70;j++){
            if((i>=180 && i<=600) || (i>=650 && i<=1085)){
                map[i][j+130]=1;
                map[i][j+510]=1;
            }
        }
    }
    for(int j=0;j<=780;j++){
        if(j<=365 || j>=430) map[1250][j]=1;
        for(int i=0;i<=60;i++){
            if(j>=130 && j<=580){
                map[i+180][j]=1;
                map[i+1030][j]=1;
            }
        }
    }
   for(int i=0;i<=100;i++){
        map[i+1250][365]=1;
        map[i+1250][430]=1;
        map[600][i+780]=1;
        map[650][i+780]=1;
   }
}
void level_1_2_destroy(int next){
    al_destroy_bitmap(background);
    npc1_destory();
    npc2_destory();
    bullet_destroy();
    //al_destroy_sample_instance(song);
    if(next == 5){
        character_destory();
        hp_destroy();
        cd_destroy();
    }
}

void level_1_3_init(){
    npc1_init();
    npc2_init();
    Boss_init();
    background = al_load_bitmap("./image/level1-3.png");

    sample0 = al_load_sample("./sound/boss_appear.mp3");
    Boss_theme = al_create_sample_instance(sample0);
    al_set_sample_instance_playmode(Boss_theme, ALLEGRO_PLAYMODE_ONCE);
    al_attach_sample_instance_to_mixer(Boss_theme, al_get_default_mixer());
    al_play_sample_instance(Boss_theme);

}
void level_1_3_draw(){
    al_draw_scaled_bitmap(background, 0, 0, 960, 640, 0, 0, 1350, 900, 0);
    npc1_draw();
    npc2_draw();
    character_draw();
    hp_draw();
    cd_draw();
    Boss_draw();
    purple_draw();
    yellow_draw();
    bullet_draw();
    al_draw_filled_rectangle( 1200, 50, 1200+(100*Boss_HP/300),60 ,al_map_rgb(255,0,0));
    //boundary1-3
    memset(map,0,sizeof(map));
    for(int i=0;i<=1400;i++){
        map[i][780]=1;
        for(int j=0;j<=70;j++){
            if((i>=200 && i<=380) || (i>=850 && i<=1030)){
                map[i][j+130]=1;
                map[i][j+550]=1;
            }
        }
    }
    for(int j=0;j<=780;j++){
        map[1250][j]=1;
        for(int i=0;i<=60;i++){
            if((j>=130 && j<=310) || (j>=440 && j<=580)){
                map[i+200][j]=1;
                map[i+970][j]=1;
            }
        }
    }
   for(int i=0;i<=100;i++){
        map[i+1250][365]=1;
        map[i+1250][430]=1;
        map[600][i+780]=1;
        map[650][i+780]=1;
   }
}
void level_1_3_destroy(int next){
    al_destroy_bitmap(background);
    npc1_destory();
    npc2_destory();
    bullet_destroy();
    character_destory();
    hp_destroy();
    cd_destroy();

    Boss_destory();
    purple_destroy();
    yellow_destroy();
}

void Hbridge_init(){
    background = al_load_bitmap("./image/horizon_bridge.png");
}
void Hbridge_draw(){
    al_draw_scaled_bitmap(background, 0, 0, 960, 640, 0, 0, 1350, 900, 0);
}
void Hbridge_destroy(){
    al_destroy_bitmap(background);
}

void Vbridge_init(){
    background = al_load_bitmap("./image/vertical_bridge.png");
}
void Vbridge_draw(){
    al_draw_scaled_bitmap(background, 0, 0, 960, 640, 0, 0, 1350, 900, 0);
}
void Vbridge_destroy(){
    al_destroy_bitmap(background);
}

void help_init(){
    font = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);
}
void help_process(ALLEGRO_EVENT event){
    if( event.type == ALLEGRO_EVENT_KEY_UP )
        if( event.keyboard.keycode == ALLEGRO_KEY_ENTER )
            change_scene(0);
}
void help_draw(){
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH/4, HEIGHT/4 , ALLEGRO_ALIGN_LEFT, "Press 'W', 'A', 'S', 'D' to move the character.");
    al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH/4, HEIGHT/4+30 , ALLEGRO_ALIGN_LEFT, "Press 'Space' to attack.");
    al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH/4, HEIGHT/4+60 , ALLEGRO_ALIGN_LEFT, "Press 'E' to use skill.");
    al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH/4, HEIGHT/4+90 , ALLEGRO_ALIGN_LEFT, "Press 'V' to heal.");
    al_draw_text(font, al_map_rgb(255, 255, 255), WIDTH/4, HEIGHT/4+180 , ALLEGRO_ALIGN_LEFT, "Press 'Enter' to return to the menu.");
}
void help_destroy(){
    al_destroy_font(font);
}

void game_over_init(){
    background = al_load_bitmap("./image/game_over.jpg");
    font = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);
}
void game_over_process(ALLEGRO_EVENT event){
    if( event.type == ALLEGRO_EVENT_KEY_UP )
        if( event.keyboard.keycode == ALLEGRO_KEY_ENTER )
            change_scene(0);

    if(txtTrans[5] + txtTransRate <= 0){
        txtTransRate = 5;
    }
    else if(txtTrans[5] + txtTransRate >= 255){
        txtTransRate = -5;
    }
    txtTrans[5] += txtTransRate;
}
void game_over_draw(){
    al_draw_scaled_bitmap(background, 0, 0, 1600, 900, 0, 0, 1350, 900, 0);
    al_draw_text(font, al_map_rgba(txtTrans[5], txtTrans[5], txtTrans[5], txtTrans[5]), WIDTH/2, HEIGHT/2+250 , ALLEGRO_ALIGN_CENTRE, "Press 'Enter' to return to menu.");
}
void game_over_destroy(){
    al_destroy_bitmap(background);
    al_destroy_font(font);
}

void game_complete_init(){
    background = al_load_bitmap("./image/you_win.jpg");
    /*win_song = al_load_sample("./sound/bgm.mp3");
    sample_instance = al_create_sample_instance(song);*/
    font = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);

    sample0 = al_load_sample("./sound/GG.mp3");
    ggsong = al_create_sample_instance(sample0);
    al_set_sample_instance_playmode(ggsong, ALLEGRO_PLAYMODE_ONCE);
    al_attach_sample_instance_to_mixer(ggsong, al_get_default_mixer());
    al_play_sample_instance(ggsong);
}
void game_complete_process(ALLEGRO_EVENT event){
    if( event.type == ALLEGRO_EVENT_KEY_UP )
        if( event.keyboard.keycode == ALLEGRO_KEY_ENTER )
            change_scene(0);

    if(txtTrans[5] + txtTransRate <= 0){
        txtTransRate = 5;
    }
    else if(txtTrans[5] + txtTransRate >= 255){
        txtTransRate = -5;
    }
    txtTrans[5] += txtTransRate;
}
void game_complete_draw(){
    al_draw_scaled_bitmap(background, 0, 0, 612, 612, 0, 0, 1350, 900, 0);
    al_draw_text(font, al_map_rgba(txtTrans[5], txtTrans[5], txtTrans[5], txtTrans[5]), WIDTH/2, HEIGHT/2+250 , ALLEGRO_ALIGN_CENTRE, "Press 'Enter' to return to menu.");
}
void game_complete_destroy(){
    al_destroy_bitmap(background);
    al_destroy_font(font);
    al_destroy_sample_instance(ggsong);
}

void change_scene(int next_window){
    if(next_window == current_window)   return;

    switch(current_window){
    case 0:
        menu_destroy();
        break;
    case 1:
        choose_character_destroy();
        break;
    case 2:
        Hbridge_destroy();
        break;
    case 3:
        Vbridge_destroy();
        break;
    case 4:
        help_destroy();
        break;
    case 5:
        game_over_destroy();
        break;
    case 6:
        game_complete_destroy();
        break;
    case 11:
        level_1_1_destroy(next_window);
        break;
    case 12:
        level_1_2_destroy(next_window);
        break;
    case 13:
        level_1_3_destroy(next_window);
        break;
    }

    current_window = next_window;
    switch(next_window){
    case 0:
        menu_init();
        break;
    case 1:
        choose_character_init();
        break;
    case 2:
        Hbridge_init();
        break;
    case 3:
        Vbridge_init();
        break;
    case 4:
        help_init();
        break;
    case 5:
        game_over_init();
        break;
    case 6:
        game_complete_init();
        break;
    case 11:
        level_1_1_init();
        break;
    case 12:
        level_1_2_init();
        break;
    case 13:
        level_1_3_init();
        break;
    case 100:
        break;
    }
}

void cd_init(){
    font = al_load_ttf_font("./font/MinimalPixelFont.ttf",40,0);
}

void cd_draw(){
    if(cd_t<=1000) al_draw_text(font, al_map_rgb(255, 255, 255), 1200 , 800 , ALLEGRO_ALIGN_LEFT, "CD : 5");
    else if(cd_t<=2000) al_draw_text(font, al_map_rgb(255, 255, 255),1200 , 800 , ALLEGRO_ALIGN_LEFT, "CD : 4");
    else if(cd_t<=3000) al_draw_text(font, al_map_rgb(255, 255, 255),1200 , 800 , ALLEGRO_ALIGN_LEFT, "CD : 3");
    else if(cd_t<=4000) al_draw_text(font, al_map_rgb(255, 255, 255), 1200 , 800 , ALLEGRO_ALIGN_LEFT, "CD : 2");
    else if(cd_t<=5000) al_draw_text(font, al_map_rgb(255, 255, 255), 1200 , 800 , ALLEGRO_ALIGN_LEFT, "CD : 1");
    else  al_draw_text(font, al_map_rgb(255, 255, 255), 1200 , 800 , ALLEGRO_ALIGN_LEFT, "CD : Ready");
}

void cd_destroy(){
    al_destroy_font(font);
}

