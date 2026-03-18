#ifndef RENDER_H
#define RENDER_H

#include "window_manager.h"
#include "world_objects.h"
#include "entity.h"

void Render(WindowManager* WM, WorldObjects* WO);
void RenderEntity(WindowManager* WM, Entity* entity);

#endif