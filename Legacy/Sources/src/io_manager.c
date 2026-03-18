#include "io_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

IO_Data* createIOData() {
    IO_Data* data = malloc(sizeof(IO_Data));
    
    memset(data->Keys, Released, MAX_KEYS);
    data->LeftClick = Released;
    
    Vector2Int mousePos = {0, 0};
    data->MousePosition = mousePos;



    return data;
}

void manageHeldKeys(IO_Data* ioData) {
    for (unsigned i = 0; i < MAX_KEYS; ++i) {
        if (ioData->Keys[i] == Pressed) ioData->Keys[i] = Held;
    }
    if (ioData->LeftClick == Pressed) ioData->LeftClick = Held;
}


void printKeys(IO_Data* ioData) {
    for (unsigned i = 0; i < MAX_KEYS; ++i) {
        if (ioData->Keys[i] != Released) printf("key %d -> %d\n", i, ioData->Keys[i]);
    }
    if (ioData->LeftClick != Released) printf("Click status: %d\n", ioData->LeftClick);
    printf("Mouse X: %d | Y: %d\n", ioData->MousePosition.x, ioData->MousePosition.y);
}