#pragma once

#include "fonts.h"
#include "map.h"
#include "assets.h"
#include <stdint.h>


typedef struct 
{
    const sprite_t *sprites;
    uint16_t spritesCount;

    const font_t *fonts;
    uint16_t fontCount;

    MapID currentMap;
    map_t *maps;
    uint8_t mapCount;

    tile_t *tiles;
    uint16_t tileCount;

    AssetsID currentAssetsPack;
    const assetsPack_t *assetsPacks;
    uint16_t assetsPacksCount;

}assetManager_t;

void assetManager_init(assetManager_t *am);
const sprite_t *assetManager_getSprite(assetManager_t *am, SpriteID id);
const tile_t *assetManager_getTile(assetManager_t *am, TileID id);
const font_t *assetManager_getFont(assetManager_t *am, FontID id);
void assetManager_setMap(assetManager_t *am, MapID id);
map_t *assetManager_getCurrentMap(assetManager_t *am);
void assetManager_setAssetsPack(assetManager_t *am, AssetsID id);
const assetsPack_t *assetManager_getAssetsPack(assetManager_t *am);
AssetsID assetManager_getCurrentAssetsID(assetManager_t *am);