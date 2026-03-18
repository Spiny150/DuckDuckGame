#include "engine.h"

EngineData* createEngineData() {
    EngineData* engineData = (EngineData*) malloc(sizeof(EngineData));
    if (!engineData) return NULL;

    engineData->ioData = createIOData();
    engineData->timeManager = CreateTimeManager();
    engineData->tickGame = NULL;

    return engineData;
}