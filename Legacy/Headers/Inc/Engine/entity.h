#ifndef ENTITY_H
#define ENTITY_H

#include <SDL2/SDL.h>
#include <stdbool.h>
#include "window_manager.h"
#include "tags_repository.h"
#include "engine.h"

// Properties
typedef struct Vector2 {
    float x, y;
} Vector2;

// Components
typedef struct ColliderComponent { // OK
    SDL_FRect rect;
} ColliderComponent;

typedef struct PhysicsComponent {
    Vector2 nextPosition;
    Vector2 velocity;
    float bounciness;
} PhysicsComponent;

typedef struct RenderComponent { // OK
    SDL_Texture* texture;
    SDL_RendererFlip flip;
    SDL_FRect* srcRect;
    SDL_FRect maxSrcRect;
} RenderComponent;

typedef struct ScriptComponent { // OK
    void (*update)(void*);
    void (*start)(void*);
} ScriptComponent;

typedef struct TransformComponent {
    Vector2 position;
    //Vector2 worldPosition;
    Vector2 scale;
    float rotation;
} TransformComponent;

typedef struct Entity Entity;
typedef struct Entity {
    TransformComponent* transform;
    ColliderComponent* collider;
    PhysicsComponent* physics;
    ScriptComponent* scripts;
    RenderComponent* render;
    Entity* father;
    Entity* childs;
    unsigned childCount;
    EntityTag tag;
    WindowManager* WM;
    int isIntangible;
    void* entityData;
    EngineData* engineData;
} Entity;

typedef struct EntityList {
    Entity** elements;
    int elementCount;
} EntityList;


Entity* CreateEntity(WindowManager* WM);
EntityList* CreateEntityList();
void EntityListAddElement(EntityList* list, Entity* element);
void EntityAddSprite(Entity* entity, char* image_name);
void EntityAddCollider(Entity* entity, SDL_FRect* rect);
void EntityAddPhysics(Entity* entity);
void EntityAddScripts(Entity* entity);
void SetEntityPos(Entity* entity, Vector2 position);
void EntityApplyNextPosition(Entity* entity);
void addVector2(Vector2* dest, Vector2* src);
Vector2 multVector2(Vector2* vect, float k);
void subVector2(Vector2* dest, Vector2* src);
void CopyVector2(Vector2* dest, Vector2* src);
void GetRectFromVector2(SDL_FRect* rect, Vector2* position, Vector2* scale);
void AddChild(Entity* parent, Entity* child);
void RunScript(Entity* entity);
void EntitySetSrc(Entity* entity, SDL_FRect* imageSourceRect);

#endif