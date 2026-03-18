#ifndef WORLD_OBJECTS_H
#define WORLD_OBJECTS_H

#include "entity.h"
#include "player_scripts.h"
#include "wall_scripts.h"
#include "floor.h"
#include "background.h"
#include "toolbox.h"

typedef struct WorldObjects {
    EntityList* World;
    Entity* player;
} WorldObjects;

WorldObjects* CreateWorldObjects(WindowManager* WM);
void InitializeGameEntities(WindowManager* WM, WorldObjects* WO, EngineData* engineData);

#endif