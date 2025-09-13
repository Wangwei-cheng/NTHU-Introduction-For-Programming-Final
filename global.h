#ifndef GLOBAL_H_INCLUDED
#define GLOBAL_H_INCLUDED
#define GAME_TERMINATE -1
#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include<time.h>
#include <math.h>

// note that you can't assign initial value here!
extern const float FPS;
extern const int WIDTH;
extern const int HEIGHT;
extern int current_window;
extern double HP;
extern bool key_state[ALLEGRO_KEY_MAX];
extern ALLEGRO_EVENT_QUEUE *event_queue;
extern ALLEGRO_TIMER *fps;
extern int location_chara_x, location_chara_y;
extern int boss_x, boss_y;
extern int location_npc1_x[10], location_npc1_y[10];
extern int location_npc2_x[10], location_npc2_y[10];
extern int map[2000][1000];
extern float cd_t;
extern int Boss_HP;
#endif
