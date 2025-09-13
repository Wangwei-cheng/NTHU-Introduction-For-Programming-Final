#include "global.h"

// variables for global usage
const float FPS = 60.0;
const int WIDTH = 1350;
const int HEIGHT = 900;
ALLEGRO_EVENT_QUEUE *event_queue = NULL;
ALLEGRO_TIMER *fps = NULL;
bool key_state[ALLEGRO_KEY_MAX] = {false};
// 0: start scene, 1: choose character, 2: Hbridge, 3: Vbridge, 4: help, 5: game over, 11: level1-1, 12, level1-2
int current_window = 0;
double HP = 5;
int map[2000][1000];
int location_chara_x, location_chara_y;
int boss_x=4000, boss_y=400;
int location_npc1_x[10], location_npc1_y[10];
int location_npc2_x[10], location_npc2_y[10];
float cd_t=5.0;
int Boss_HP=300;
