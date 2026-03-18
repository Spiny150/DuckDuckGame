#include "wall_scripts.h"

Entity* obstacle_initialize(WindowManager* WM) {
    if (!WM) return NULL;

    Entity* obstacle = CreateEntity(WM);

    Entity* wall1 = CreateEntity(WM);
    Entity* wall2 = CreateEntity(WM);

    int interSpace = 200;

    EntityAddCollider(wall1, NULL);
    EntityAddCollider(wall2, NULL);

    EntityAddPhysics(wall1);
    EntityAddPhysics(wall2);
    wall1->physics->bounciness = 1;
    wall2->physics->bounciness = 1;

    EntityAddSprite(wall1, "tuyau.png");
    EntityAddSprite(wall2, "tuyau.png");
    wall1->render->flip = SDL_FLIP_VERTICAL;

    Vector2 wall1pos = {0, -wall1->transform->scale.y};
    Vector2 wall2pos = {0, interSpace};
    SetEntityPos(wall1, wall1pos);
    SetEntityPos(wall2, wall2pos);

    AddChild(obstacle, wall1);
    AddChild(obstacle, wall2);

    return obstacle;
}

Entity* wallgroup_initialize(WindowManager* WM) {
    if (!WM) return NULL;

    Entity* wallgroup = CreateEntity(WM);

    Entity* obstacle1 = obstacle_initialize(WM);
    Entity* obstacle2 = obstacle_initialize(WM);
    Entity* obstacle3 = obstacle_initialize(WM);
    Entity* obstacle4 = obstacle_initialize(WM);

    float interDist = 212.5;

    Vector2 obs1pos = {interDist, 0};
    Vector2 obs2pos = {interDist*2, 0};
    Vector2 obs3pos = {interDist*3, 0};
    Vector2 obs4pos = {interDist*4, 0};
    SetEntityPos(obstacle1, obs1pos);
    SetEntityPos(obstacle2, obs2pos);
    SetEntityPos(obstacle3, obs3pos);
    SetEntityPos(obstacle4, obs4pos);

    EntityAddScripts(obstacle1);
    EntityAddScripts(obstacle2);
    EntityAddScripts(obstacle3);
    EntityAddScripts(obstacle4);
    obstacle1->scripts->update = obstacle_update;
    obstacle2->scripts->update = obstacle_update;
    obstacle3->scripts->update = obstacle_update;
    obstacle4->scripts->update = obstacle_update;


    obstacle1->isIntangible = 1;
    obstacle2->isIntangible = 1;
    obstacle3->isIntangible = 1;
    obstacle4->isIntangible = 1;

    AddChild(wallgroup, obstacle1);
    AddChild(wallgroup, obstacle2);
    AddChild(wallgroup, obstacle3);
    AddChild(wallgroup, obstacle4);


    return wallgroup;
}

void obstacle_update(void* self) {

    //char difficulty = 1;

    Entity* obstacle = (Entity*) self;
    Camera* cam = obstacle->WM->camera;

    if (obstacle->transform->position.x + obstacle->transform->scale.x < cam->position.x) {
        obstacle->isIntangible = 0;
        int spawnHeight = 50 + (rand() % 150);
        Vector2 newPos = {cam->position.x + cam->position.w, spawnHeight};
        SetEntityPos(obstacle, newPos);

        for (unsigned i = 0; i < obstacle->childCount; ++i) {
            Entity* child = obstacle->childs + i;
            int randValue = rand() % 10;
            randValue = (randValue >= 10) ? 1 : 0;
            child->isIntangible = randValue;
        }
    }
}

/*
void wall_update(void* self) {
    // Code de l'update d'un mur
    WindowElement* wall = (WindowElement*) self;
    int camX = wall->WM->camera->position.x;
    if (wall->position->x < camX - wall->position->w) {
        int isTop = rand() % 2;
        if (isTop - 1) {
            int nb = rand() % 300;
            SetWEPosition(wall, camX + wall->WM->camera->position.w, 100 + nb - wall->position->h);

            wall->flip = SDL_FLIP_VERTICAL;
        } else {
            int nb = rand() % 300;
            SetWEPosition(wall, camX + wall->WM->camera->position.w, nb + 200);
            wall->flip = SDL_FLIP_NONE;
        }
    }
}
*/