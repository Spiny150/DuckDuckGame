#ifndef FPS_SYSTEM_H
#define FPS_SYSTEM_H

#include <SDL2/SDL.h>

typedef struct {
    Uint64 lastMeasurementTime;
    int frameCountSinceLM; // (LM -> LastMeasurement)
    Uint64 lastFrameTime;
    double deltaTime;
} TimeManager;

TimeManager* CreateTimeManager();
void TickTimeManager(TimeManager* timeManager);

#endif