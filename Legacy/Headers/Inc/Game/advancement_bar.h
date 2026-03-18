#ifndef ADVANCEMENT_BAR_H
#define ADVANCEMENT_BAR_H

#include "window_manager.h"
#include "entity.h"

Entity* advancement_bar_initialize(WindowManager* WM);
void advancement_bar_update(void* self);
#endif