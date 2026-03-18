#ifndef WINDOW_MANAGER_H
#define WINDOW_MANAGER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "camera.h"

typedef struct WindowManager {
    SDL_Window* window;
    SDL_Renderer* renderer;
    Camera* camera;
} WindowManager;

void UnloadWindowManager(WindowManager** WM);
WindowManager* CreateWindowManager(int width, int height, char* windowName);

#endif