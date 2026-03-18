#ifndef PHYSICS_H
#define PHYSICS_H

#include "entity.h"

void CalculateNextPosition(Entity* entity);
void ManageCollision(Entity* impactor, Entity* target);
void ResolveCollision(Entity* impactor, Entity* target);

Vector2 resolveEntityPosition(Entity* entity, char positionMode);

#endif