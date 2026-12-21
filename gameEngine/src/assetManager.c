#include "assetManager.h"
#include "map.h"
#include "stddef.h"
#include "tile.h"
#include "utils.h"

static void assetsPack_changeTiles(assetManager_t *am, const assetsPack_t *assets)
{
    const assetsPack_t *currentAssets = &am->assetsPacks[am->currentAssetsPack];
    am->tiles[TILE_WALL_1].spriteId  = currentAssets->wallID_1;
    am->tiles[TILE_WALL_2].spriteId  = currentAssets->wallID_2;
    am->tiles[TILE_WALL_3].spriteId  = currentAssets->wallID_3;
    am->tiles[TILE_FLOOR_1].spriteId = currentAssets->floorID_1;
    am->tiles[TILE_FLOOR_2].spriteId = currentAssets->floorID_2;
    am->tiles[TILE_FLOOR_3].spriteId = currentAssets->floorID_3;
    am->tiles[TILE_HOLE].spriteId    = currentAssets->holeID;
    am->tiles[TILE_GOAL].spriteId    = currentAssets->goalID;
}


void assetManager_init(assetManager_t *am)
{
    am->sprites         = sprites;
    am->spritesCount    = ARRAY_SIZE(sprites);

    am->tiles           = tiles;
    am->tileCount       = ARRAY_SIZE(tiles);

    am->fonts           = fonts;
    am->fontCount       = ARRAY_SIZE(fonts);


    am->maps            = maps;
    am->mapCount        = ARRAY_SIZE(maps);
    am->currentMap      = MAP_FANTASY_2;

    am->assetsPacks       = assetsPacks;
    am->assetsPacksCount  = ARRAY_SIZE(assetsPacks);
    am->currentAssetsPack = ASSETS_WOOD; 
    assetsPack_changeTiles(am, am->assetsPacks);
}

const sprite_t *assetManager_getSprite(assetManager_t *am, SpriteID id){
    if(id >= am->spritesCount){
        return NULL;
    }
    return &am->sprites[id];
}

const tile_t *assetManager_getTile(assetManager_t *am, TileID id){
    if(id >= am->tileCount){
        return NULL;
    }
    return &am->tiles[id];
}

const font_t *assetManager_getFont(assetManager_t *am, FontID id){
    if(id >= am->fontCount){
        return NULL;
    }
    return &am->fonts[id];
}

map_t *assetManager_getCurrentMap(assetManager_t *am){
    return &am->maps[am->currentMap];
}

void assetManager_setMap(assetManager_t *am, MapID id){
    if(id >= am->mapCount){
        return;
    }
    am->currentMap = id;
}

void assetManager_setAssetsPack(assetManager_t *am, AssetsID id){
    if(id >= am->assetsPacksCount)
    {
        return;
    }
    am->currentAssetsPack = id;
    assetsPack_changeTiles(am, am->assetsPacks);
}

const assetsPack_t *assetManager_getAssetsPack(assetManager_t *am){
    return &am->assetsPacks[am->currentAssetsPack];
}

AssetsID assetManager_getCurrentAssetsID(assetManager_t *am){
    return am->currentAssetsPack;
}