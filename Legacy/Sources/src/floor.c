#include "floor.h"

Entity* floor_initialize(WindowManager* WM) {

    Entity* floorContainer = CreateEntity(WM);

    Entity* floor1 = CreateEntity(WM);
    Entity* floor2 = CreateEntity(WM);
    EntityAddSprite(floor1, "ground.png");
    EntityAddSprite(floor2, "ground.png");

    SDL_FRect colliderOffset = {0, 23, 0, 0};
    EntityAddCollider(floor1, &colliderOffset);
    EntityAddCollider(floor2, &colliderOffset);

    Camera* camera = WM->camera;
    Vector2 position1 = {0, camera->position.h - 100};
    Vector2 position2 = {floor1->transform->scale.x, position1.y};

    SetEntityPos(floor1, position1);
    SetEntityPos(floor2, position2);

    EntityAddScripts(floor1);
    EntityAddScripts(floor2);
    floor1->scripts->update = floor_update;
    floor2->scripts->update = floor_update;

    AddChild(floorContainer, floor1);
    AddChild(floorContainer, floor2);

    return floorContainer;
}

void floor_update(void* self) {
    Entity* floor = (Entity*)self;
    Camera* cam = floor->WM->camera;

    if (floor->transform->position.x + floor->transform->scale.x < cam->position.x) {
        floor->transform->position.x += floor->transform->scale.x * 2;
    }
}