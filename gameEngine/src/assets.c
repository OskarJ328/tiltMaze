#include "assets.h"
#include "fonts.h"
#include "ili9341.h"
#include "sprite.h"

#define CREATE_ASSETS_PACK(f1, f2, f3, w1, w2, w3, hole, goal, ball, tf, font, col1, col2) \
    {                                                                                   \
        .floorID_1 = (f1),                                                              \
        .floorID_2 = (f2),                                                              \
        .floorID_3 = (f3),                                                              \
        .wallID_1 = (w1),                                                               \
        .wallID_2 = (w2),                                                               \
        .wallID_3 = (w3),                                                               \
        .holeID = (hole),                                                               \
        .goalID = (goal),                                                               \
        .ballID = (ball),                                                               \
        .textFrameID = (tf),                                                            \
        .fontID      = (font),                                                          \
        .fontColor_1 = (col1),                                                          \
        .fontColor_2 = (col2)                                                           \
    }
assetsPack_t assetsPacks[5] = 
{
    [ASSETS_ICE] = CREATE_ASSETS_PACK(SPRITE_ICE_FLOOR_1, SPRITE_ICE_FLOOR_2, SPRITE_ICE_FLOOR_3, SPRITE_ICE_WALL_1, SPRITE_ICE_WALL_2, SPRITE_ICE_WALL_3, SPRITE_ICE_HOLE, SPRITE_ICE_GOAL, SPRITE_ICE_BALL, SPRITE_ICE_TEXTFRAME, FONT_PIXEL, ILI9341_WHITE, ILI9341_RED),
    [ASSETS_WOOD] = CREATE_ASSETS_PACK(SPRITE_WOOD_FLOOR_1, SPRITE_WOOD_FLOOR_2, SPRITE_WOOD_FLOOR_3, SPRITE_WOOD_WALL_1, SPRITE_WOOD_WALL_2, SPRITE_WOOD_WALL_3, SPRITE_WOOD_HOLE, SPRITE_WOOD_GOAL, SPRITE_WOOD_BALL, SPRITE_WOOD_TEXTFRAME, FONT_PIXEL, ILI9341_WHITE, ILI9341_RED),
    [ASSETS_STONE] = CREATE_ASSETS_PACK(SPRITE_STONE_FLOOR_1, SPRITE_STONE_FLOOR_2, SPRITE_STONE_FLOOR_3, SPRITE_STONE_WALL_1, SPRITE_STONE_WALL_2, SPRITE_STONE_WALL_3, SPRITE_STONE_HOLE, SPRITE_STONE_GOAL, SPRITE_STONE_BALL, SPRITE_STONE_TEXTFRAME, FONT_PIXEL, ILI9341_WHITE, ILI9341_RED),
    [ASSETS_STEEL] = CREATE_ASSETS_PACK(SPRITE_STEEL_FLOOR_1, SPRITE_STEEL_FLOOR_2, SPRITE_STEEL_FLOOR_3, SPRITE_STEEL_WALL_1, SPRITE_STEEL_WALL_2, SPRITE_STEEL_WALL_3, SPRITE_STEEL_HOLE, SPRITE_STEEL_GOAL, SPRITE_STEEL_BALL, SPRITE_STEEL_TEXTFRAME, FONT_PIXEL, ILI9341_WHITE, ILI9341_RED),
    [ASSETS_RUBBER] = CREATE_ASSETS_PACK(SPRITE_RUBBER_FLOOR_1, SPRITE_RUBBER_FLOOR_2, SPRITE_RUBBER_FLOOR_3, SPRITE_RUBBER_WALL_1, SPRITE_RUBBER_WALL_2, SPRITE_RUBBER_WALL_3, SPRITE_RUBBER_HOLE, SPRITE_RUBBER_GOAL, SPRITE_RUBBER_BALL, SPRITE_RUBBER_TEXTFRAME, FONT_PIXEL, ILI9341_WHITE, ILI9341_RED)
};