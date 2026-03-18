#include "world_objects.h"

Entity* background_initialize(WindowManager* WM) {
    if (!WM) return NULL;
    Entity* background = CreateEntity(WM);
    if (!background) return NULL;
    EntityAddScripts(background);
    background->scripts->update = background_update;

    Entity* bg1 = CreateEntity(WM);
    if (!bg1) return NULL;
    Entity* bg2 = CreateEntity(WM);
    if (!bg2) return NULL;

    EntityAddSprite(bg1, "sky.png");
    EntityAddSprite(bg2, "sky.png");

    Vector2 bg2Pos = {bg1->transform->scale.x, 0};
    SetEntityPos(bg2, bg2Pos);

    AddChild(background, bg1);
    AddChild(background, bg2);

    return background;
}

void background_update(void* self) {
    Entity* background = (Entity*) self;
    Camera* camera = background->WM->camera;

    background->transform->position.x = camera->position.x * .9;
    background->transform->position.y = camera->position.y;

    for (unsigned i = 0; i < background->childCount; ++i) {
        int bgXpos = background->transform->position.x + background->childs[i].transform->position.x;
        if (bgXpos + background->childs[i].transform->scale.x < camera->position.x) {
            background->childs[i].transform->position.x += background->childs[i].transform->scale.x * 2;
        }
    }
}