#include "physics.h"
#include <stdbool.h>
#define X_AXIS 1
#define Y_AXIS 2
#define NEXT_POSITION 1
#define PAST_POSITION 2

/*
void CalculateNextPositon(WindowElement* object) {
    object->nextPosition->x = object->position->x + object->vX;
    object->nextPosition->y = object->position->y + object->vY;
}
*/
void CalculateNextPosition(Entity* entity) {
    if (!entity) return;
    for (unsigned i = 0; i < entity->childCount; ++i) {
        CalculateNextPosition(entity->childs + i);
    }
    if (!entity->physics) return;
    entity->physics->nextPosition = entity->transform->position;
    addVector2(&entity->physics->nextPosition, &entity->physics->velocity);

}

void addRect(SDL_FRect* dest, SDL_FRect* src) {
    if (!dest || !src) return;
    dest->x += src->x;
    dest->y += src->y;
    dest->w += src->w;
    dest->h += src->h;
}

float getEntityVelocity(Entity* entity, char axis) {
    switch (axis) {
        case X_AXIS:
            return (entity->physics) ? entity->physics->velocity.x : entity->transform->position.x;
            break;
        case Y_AXIS:
            return (entity->physics) ? entity->physics->velocity.y : entity->transform->position.y;
            break;
        default:
            return 0.0f;
            break;
    }
}

float getEntityNextPosition(Entity* entity, char axis) {
    switch (axis) {
        case X_AXIS:
            return (entity->physics) ? entity->physics->nextPosition.x : entity->transform->position.x;
            break;
        case Y_AXIS:
            return (entity->physics) ? entity->physics->nextPosition.y : entity->transform->position.y;
            break;
        default:
            return 0.0f;
            break;
    }
}

Vector2 resolveEntityPosition(Entity* entity, char positionMode) {
    return (entity->physics && positionMode == NEXT_POSITION) ? entity->physics->nextPosition : entity->transform->position;
}

void ManageCollision(Entity* impactor, Entity* target) {
    if (!impactor || !target || impactor == target ) return;
    if (impactor->isIntangible || target->isIntangible) return;
    // Ce que fait cette fonction, est ajuster les valeurs NextPos des objets afin qu'elles ne soient pas en collision, ainsi que de gérer les evenement provoqué par une collision



    if (!impactor->collider || !target->collider || !(impactor->physics || target->physics)) {
        for (unsigned i = 0; i < target->childCount; ++i) {
            ManageCollision(impactor, target->childs + i);
        }
        for (unsigned i = 0; i < impactor->childCount; ++i) {
            ManageCollision(impactor->childs + i, target);
        }
        return;
    }

    if (!impactor->physics) {
        // Nous swappons les variables afins que "impactor" soit la variable contenant l'objet physique
        Entity* temp;

        temp = impactor;
        impactor = target;
        target = temp;
    }

    Vector2 impactorParentNextPosition = {0, 0};
    Vector2 impactorParentPastPosition = {0, 0};
    Vector2 targetParentNextPosition = {0, 0};
    Vector2 targetParentPastPosition = {0, 0};
    if (impactor->father) impactorParentNextPosition = resolveEntityPosition(impactor->father, NEXT_POSITION);
    if (impactor->father) impactorParentPastPosition = resolveEntityPosition(impactor->father, PAST_POSITION);
    if (target->father) targetParentNextPosition = resolveEntityPosition(target->father, NEXT_POSITION);
    if (target->father) targetParentPastPosition = resolveEntityPosition(target->father, PAST_POSITION);

    Vector2 impactorNextPos = {0, 0};
    Vector2 impactorPastPos = {0, 0};
    Vector2 targetNextPos = {0, 0};
    Vector2 targetPastPos = {0, 0};

    impactorNextPos = resolveEntityPosition(impactor, NEXT_POSITION);
    impactorPastPos = resolveEntityPosition(impactor, PAST_POSITION);
    targetNextPos = resolveEntityPosition(target, NEXT_POSITION);
    targetPastPos = resolveEntityPosition(target, PAST_POSITION);

    addVector2(&impactorNextPos, &impactorParentNextPosition);
    addVector2(&impactorPastPos, &impactorParentPastPosition);
    addVector2(&targetNextPos, &targetParentNextPosition);
    addVector2(&targetPastPos, &targetParentPastPosition);

    SDL_FRect impactorNextRect;
    GetRectFromVector2(&impactorNextRect, &impactorNextPos, &impactor->transform->scale);
    addRect(&impactorNextRect, &impactor->collider->rect);

    SDL_FRect impactorPastRect;
    GetRectFromVector2(&impactorPastRect, &impactorPastPos, &impactor->transform->scale);
    addRect(&impactorPastRect, &impactor->collider->rect);

    SDL_FRect targetNextRect;
    GetRectFromVector2(&targetNextRect, &targetNextPos, &target->transform->scale);
    addRect(&targetNextRect, &target->collider->rect);

    SDL_FRect targetPastRect;
    GetRectFromVector2(&targetPastRect, &targetPastPos, &target->transform->scale);
    addRect(&targetPastRect, &target->collider->rect);

    SDL_bool hasCollided = SDL_HasIntersectionF(&impactorNextRect, &targetNextRect);

    if (hasCollided == SDL_TRUE) {
        /*
        Problème de stop aléatoire du personnage
        Du au changement de sol, passant du 2eme au premier
        Comme les collisions pour le premier sont vérifié en premier, l'anticipation de position n'a pas été replacé au niveau du sol, et est donc légèrement en dessous au moment de la vérification avec le premier
        Cela cause donc une collision en X alors qu'elle ne devrais pas

        Pour résoudre cela : 
            - Soit ne pas appliquer la gravité si le joueur est sur le sol
            - Soit anticiper toutes les prochaines positions possible et choisir la bonne (celle la plus proche de la direction de la velocité)
            - Soit résoudre toutes les collisions en Y avant de faire X
            - Garder l'historique des collisions et recalculer en premier la collision la plus récente
            - Comparer surface d'intersection entre les deux objets collisionnée
            - Calculer en premier la collision avec l'objet le plus proche (option : pour contrer le fait que les objets n'auront peu être pas la même taille, utiliser vecteur velocité pour calculer qui devrait être en premier quand meme)
            - EUREKA (A Verifier) COMPARER LONGUEURS DES PROJETE ORTHOGONAUX DE LA POSITION DES JOUEURS SUR LES DEUX OBJETS
        */

        //ResolveCollision(impactor, target);
        float bounciness = (target->physics) ? target->physics->bounciness : 0;

        if ((impactorPastRect.y + impactorPastRect.h <= targetPastRect.y) || (impactorPastRect.y >= targetPastRect.y + targetPastRect.h))
        {
            // Direction : -1 pour haut, 1 pour bas
            int direction = (impactorPastRect.y + impactorPastRect.h <= targetPastRect.y) ? -1 : 1;

            // Calcul de la nouvelle vitesse
            impactor->physics->velocity.y = -bounciness * (impactor->physics->velocity.y - getEntityVelocity(target, Y_AXIS));


            // Calcul de la nouvelle position
            impactor->physics->nextPosition.y = (direction == -1) 
                ? targetNextRect.y - (impactorNextRect.h + impactor->collider->rect.y)
                : targetNextRect.y + targetNextRect.h;
        }
        if (impactorPastRect.x + impactorPastRect.w <= targetPastRect.x || impactorPastRect.x >= targetPastRect.x + targetPastRect.w)
        {
            // Direction : -1 pour gauche, 1 pour droite
            int direction = (impactorPastRect.x + impactorPastRect.w <= targetPastRect.x) ? -1 : 1;

            // Calcul de la nouvelle vitesse
            impactor->physics->velocity.x = -bounciness * (impactor->physics->velocity.x - getEntityVelocity(target, X_AXIS));

            // Calcul de la nouvelle position
            impactor->physics->nextPosition.x = (direction == -1) 
                ? targetNextRect.x - (impactorNextRect.w + impactor->collider->rect.x)
                : targetNextRect.x + targetNextRect.w;
        }
    }
    for (unsigned i = 0; i < target->childCount; ++i) {
        ManageCollision(impactor, target->childs + i);
    }
    for (unsigned i = 0; i < impactor->childCount; ++i) {
        ManageCollision(impactor->childs + i, target);
    }
}

void ResolveCollision(Entity* impactor, Entity* target) {


}