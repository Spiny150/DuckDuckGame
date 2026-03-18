#ifndef FLOOR_H
#define FLOOR_H

#include "entity.h"

Entity* floor_initialize(WindowManager* WM);
void floor_update(void* self);

#endif