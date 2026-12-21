#pragma once

#include "basicTypes.h"
#include "ili9341.h"
#include "assetManager.h"
#include "background.h"
#include "sprite.h"



typedef struct {
    ili9341_t       ili9341;
    assetManager_t  *am;
    color_t         backgroundColor;
}renderer_t;


void renderer_init(renderer_t *renderer, assetManager_t *am, color_t backgroundColor);
void renderer_setBackgroundColor(renderer_t *renderer, color_t color);

void renderer_clear(renderer_t *renderer, color_t color);
void renderer_drawPixel(renderer_t *renderer, vector2_t position, color_t color);
void renderer_drawRectangle(renderer_t *renderer, rectangle_t rectangle, color_t color);
void renderer_drawSprite(renderer_t *renderer, SpriteID id, vector2_t position);
void renderer_drawTile(renderer_t *renderer, TileID id, vector2_t position);
void renderer_drawMap(renderer_t *renderer, map_t *map);
void renderer_drawBackground(renderer_t *renderer, const background_t *background);
void renderer_drawMovingObject(renderer_t *renderer, SpriteID spriteId, MapID mapId, vector2_t position);
void renderer_drawSpriteWithAlphaMask(renderer_t *renderer, SpriteID id, vector2_t position);

void renderer_drawText(renderer_t *renderer, FontID id, const char *text, vector2_t position, color_t color);
void renderer_drawText_noBackgroung(renderer_t *renderer, FontID id, const char *text, vector2_t position, color_t color);
void renderer_drawText_spriteBackground(renderer_t *renderer, FontID fontID, const char *text, vector2_t position, color_t color, SpriteID backgroundID);