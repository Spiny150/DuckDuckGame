#ifndef PLAYER_SCRIPTS_H
#define PLAYER_SCRIPTS_H

#include "entity.h"

typedef struct {
    Camera* camera;
    WorldObjects* WO;
    Entity* gameManager;
} PlayerData;

void player_update(void* self);
void player_start(void* self);
Entity* player_initialize(WindowManager* WM, WorldObjects* WO);

#endif