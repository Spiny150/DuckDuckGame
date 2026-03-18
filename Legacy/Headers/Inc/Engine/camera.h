#ifndef CAMERA_H
#define CAMERA_H

#include <SDL2/SDL.h>

typedef struct Camera {
    SDL_FRect position;
    float vX;
    void (*update)();
} Camera;

Camera* CreateCamera(int width, int height);
void camera_update(void* self);

#endif