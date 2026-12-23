#include "physicsManager.h"
#include "utils.h"

static const ballPhysics_t ballPhysics[5] = 
{
    [PHYSICS_BALL_ICE] = 
    {
        .dampingFactor  = 0.65f,
        .frictionFactor = 0.30f,
        .inertiaFactor  = 5.0f / 7.0f,
        .restitution    = 0.40f,
        .durability     = 60.0f
    },
    [PHYSICS_BALL_WOOD] = 
    {
        .dampingFactor  = 1.35f,
        .frictionFactor = 1.15f,
        .inertiaFactor  = 5.0f / 7.0f,
        .restitution    = 0.45f,
        .durability     = 100.0f
    },
    [PHYSICS_BALL_STEEL] = 
    {
        .dampingFactor  = 1.00f,
        .frictionFactor = 1.00f,
        .inertiaFactor  = 5.0f / 7.0f,
        .restitution    = 0.55f,
        .durability     = 150.0f
    },
    [PHYSICS_BALL_STONE] = 
    {
        .dampingFactor  = 0.85f,
        .frictionFactor = 1.30f,
        .inertiaFactor  = 5.0f / 7.0f,
        .restitution    = 0.25f,
        .durability     = 80.0f
    },
    [PHYSICS_BALL_RUBBER] = 
    {
        .dampingFactor  = 1.25f,
        .frictionFactor = 1.75f,
        .inertiaFactor  = 5.0f / 7.0f,
        .restitution    = 0.85f,
        .durability     = 150.0f
    }
};

static const tilePhysics_t tilePhysics[5] = 
{
    [PHYSICS_TILE_ICE] = 
    {
        .muRolling      = 0.004f,
        .muStatic       = 0.012f,
        .viscousDamping = 0.15f,
        .wallHardness   = 1.20f
    },
    [PHYSICS_TILE_WOOD] = 
    {
        .muRolling      = 0.025f,
        .muStatic       = 0.060f,
        .viscousDamping = 0.85f,
        .wallHardness   = 1.00f
    },
    [PHYSICS_TILE_STEEL] = 
    {
        .muRolling      = 0.012f,
        .muStatic       = 0.035f,
        .viscousDamping = 0.45f,
        .wallHardness   = 1.25f
    },
    [PHYSICS_TILE_STONE] = 
    {
        .muRolling      = 0.040f,
        .muStatic       = 0.090f,
        .viscousDamping = 1.20f,
        .wallHardness   = 1.10f
    },
    [PHYSICS_TILE_RUBBER] = 
    {
        .muRolling      = 0.085f,
        .muStatic       = 0.150f,
        .viscousDamping = 2.10f,
        .wallHardness   = 0.50f
    }
};

static void physicsManager_changeTilePhysics(tile_t *tiles, tilePhysics_t tilePhysics)
{
    tiles[TILE_FLOOR_1].physics = tilePhysics;
    tiles[TILE_FLOOR_2].physics = tilePhysics;
    tiles[TILE_FLOOR_3].physics = tilePhysics;
    tiles[TILE_WALL_1].physics  = tilePhysics;
    tiles[TILE_WALL_2].physics  = tilePhysics;
    tiles[TILE_WALL_3].physics  = tilePhysics;
}

static const ballLightStyle_t ballLightStyles[5] = 
{
    [PHYSICS_BALL_ICE] = 
    {
        .ambient          = 0.40f,
        .specularStrength = 0.90f,
        .shininessLevel   = 3
    },
    [PHYSICS_BALL_WOOD] = 
    {
        .ambient          = 0.30f,
        .specularStrength = 0.25f,
        .shininessLevel   = 2
    },
    [PHYSICS_BALL_STEEL] = 
    {
        .ambient          = 0.25f,
        .specularStrength = 0.95f,
        .shininessLevel   = 3
    },
    [PHYSICS_BALL_STONE] = 
    {
        .ambient          = 0.30f,
        .specularStrength = 0.08f,
        .shininessLevel   = 1
    },
    [PHYSICS_BALL_RUBBER] = 
    {
        .ambient          = 0.28f,
        .specularStrength = 0.20f,
        .shininessLevel   = 1
    }
};


void physicsManager_init(physicsManager_t *pm)
{
    pm->ballPhysics = ballPhysics;
    pm->ballPhysicsCount = ARRAY_SIZE(ballPhysics);
    pm->currentBallPhysicsID = PHYSICS_BALL_WOOD;
    
    pm->ballLightStyles = ballLightStyles;

    pm->tilePhysics = tilePhysics;
    pm->tilePhysicsCount = ARRAY_SIZE(tilePhysics);
    pm->currentTilePhysicsID = PHYSICS_TILE_WOOD;

    pm->tiles = tiles;

    physicsManager_changeTilePhysics(pm->tiles, pm->tilePhysics[pm->currentTilePhysicsID]);
}

void physicsManager_setBallPhysics(physicsManager_t *pm, BallPhysicsID id)
{
    if(id >= pm->ballPhysicsCount)
    {
        return;
    }
    pm->currentBallPhysicsID = id; 
}

ballPhysics_t physicsManager_getBallPhysics(physicsManager_t *pm)
{
    return pm->ballPhysics[pm->currentBallPhysicsID];
}

BallPhysicsID physicsManager_getCurrentBallPhysicsID(physicsManager_t *pm)
{
    return pm->currentBallPhysicsID;
}

ballLightStyle_t physicsManager_getBallLightStyle(physicsManager_t *pm)
{
    return pm->ballLightStyles[pm->currentBallPhysicsID];
}

void physicsManager_setTilePhysics(physicsManager_t *pm, TilePhysicsID id)
{
    if(id >= pm->tilePhysicsCount)
    {
        return;
    }
    pm->currentTilePhysicsID = id;
    physicsManager_changeTilePhysics(pm->tiles, pm->tilePhysics[pm->currentTilePhysicsID]);
}

tilePhysics_t physicsManager_getTilePhysics(physicsManager_t *pm)
{
    return pm->tilePhysics[pm->currentTilePhysicsID];
}

TilePhysicsID physicsManager_getCurrentTilePhysicsID(physicsManager_t *pm)
{
    return pm->currentTilePhysicsID;
}