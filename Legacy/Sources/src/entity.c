#include <stdbool.h>
#include "entity.h"
#include "window_manager.h"

Entity* CreateEntity(WindowManager* WM) {
    if (!WM) return NULL;

    Entity* entity = (Entity*) malloc(sizeof(Entity));
    if (!entity) {
        printf("Erreur d'allocation mémoire\n");
        return NULL;
    }

    TransformComponent* transform = (TransformComponent*) malloc(sizeof(TransformComponent));
    if (!transform) {
        printf("Erreur d'allocation mémoire\n");
        return NULL;
    }
    transform->position.x = 0;
    transform->position.y = 0;
    //transform->worldPosition = transform->position;
    transform->scale.x = 0;
    transform->scale.y = 0;
    transform->rotation = 0;
    entity->transform = transform;

    entity->collider = NULL;
    entity->physics = NULL;
    entity->scripts = NULL;
    entity->render = NULL;
    entity->father = NULL;
    entity->childs = NULL;
    entity->childCount = 0;
    entity->WM = WM;
    entity->isIntangible = 0;
    entity->tag = UndefinedTag;
    entity->entityData = NULL;
    entity->engineData = NULL;

    return entity;
}

EntityList* CreateEntityList() {
    EntityList* list = (EntityList*)malloc(sizeof(EntityList));
    list->elements = NULL;
    list->elementCount = 0;
    return list;
}

void EntityListAddElement(EntityList* list, Entity* element) {
    if (!list || !element) return; // should show an error

    Entity** newList = (Entity**) realloc(list->elements, sizeof(Entity*) * list->elementCount + 1);
    if (!newList) return;
    newList[list->elementCount] = element;

    list->elements = newList;
    list->elementCount += 1;
}

void EntityAddSprite(Entity* entity, char* image_name) {

    WindowManager* WM = entity->WM;
    // Chargement de l'image dans une surface
    SDL_Surface* surface = IMG_Load(image_name);
    if (!surface) {
        printf("Erreur IMG_Load: %s\n", IMG_GetError());
        UnloadWindowManager(&WM);
        return;
    }

    // Création de la texture à partir de la surface
    SDL_Texture* texture = SDL_CreateTextureFromSurface(WM->renderer, surface);
    if (!texture) {
        printf("Erreur SDL_CreateTextureFromSurface: %s\n", SDL_GetError());
        SDL_FreeSurface(surface);
        UnloadWindowManager(&WM);
        return;
    }

    RenderComponent* render = (RenderComponent*) malloc(sizeof(RenderComponent));
    if (!render) {
        printf("Erreur d'allocation mémoire");
        SDL_FreeSurface(surface);
        UnloadWindowManager(&WM);
        return;
    }

    render->texture = texture;
    render->flip = SDL_FLIP_NONE;
    render->srcRect = NULL;
    entity->render = render;
    entity->transform->scale.x = surface->w;
    entity->transform->scale.y = surface->h;
    entity->render->maxSrcRect.x = 0;
    entity->render->maxSrcRect.y = 0;
    entity->render->maxSrcRect.w = surface->w;
    entity->render->maxSrcRect.h = surface->h;


    // Libération de la surface, elle n'est plus nécessaire après avoir créé la texture
    SDL_FreeSurface(surface);

    //return entity;
}

void EntitySetSrc(Entity* entity, SDL_FRect* imageSourceRect) {
    if (!entity || !entity->render) return;

    if (imageSourceRect) {
        SDL_FRect* srcRect = entity->render->srcRect;

        if (!srcRect) {
            srcRect = (SDL_FRect*) malloc(sizeof(SDL_FRect));
            if (!srcRect) return;
        }
        *srcRect = *imageSourceRect;

        if (srcRect->w > entity->render->maxSrcRect.w || srcRect->h > entity->render->maxSrcRect.h) {
            return;
        }


        entity->render->srcRect = srcRect;
        entity->transform->scale.x = srcRect->w;
        entity->transform->scale.y = srcRect->h;
    }
}

void EntityAddCollider(Entity* entity, SDL_FRect* rectOffset) {
    if (!entity) return;

    ColliderComponent* collider = (ColliderComponent*) malloc(sizeof(ColliderComponent));
    if (!collider) {
        printf("Erreur d'allocation mémoire");
        return;
    }

    if (rectOffset) {
        collider->rect = *rectOffset;
    } else {
        collider->rect.x = 0;
        collider->rect.y = 0;
        collider->rect.w = 0;
        collider->rect.h = 0;
    }
    entity->collider = collider;

}

void EntityAddPhysics(Entity* entity) {
    if (!entity) return;
    PhysicsComponent* physics = (PhysicsComponent*) malloc(sizeof(PhysicsComponent));
    if (!physics) {
        printf("Erreur d'allocation mémoire");
        return;
    }
    physics->nextPosition.x = 0;
    physics->nextPosition.y = 0;
    physics->velocity.x = 0;
    physics->velocity.y = 0;
    physics->bounciness = 0;
    entity->physics = physics;
}

void EntityAddScripts(Entity* entity) {
    if (!entity) return;
    ScriptComponent* scripts = (ScriptComponent*) malloc(sizeof(ScriptComponent));
    if (!scripts) {
        printf("Erreur d'allocation mémoire");
        return;
    }
    scripts->update = NULL;
    scripts->start = NULL;
    entity->scripts = scripts;


}

void addVector2(Vector2* dest, Vector2* src) {
    if (!dest || !src) return;
    dest->x += src->x;
    dest->y += src->y;
}

Vector2 multVector2(Vector2* vect, float k) {
    Vector2 newVect = {
        vect->x * k,
        vect->y * k,
    };
    return newVect;
}

void subVector2(Vector2* dest, Vector2* src) {
    if (!dest || !src) return;
    dest->x -= src->x;
    dest->y -= src->y;
}

void CopyVector2(Vector2* dest, Vector2* src) {
    if (!dest || !src) return;
    dest->x = src->x;
    dest->y = src->y;
}

void GetRectFromVector2(SDL_FRect* rect, Vector2* position, Vector2* scale) {
    if (!rect || !position || !scale) return;
    rect->x = position->x;
    rect->y = position->y;
    rect->w = scale->x;
    rect->h = scale->y;
}

void CopyFRect(SDL_FRect* dest, SDL_FRect* src) {
    if (!dest || !src) return;
    dest->x = src->x;
    dest->y = src->y;
    dest->w = src->w;
    dest->h = src->h;
}

void EntityApplyNextPosition(Entity* entity) {
    if (!entity) return;
    for (unsigned i = 0; i < entity->childCount; ++i) {
        EntityApplyNextPosition(entity->childs + i);
    }
    if (!entity->physics) return;
    entity->transform->position = entity->physics->nextPosition;
}

void SetEntityPos(Entity* entity, Vector2 position) {
    if (!entity) return;
    entity->transform->position = position;
}

void AddChild(Entity* parent, Entity* child) {
    if (!parent || !child) return;

    unsigned childCount = parent->childCount + 1;
    child->father = parent;

    parent->childs = (Entity*) realloc(parent->childs, (childCount) * sizeof(Entity));
    if (!parent->childs) {
        printf("Erreur de réallocation memoire pour enfants entité");
        exit(1);
    }

    parent->childs[childCount - 1] = *child;
    parent->childCount = childCount;

    if (childCount == 1) {
        parent->transform->scale = child->transform->scale;
    } else {
        SDL_FRect parentBoundingBox;
        GetRectFromVector2(&parentBoundingBox, &parent->transform->position, &parent->transform->scale);

        SDL_FRect childBoundingBox;
        GetRectFromVector2(&childBoundingBox, &child->transform->position, &child->transform->scale);

        SDL_UnionFRect(&parentBoundingBox, &childBoundingBox, &parentBoundingBox);
    }
}

void RunScript(Entity* entity) {
    if (!entity) return;
    if (entity->scripts && entity->scripts->update) {
        entity->scripts->update(entity);
    }
    for (unsigned i = 0; i < entity->childCount; ++i) {
        RunScript(entity->childs + i);
    }
}