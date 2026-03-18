
#include "render.h"

void Render(WindowManager* WM, WorldObjects* WO) {

    //RENDER SCREEN
    SDL_RenderClear(WM->renderer);

    for (unsigned i = 0; i < WO->World->elementCount; ++i) {
        RenderEntity(WM, WO->World->elements[i]);
    }

    // Affichage du rendu
    SDL_RenderPresent(WM->renderer);
    // Délai pour laisser le temps de voir l'image
    SDL_Delay(1000 / 60);  // ~60 FPS

}

void RenderEntity(WindowManager* WM, Entity* entity) {
    if (!WM || !entity) return;
    if (entity->isIntangible) return;
    
    for (unsigned i = 0; i < entity->childCount; ++i) {
        RenderEntity(WM, entity->childs + i);
    }
    if (!entity->render || entity->isIntangible) return;

    Vector2 parentOffset = {0, 0};
    if (entity->father) {
        parentOffset = entity->father->transform->position;
    }


    SDL_FRect displayPosition;
    GetRectFromVector2(&displayPosition, &entity->transform->position, &entity->transform->scale);

    displayPosition.x -= WM->camera->position.x - parentOffset.x;
    displayPosition.y -= WM->camera->position.y - parentOffset.y;

    SDL_Rect* finalSrcRect = NULL;
    if (entity->render->srcRect) {
        SDL_FRect srcRect = *entity->render->srcRect;
        SDL_Rect intSrcRect = {
            (int)round(srcRect.x),
            (int)round(srcRect.y),
            (int)round(srcRect.w),
            (int)round(srcRect.h),
        };
        finalSrcRect = &intSrcRect;
    }
    SDL_RenderCopyExF(WM->renderer, entity->render->texture, finalSrcRect, &displayPosition, entity->transform->rotation, NULL, entity->render->flip);

}