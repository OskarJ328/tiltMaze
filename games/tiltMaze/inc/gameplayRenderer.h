#pragma once

#include "renderer.h"   
#include "ball.h"

void gameplayRenderer_drawBall(renderer_t *renderer, SpriteID ballSpriteID, const ballLightStyle_t *ballLight, floatVector2_t floatPosition, float roll_rad, float pitch_rad);