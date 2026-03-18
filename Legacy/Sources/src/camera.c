#include "camera.h"

Camera* CreateCamera(int width, int height) {

    // Allouer dynamiquement un WindowManager
    Camera* camera = (Camera*) malloc(sizeof(Camera));

    if (!camera) {
        printf("Erreur d'allocation mémoire pour la caméra\n");
        return NULL;
    }

    camera->position.x = 0;
    camera->position.y = 0;
    camera->position.w = width;
    camera->position.h = height;

    camera->vX = 5;

    camera->update = camera_update;

    return camera;
}

void camera_update(void* self) {
    Camera* camera = (Camera*)self;
    camera->position.x += camera->vX;
    //camera->vX += .001;
}