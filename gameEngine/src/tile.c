#include "tile.h"
#include "sprite.h"

tile_t tiles[10] = {
    [TILE_WALL_1]  = {.type = TILE_TYPE_WALL},
    [TILE_WALL_2]  = {.type = TILE_TYPE_WALL},
    [TILE_WALL_3]  = {.type = TILE_TYPE_WALL},
    [TILE_FLOOR_1] = {.type = TILE_TYPE_FLOOR},
    [TILE_FLOOR_2] = {.type = TILE_TYPE_FLOOR},
    [TILE_FLOOR_3] = {.type = TILE_TYPE_FLOOR},
    [TILE_HOLE]    = {.type = TILE_TYPE_HOLE},
    [TILE_GOAL]    = {.type = TILE_TYPE_GOAL}
};