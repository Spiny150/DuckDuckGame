#ifndef WALL_SCRIPTS_H
#define WALL_SCRIPTS_H

#include "entity.h"

Entity* obstacle_initialize(WindowManager* WM);
Entity* wallgroup_initialize(WindowManager* WM);
void obstacle_update(void* self);

#endif