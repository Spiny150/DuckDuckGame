#ifndef ENGINE_H
#define ENGINE_H

#include "io_manager.h"
#include "fps_system.h"

typedef struct WorldObjects WorldObjects;
typedef struct {
    IO_Data* ioData;
    TimeManager* timeManager;
    void (*tickGame)(WorldObjects* WO);
} EngineData;

EngineData* createEngineData();

#endif