#pragma once

#include "sprite.h"

typedef enum {
    TILE_WALL_1,
    TILE_WALL_2,
    TILE_WALL_3,
    TILE_FLOOR_1,
    TILE_FLOOR_2,
    TILE_FLOOR_3,
    TILE_HOLE,
    TILE_GOAL,
    TILE_NULL
}TileID;

typedef enum {
    TILE_TYPE_WALL,
    TILE_TYPE_FLOOR,
    TILE_TYPE_HOLE,
    TILE_TYPE_GOAL,
    TILE_TYPE_NULL
}TileType;

typedef struct
{
    float muStatic;
    float muRolling;
    float viscousDamping;
    float wallHardness;  // mnoznik obrazen kulki przy uderzeniu w sciane z tego materialu

}tilePhysics_t;

typedef struct {
    TileType type;
    tilePhysics_t physics;
    
    SpriteID spriteId;
}tile_t;

extern tile_t tiles[10];