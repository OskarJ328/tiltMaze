#pragma once




#include "input.h"
#include "gameplayRenderer.h"
#include "ball.h"
#include "background.h"
#include "assetManager.h"
#include "physicsManager.h"

typedef enum{
    GAMEPLAY_ACTION_NONE,
    GAMEPLAY_ACTION_PAUSE,
    GAMEPLAY_ACTION_LEVEL_COMPLETED,
    GAMEPLAY_ACTION_GAME_OVER
}gameplayAction_t;

typedef struct{
    map_t *map;
    ball_t ball;

    // tlo losowane raz na rozgrywke, aby po pauzie wygladalo tak samo
    background_t background;
    bool background_wasGenerated;

    float effectiveMuStatic;
    float effectiveMuRolling;
    float effectiveDamping;

    input_t *input;
    assetManager_t *am;
    physicsManager_t *pm;

    int16_t renderedDurabilityFill_px;

    // czas trwania rozgrywki - naliczany tylko w gameplay_update, wiec nie obejmuje pauzy
    uint32_t playTime_ms;
    vector2_t playTime_pos;
    uint32_t renderedPlayTime_s;

    bool wasLaunched_update;
    bool wasLaunched_render;
}gameplay_t;




void gameplay_init(gameplay_t *gameplay, input_t *input, assetManager_t *am, physicsManager_t *pm);
void gameplay_start(gameplay_t *gameplay);
gameplayAction_t gameplay_update(gameplay_t *gameplay, uint32_t deltaTime_ms);
void gameplay_render(gameplay_t *gameplay, renderer_t *renderer);
uint32_t gameplay_getPlayTime_ms(gameplay_t *gameplay);

// obsluga pauzy i menu konca gry
void gameplay_requestRedraw(gameplay_t *gameplay);
void gameplay_reloadSettings(gameplay_t *gameplay);
void gameplay_restart(gameplay_t *gameplay);
void gameplay_exit(gameplay_t *gameplay);
void gameplay_renderFrozen(gameplay_t *gameplay, renderer_t *renderer);