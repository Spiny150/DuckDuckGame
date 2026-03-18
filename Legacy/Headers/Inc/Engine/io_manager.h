#ifndef IO_MANAGER_H
#define IO_MANAGER_H

#define MAX_KEYS 350

typedef enum KeyState {Pressed, Held, Released} KeyState;

typedef struct Vector2Int {
    int x;
    int y;
} Vector2Int;

typedef struct {
    unsigned char Keys[MAX_KEYS];
    unsigned char LeftClick;
    Vector2Int MousePosition;
} IO_Data;

IO_Data* createIOData();
void manageHeldKeys(IO_Data* ioData);
void printKeys(IO_Data* ioData);

#endif