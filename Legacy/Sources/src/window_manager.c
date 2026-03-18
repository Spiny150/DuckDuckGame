#include "window_manager.h"

void UnloadWindowManager(WindowManager** WM) {
    if (WM == NULL) return;

    // Obtenir les flags d'initialisation actuels
    int sdlFlags = SDL_WasInit(0);
    int sdlImgFlags = IMG_Init(0);

    if ((*WM)->renderer != NULL) {
        SDL_DestroyRenderer((*WM)->renderer);
        (*WM)->renderer = NULL;
    }
    if ((*WM)->window != NULL) {
        SDL_DestroyWindow((*WM)->window);
        (*WM)->window = NULL;
    }
    if ((sdlImgFlags & IMG_INIT_PNG) != 0) IMG_Quit();
    if ((sdlFlags & SDL_INIT_VIDEO) != 0) SDL_Quit();

    free(*WM);
    (*WM) = NULL;
}

WindowManager* CreateWindowManager(int width, int height, char* windowName) {

    // Allouer dynamiquement un WindowManager
    WindowManager* WM = (WindowManager*) malloc(sizeof(WindowManager));
    if (!WM) {
        printf("Erreur d'allocation mémoire pour WindowManager\n");
        return NULL;
    }
    WM->renderer = NULL;
    WM->window = NULL;

    Camera* camera = CreateCamera(width, height);
    if (!camera) {
        printf("Erreur lors de la création de la caméra\n");
        UnloadWindowManager(&WM);
        return NULL;
    }
    WM->camera = camera;

    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Erreur SDL_Init: %s\n", SDL_GetError());
        return NULL;
    }

    // Initialisation de SDL_image pour charger des images
    if (IMG_Init(IMG_INIT_PNG) == 0) {
        printf("Erreur IMG_Init: %s\n", IMG_GetError());
        UnloadWindowManager(&WM);
        return NULL;
    }

    // Création de la fenêtre
    SDL_Window* window = SDL_CreateWindow(
        windowName,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        camera->position.w, camera->position.h,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        printf("Erreur SDL_CreateWindow: %s\n", SDL_GetError());
        UnloadWindowManager(&WM);
        return NULL;
    }
    WM->window = window;

    // Création du renderer (le contexte de rendu)
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (!renderer) {
        printf("Erreur SDL_CreateRenderer: %s\n", SDL_GetError());
        UnloadWindowManager(&WM);
        return NULL;
    }
    WM->renderer = renderer;

    return WM;
}