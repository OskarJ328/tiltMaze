#pragma once
#include "basicTypes.h"


typedef enum
{
    SPRITE_ICE_WALL_1,
    SPRITE_ICE_WALL_2,
    SPRITE_ICE_WALL_3,
    SPRITE_ICE_FLOOR_1,
    SPRITE_ICE_FLOOR_2,
    SPRITE_ICE_FLOOR_3,
    SPRITE_ICE_HOLE,
    SPRITE_ICE_BALL,
    SPRITE_ICE_TEXTFRAME,

    SPRITE_WOOD_WALL_1,
    SPRITE_WOOD_WALL_2,
    SPRITE_WOOD_WALL_3,
    SPRITE_WOOD_FLOOR_1,
    SPRITE_WOOD_FLOOR_2,
    SPRITE_WOOD_FLOOR_3,
    SPRITE_WOOD_HOLE,
    SPRITE_WOOD_BALL,
    SPRITE_WOOD_TEXTFRAME,

    SPRITE_STONE_WALL_1,
    SPRITE_STONE_WALL_2,
    SPRITE_STONE_WALL_3,
    SPRITE_STONE_FLOOR_1,
    SPRITE_STONE_FLOOR_2,
    SPRITE_STONE_FLOOR_3,
    SPRITE_STONE_HOLE,
    SPRITE_STONE_BALL,
    SPRITE_STONE_TEXTFRAME,

    SPRITE_STEEL_WALL_1,
    SPRITE_STEEL_WALL_2,
    SPRITE_STEEL_WALL_3,
    SPRITE_STEEL_FLOOR_1,
    SPRITE_STEEL_FLOOR_2,
    SPRITE_STEEL_FLOOR_3,
    SPRITE_STEEL_HOLE,
    SPRITE_STEEL_BALL,
    SPRITE_STEEL_TEXTFRAME,

    SPRITE_RUBBER_WALL_1,
    SPRITE_RUBBER_WALL_2,
    SPRITE_RUBBER_WALL_3,
    SPRITE_RUBBER_FLOOR_1,
    SPRITE_RUBBER_FLOOR_2,
    SPRITE_RUBBER_FLOOR_3,
    SPRITE_RUBBER_HOLE,
    SPRITE_RUBBER_BALL,
    SPRITE_RUBBER_TEXTFRAME,
    
} SpriteID;

typedef struct {
    const uint16_t *data;
    Size size;
    const uint32_t *mask;
}sprite_t;

/*
-----------MASK-----------

jeden element tablicy odpowiada jednemu wierszowi spritea
jeden bit danego elementu odpowiada jednej kolumnie spritea
0 - pixel nie jest rysowany
1 - pixel jest rysowany
*/

extern sprite_t sprites[45];