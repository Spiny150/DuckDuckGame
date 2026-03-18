#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "window_manager.h"
#include "entity.h"
#include "toolbox.h"
#include "world_objects.h"


typedef struct {
    Camera* camera;
    WorldObjects* WO;
    Entity* player;
    Entity* flag;
    Entity* advancement_bar;
    Entity* gray_filter;
    Entity* gameoverText;
    Entity* victoryText;
    GameState state;
    bool isPaused;
} GameManagerData;


Entity* game_manager_initialize(WindowManager* WM, WorldObjects* WO);
void game_manager_start(void* self);
void game_manager_update(void* self);
int check_game_over(Entity* player);
int check_game_win(Entity* player, Entity* flag);
void TickWOMovements(WorldObjects* WO);
void TickWOScripts(WorldObjects* WO);
void TickGameFrame(WorldObjects* WO);
void TickPauseGameFrame(WorldObjects* WO);

#endif