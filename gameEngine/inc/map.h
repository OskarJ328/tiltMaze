#pragma once

#include "basicTypes.h"
#include "tile.h"

typedef enum {
    MAP_LEVEL_1,
    MAP_LEVEL_2,
    MAP_LEVEL_3,
    MAP_LEVEL_4,
    MAP_LEVEL_5,
    MAPS_COUNT
}MapID;

typedef struct {
    Size size_tiles;
    Size tileSize_pixels;
    const TileID *tileIds;
    vector2_t offset;
    vector2_t startingTile;
    MapID id;
}map_t;

void map_CountOffset(map_t *map, uint16_t screenWidth, uint16_t screenHeight);

extern map_t maps[MAPS_COUNT]; 