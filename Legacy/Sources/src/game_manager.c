#include "game_manager.h"
#include "world_objects.h"
#include "physics.h"

Entity* game_manager_initialize(WindowManager* WM, WorldObjects* WO) {
    Entity* gameManager = CreateEntity(WM);
    if (!gameManager) return NULL;

    EntityAddScripts(gameManager);
    gameManager->scripts->update = game_manager_update;
    gameManager->scripts->start = game_manager_start;


    GameManagerData* gmdata = (GameManagerData*) malloc(sizeof(GameManagerData));
    gmdata->camera = WM->camera;
    gmdata->WO = WO;
    gmdata->advancement_bar = NULL;
    gmdata->flag = NULL;
    gmdata->player = NULL;
    gmdata->gray_filter = NULL;
    gmdata->gameoverText = NULL;
    gmdata->victoryText = NULL;
    gmdata->state = Running;
    gmdata->isPaused = false;
    
    gameManager->entityData = gmdata;
    return gameManager;
}

void game_manager_start(void* self) {

    Entity* GM = (Entity*) self;
    GameManagerData* data = (GameManagerData*) GM->entityData;

    WorldObjects* WO = data->WO;

    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        Entity* currentEntity = WO->World->elements[i];
        EntityTag currentEntityTag = currentEntity->tag;

        switch (currentEntityTag) {
            case PlayerTag:
                data->player = currentEntity;
                break;

            case EndFlagTag:
                data->flag = currentEntity;
                break;

            case AdvancementBarTag:
                data->advancement_bar = currentEntity;
                break;

            case GameoverTextTag:
                data->gameoverText = currentEntity;
                break;

            case GrayFilterTag:
                data->gray_filter = currentEntity;
                break;

            case VictoryTextTag:
                data->victoryText = currentEntity;
                break;
        }
    }
}

void game_manager_update(void* self) {
    Entity* GM = (Entity*) self;
    GameManagerData* data = (GameManagerData*) GM->entityData;

    Entity* player = data->player;
    Entity* flag = data->flag;
    Entity* advancement_bar = data->advancement_bar;
    Entity* gray_filter = data->gray_filter;
    Entity* victoryText = data->victoryText;
    Entity* gameoverText = data->gameoverText;

    Camera* camera = data->camera;
    GameState state = data->state;
    bool isPaused = data->isPaused;
    EngineData* engineData = GM->engineData;
    //engineData->tickGame = GameRunningCallback;

    // ------------- Move into advancement bar update --------------
    SDL_FRect srcRect = *advancement_bar->childs[0].render->srcRect; //très moche, à changer
    
    srcRect.w = (player->transform->position.x / flag->transform->position.x) * advancement_bar->childs[0].render->maxSrcRect.w;
    
    EntitySetSrc(advancement_bar->childs, &srcRect);
    // -------------------------------------------------------------

    if (!GM->engineData || !GM->engineData->ioData) return;
    IO_Data* ioData = GM->engineData->ioData;

    if (ioData->Keys[SDL_SCANCODE_ESCAPE] == Pressed){
        isPaused = !isPaused;

        if (isPaused) {
            engineData->tickGame = TickPauseGameFrame;
        } else {
            engineData->tickGame = TickGameFrame;
        }
    }

    if (!isPaused || state != Running) {

        if (check_game_over(player) && state == Running) {
            advancement_bar->isIntangible = 1; // A remplacer par fonction "displayFailScreen()"
            gameoverText->isIntangible = 0;
            gray_filter->isIntangible = 0;
            state = Lost;
        }
        if (check_game_win(player, flag) && state == Running) {
            advancement_bar->isIntangible = 1;
            victoryText->isIntangible = 0;
            gray_filter->isIntangible = 0;
            state = Won;
        }

        camera->update(camera);
        // Changer par update dans l'objet lui meme 
        // En gros objet LostScreen dont le script le positionne au bon endroit
        if (state == Lost) {
            gray_filter->transform->position.x = camera->position.x;
            camera->vX = lerp(camera->vX, 0, .025);

            Vector2 gameoverPos = 
            {
                camera->position.x +
                    (camera->position.w / 2) -
                    (gameoverText->transform->scale.x / 2),
                camera->position.h / 4 -
                    (gameoverText->transform->scale.y / 2)
            };
            gameoverText->transform->position = gameoverPos;
        }

        if (state == Won) {
            gray_filter->transform->position.x = camera->position.x;
            camera->vX = lerp(camera->vX, 0, .025);

            Vector2 victoryPos =
            {
                camera->position.x +
                    (camera->position.w / 2) -
                    (victoryText->transform->scale.x / 2),
                camera->position.h / 4 -
                    (victoryText->transform->scale.y / 2)
            };
            victoryText->transform->position = victoryPos;

        }
    }
    data->state = state;
    data->isPaused = isPaused;
}

int check_game_over(Entity* player) {
    Camera* camera = player->WM->camera;
    if (player->transform->position.x + player->transform->scale.x < camera->position.x) {
        return 1;
    }
    return 0;
}

int check_game_win(Entity* player, Entity* flag) {
    if (player->transform->position.x > flag->transform->position.x) {
        return 1;
    }
    return 0;
}

void TickWOMovements(WorldObjects* WO) {

    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        CalculateNextPosition(WO->World->elements[i]);
    }

    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        ManageCollision(WO->player, WO->World->elements[i]);
    }
    
    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        EntityApplyNextPosition(WO->World->elements[i]);
    }
}

void TickWOScripts(WorldObjects* WO) {
    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        RunScript(WO->World->elements[i]);
    }
}

void TickGameFrame(WorldObjects* WO) {
    TickWOScripts(WO);
    TickWOMovements(WO);
}

void TickPauseGameFrame(WorldObjects* WO) {
    TickWOScripts(WO);
}