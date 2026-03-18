#ifndef TAGS_REPOSITORY_H
#define TAGS_REPOSITORY_H

typedef enum {
    UndefinedTag, //Tag non défini pour les objets qui n'en on pas besoin
    PlayerTag,
    EndFlagTag,
    AdvancementBarTag,
    GrayFilterTag, 
    GameoverTextTag,
    VictoryTextTag,
    GameManagerTag,
} EntityTag;

typedef enum GameState {Lost, Won, Running} GameState;

#endif