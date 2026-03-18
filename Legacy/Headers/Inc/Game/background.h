#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "entity.h"


Entity* background_initialize(WindowManager* WM);
void background_update(void* self);

#endif