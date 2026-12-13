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

    SPRITE_TEXT_FRAME
    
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

extern sprite_t sprites[20];