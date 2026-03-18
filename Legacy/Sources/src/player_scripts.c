#include "world_objects.h"
#include "player_scripts.h"
#include "game_manager.h"

Entity* player_initialize(WindowManager* WM, WorldObjects* WO) {
    Entity* player = CreateEntity(WM);
    player->tag = PlayerTag;
    EntityAddSprite(player, "DUCK.png");

    SDL_FRect rect = {0, 0, 0, -10};
    EntityAddCollider(player, &rect);

    EntityAddPhysics(player);

    EntityAddScripts(player);
    player->scripts->update = player_update;
    player->scripts->start = player_start;


    PlayerData* pdata = (PlayerData*) malloc(sizeof(PlayerData));
    pdata->camera = WM->camera;
    pdata->WO = WO;
    pdata->gameManager = NULL;
    player->entityData = pdata;



    return player;
}

void player_start(void* self) {
    Entity* player = (Entity*) self;

    PlayerData* pdata = (PlayerData*) player->entityData;


    WorldObjects* WO = pdata->WO;

    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        Entity* currentEntity = WO->World->elements[i];
        EntityTag currentEntityTag = currentEntity->tag;

        switch (currentEntityTag) {
            case GameManagerTag:
                pdata->gameManager = currentEntity;
                break;
        }
    }

    player->physics->velocity.x = pdata->camera->vX;

    Vector2 playerPos = {150, 300};
    SetEntityPos(player, playerPos);
}

void player_update(void* self) {
    // Code de l'update du joueur
    // MANAGE FORCES
    Entity* player = (Entity*) self;
    PlayerData* pdata = (PlayerData*) player->entityData;
    Camera* cam = pdata->camera;
    if (!player->engineData || !player->engineData->ioData) return;
    IO_Data* ioData = player->engineData->ioData;

    GameManagerData* gmData = (GameManagerData*) pdata->gameManager->entityData;
    bool isPaused = gmData->isPaused;

    if (isPaused) return;

    float centerOfScreenX = cam->position.x +
    (cam->position.w * .4) - 
    player->transform->scale.x / 2;

    float aimSpeed = cam->vX + 
        (3 * (centerOfScreenX - player->transform->position.x) /
        (cam->position.w / 2));


    //const Uint8* keyboardState = SDL_GetKeyboardState(NULL);

    if (ioData->Keys[SDL_SCANCODE_SPACE] == Pressed) {
        player->physics->velocity.y = -5;
        if (player->transform->position.x < centerOfScreenX) {
            player->physics->velocity.x = lerp(player->physics->velocity.x, aimSpeed, .2);
        }
    }
    if (ioData->Keys[SDL_SCANCODE_LSHIFT] == Held) {
        player->physics->velocity.y += 0.1;
    }

    player->physics->velocity.y += 0.2;
    if (player->transform->position.x < centerOfScreenX) {
        player->physics->velocity.x = lerp(player->physics->velocity.x, aimSpeed, .02);
    }
    player->physics->velocity.x = lerp(player->physics->velocity.x, 0, .002); //linear drag

    float from = player->transform->rotation;
    float to = player->physics->velocity.y * 5;//flattened_function(player->vY, 100, 0.5, 5);

    player->transform->rotation = lerp(from, to, .3);
    //player->angle = player->vY;
    //printf("vX : %f | vY : %f | A : %f\n | xy : %f %f", player->physics->velocity.x, player->physics->velocity.x, player->transform->rotation, player->transform->position.x, player->transform->position.y);
    fflush(stdout);
}