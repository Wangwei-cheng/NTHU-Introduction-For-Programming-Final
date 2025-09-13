#include "global.h"
#include "charater.h"
#include "npc1.h"
#include "npc2.h"
#include "BOSS.h"
#include "purple.h"

extern int terminal_command;

void hp_init();
void hp_draw();
void hp_destroy();

void menu_init();
void menu_process(ALLEGRO_EVENT event);
void menu_draw();
void menu_destroy();

void choose_character_init();
void choose_character_draw();
void choose_character_destroy();

void level_1_1_init();
void level_1_1_draw();
void level_1_1_destroy();

void level_1_2_init();
void level_1_2_draw();
void level_1_2_destroy();

void level_1_3_init();
void level_1_3_draw();
void level_1_3_destroy();

void Hbridge_init();
void Hbridge_draw();
void Hbridge_destroy();

void Vbridge_init();
void Vbridge_draw();
void Vbridge_destroy();

void help_init();
void help_process(ALLEGRO_EVENT event);
void help_draw();
void help_destroy();

void game_over_init();
void game_over_process(ALLEGRO_EVENT event);
void game_over_draw();
void game_over_destroy();

void change_scene(int);
