#pragma once

#include "tile.h"
#include "ball.h"

typedef enum
{
    PHYSICS_BALL_ICE,
    PHYSICS_BALL_WOOD,
    PHYSICS_BALL_STEEL,
    PHYSICS_BALL_STONE,
    PHYSICS_BALL_RUBBER

}BallPhysicsID;

typedef enum
{
    PHYSICS_TILE_ICE,
    PHYSICS_TILE_WOOD,
    PHYSICS_TILE_STEEL,
    PHYSICS_TILE_STONE,
    PHYSICS_TILE_RUBBER

}TilePhysicsID;

typedef struct
{
    const ballPhysics_t *ballPhysics;
    uint8_t ballPhysicsCount;
    BallPhysicsID currentBallPhysicsID;

    const ballLightStyle_t *ballLightStyles;

    const tilePhysics_t *tilePhysics;
    uint8_t tilePhysicsCount;
    TilePhysicsID currentTilePhysicsID;

    tile_t *tiles;


}physicsManager_t;

void physicsManager_init(physicsManager_t *pm);

void physicsManager_setBallPhysics(physicsManager_t *pm, BallPhysicsID id);
ballPhysics_t physicsManager_getBallPhysics(physicsManager_t *pm);
BallPhysicsID physicsManager_getCurrentBallPhysicsID(physicsManager_t *pm);

ballLightStyle_t physicsManager_getBallLightStyle(physicsManager_t *pm);

void physicsManager_setTilePhysics(physicsManager_t *pm, TilePhysicsID id);
tilePhysics_t physicsManager_getTilePhysics(physicsManager_t *pm);
TilePhysicsID physicsManager_getCurrentTilePhysicsID(physicsManager_t *pm);
