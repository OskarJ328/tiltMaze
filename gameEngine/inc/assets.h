#pragma once

#include "basicTypes.h"
#include "fonts.h"
#include "sprite.h"

typedef struct
{
    SpriteID floorID_1;
    SpriteID floorID_2;
    SpriteID floorID_3;

    SpriteID wallID_1;
    SpriteID wallID_2;
    SpriteID wallID_3;

    SpriteID holeID;
    SpriteID goalID;
    
    SpriteID ballID;

    SpriteID textFrameID;

    FontID fontID;
    color_t fontColor_1;
    color_t fontColor_2;

}assetsPack_t;

typedef enum
{
    ASSETS_ICE,
    ASSETS_STEEL,
    ASSETS_WOOD,
    ASSETS_STONE,
    ASSETS_RUBBER

}AssetsID;

extern assetsPack_t assetsPacks[5];