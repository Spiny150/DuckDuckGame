#include "world_objects.h"
#include "advancement_bar.h"

Entity* advancement_bar_initialize(WindowManager* WM) {
    Entity* advancement_bar = CreateEntity(WM);
    advancement_bar->tag = AdvancementBarTag;
    Entity* frame = CreateEntity(WM);
    Entity* fill = CreateEntity(WM);
    Camera* cam = WM->camera;

    EntityAddSprite(frame, "bar_frame.png");
    EntityAddSprite(fill, "bar_fill.png");

    Vector2 barPos = {cam->position.x + (cam->position.w /2) - (frame->transform->scale.x /2), cam->position.y + 10};
    SetEntityPos(advancement_bar, barPos);

    AddChild(advancement_bar, fill);
    AddChild(advancement_bar, frame);

    EntityAddScripts(advancement_bar);
    advancement_bar->scripts->update = advancement_bar_update;

    SDL_FRect srcRect = {0, 0, 0, 10};
    EntitySetSrc(advancement_bar->childs, &srcRect);
    //advancement_bar->childs[0].render->srcRect = &srcRect;

    advancement_bar->tag = AdvancementBarTag;
    return advancement_bar;
}

void advancement_bar_update(void* self) {
    Entity* advancement_bar = (Entity*) self;
    Camera* cam = advancement_bar->WM->camera;

    Vector2 barPos = {cam->position.x + (cam->position.w /2) - (advancement_bar->transform->scale.x /2), cam->position.y + 10};
    SetEntityPos(advancement_bar, barPos);

}