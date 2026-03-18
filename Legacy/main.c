#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include "fps_system.h"
#include "window_manager.h"
#include "entity.h"
#include "physics.h"
#include "toolbox.h"
#include "world_objects.h"
#include "render.h"
#include "game_manager.h"
#include "player_scripts.h"
#include "floor.h"
#include "advancement_bar.h"
#include "io_manager.h"
#include "engine.h"

int main() {
    //INITIALISATION JEU
    srand(time(NULL));

    //INITIALISATION GENERALE
    SDL_Event event;

    // On pourrait fusionner le engineData avec le window manager car sémentiquement ils gèrent tous les deux le programme et non le jeu en tant que tel
    WindowManager* WM = CreateWindowManager(800, 600, "DuckDuckGame");
    if (WM == NULL) return 1;

    EngineData* engineData = createEngineData();

// ------------- Game specific --------------//
    WorldObjects* WO = CreateWorldObjects(WM);
    EntityList* World = CreateEntityList();
    WO->World = World;


    InitializeGameEntities(WM, WO, engineData);


    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        Entity* currentEntity = WO->World->elements[i];

        if (currentEntity->scripts && currentEntity->scripts->start) {
            currentEntity->scripts->start(currentEntity);
        }
    }
    engineData->tickGame = TickGameFrame;
// ------------- Game specific --------------//


    // BOUCLE PRINCIPALE
    int quit = false;
    while (!quit) {
        manageHeldKeys(engineData->ioData);

        TickTimeManager(engineData->timeManager);

        while (SDL_PollEvent(&event)) {
            unsigned char* currentKey = &engineData->ioData->Keys[event.key.keysym.scancode];
            unsigned char* leftClick = &engineData->ioData->LeftClick;

            switch (event.type) {

                case SDL_QUIT:
                    quit = true;
                    break;

                case SDL_KEYDOWN:
                    if (*currentKey == Held) break;
                    *currentKey = Pressed;
                    break;

                case SDL_KEYUP:
                    *currentKey = Released;
                    break;

                case SDL_MOUSEBUTTONDOWN:
                    *leftClick = Pressed;
                    break;

                case SDL_MOUSEBUTTONUP:
                    *leftClick = Released;
                    break;

                case SDL_MOUSEMOTION: {
                    Vector2Int* mousePos = &engineData->ioData->MousePosition;
                    SDL_GetMouseState(&mousePos->x, &mousePos->y);
                    break;
                }
            }
        }

        if (engineData->tickGame) {
            engineData->tickGame(WO);
        }

        Render(WM, WO); //Render the WindowManager (WM) with the WorldsObjects (WO)
    }


    // Libération des ressources
    //UnloadWindowManager(&WM);
    //UnloadWindowElement(&personnage);

    return 0;
}