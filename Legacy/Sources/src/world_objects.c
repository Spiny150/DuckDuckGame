#include "world_objects.h"
#include "game_manager.h"
#include "advancement_bar.h"

WorldObjects* CreateWorldObjects(WindowManager* WM) {

    WorldObjects* WO = (WorldObjects*) malloc(sizeof(WorldObjects));
    WO->World = NULL;
    WO->player = NULL;

    return WO;
}

void InitializeGameEntities(WindowManager* WM, WorldObjects* WO, EngineData* engineData) {

    Entity* GameManager = game_manager_initialize(WM, WO);
    GameManager->tag = GameManagerTag;
    if (!GameManager) return;

    Entity* background = background_initialize(WM);
    if (!background) return;

    Entity* obstacles = wallgroup_initialize(WM);
    if (obstacles == NULL) return;

    Entity* player = player_initialize(WM, WO);
    if (!player) return;
    WO->player = player;

    Entity* floor = floor_initialize(WM);
    if (!floor) return;

    Entity* flag = CreateEntity(WM);
    if (!flag) return;
    flag->tag = EndFlagTag;
    EntityAddSprite(flag, "flag.png");
    Vector2 flagPos = {8000, 0};
    SetEntityPos(flag, flagPos);

    Entity* adv_bar = advancement_bar_initialize(WM);
    if (!adv_bar) return;

    Entity* gray_filter = CreateEntity(WM);
    if (!gray_filter) return;
    gray_filter->isIntangible = 1;
    gray_filter->tag = GrayFilterTag;
    EntityAddSprite(gray_filter, "gray_filter.png");

    Entity* gameover = CreateEntity(WM);
    if (!gameover) return;
    gameover->isIntangible = 1;
    gameover->tag = GameoverTextTag;
    EntityAddSprite(gameover, "gameover.png");

    Entity* victoryText = CreateEntity(WM);
    if (!victoryText) return;
    victoryText->isIntangible = 1;
    victoryText->tag = VictoryTextTag;
    EntityAddSprite(victoryText, "victory.png");

    EntityListAddElement(WO->World, background);
    EntityListAddElement(WO->World, obstacles);
    EntityListAddElement(WO->World, GameManager);
    EntityListAddElement(WO->World, player);
    EntityListAddElement(WO->World, floor);
    EntityListAddElement(WO->World, flag);
    EntityListAddElement(WO->World, adv_bar);
    EntityListAddElement(WO->World, gray_filter);
    EntityListAddElement(WO->World, gameover);
    EntityListAddElement(WO->World, victoryText);

    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        WO->World->elements[i]->engineData = engineData;
    }
}

