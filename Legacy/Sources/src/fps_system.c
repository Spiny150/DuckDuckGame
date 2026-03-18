#include "fps_system.h"

TimeManager* CreateTimeManager() {
    TimeManager* timeManager = (TimeManager*)malloc(sizeof(TimeManager));
    if (!timeManager) return NULL;

    Uint64 currentTime = SDL_GetTicks64();

    timeManager->lastMeasurementTime = currentTime;
    timeManager->frameCountSinceLM = 0;

    timeManager->lastFrameTime = 0;
    timeManager->deltaTime = 0;

    return timeManager;
}

void TickTimeManager(TimeManager* timeManager) {

    Uint64 currentTime = SDL_GetTicks64();

    Uint64 timeElapsedSinceLM = currentTime - timeManager->lastMeasurementTime;
    timeManager->frameCountSinceLM++;

    if (timeElapsedSinceLM >= 1000) {  // Mise à jour toutes les secondes
        float fps = timeManager->frameCountSinceLM / (timeElapsedSinceLM / 1000.0f);

        printf("FPS: %.2f\n", fps);
        fflush(stdout);
        timeManager->lastMeasurementTime = currentTime;
        timeManager->frameCountSinceLM = 0;
    }


    short dtMs = currentTime - timeManager->lastFrameTime;
    double deltaTime = (double)dtMs / 1000;
    timeManager->deltaTime = deltaTime;
    //printf("dtMs : %lf\n", deltaTime);
        fflush(stdout);
    timeManager->lastFrameTime = currentTime;
}