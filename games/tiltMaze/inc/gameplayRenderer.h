#pragma once

#include "background.h"
#include "renderer.h"   
#include "ball.h"
#include <stdint.h>

void gameplayRenderer_drawBall(renderer_t *renderer, SpriteID ballSpriteID, const ballLightStyle_t *ballLight, floatVector2_t floatPosition, float roll_rad, float pitch_rad);

// pionowy pasek wytrzymalosci na lewo od mapy; fraction = pozostala czesc wytrzymalosci (0..1)
int16_t gameplayRenderer_getDurabilityBarFill_px(const map_t *map, float fraction);
void gameplayRenderer_drawDurabilityBar(renderer_t *renderer, const map_t *map, float fraction, bool drawBorder);

void gameplayRenderer_drawPlayTime(renderer_t *renderer, background_t *background, vector2_t position, uint32_t playTime_ms);