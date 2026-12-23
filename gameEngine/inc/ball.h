#pragma once

#include "basicTypes.h"

typedef struct
{
    float ambient;
    float specularStrength;
    uint8_t shininessLevel;
    
} ballLightStyle_t;

typedef struct
{
    float restitution;
    float inertiaFactor;
    float frictionFactor;
    float dampingFactor;
    float durability;  // maksymalna wytrzymalosc kulki (punkty) dla danego materialu

}ballPhysics_t;

typedef struct 
{
    vector2_t position;

    floatVector2_t floatPosition;
    floatVector2_t velocity;
    floatVector2_t acceleration;

    float radius;
    float durability;  // aktualna wytrzymalosc, od physics.durability do 0

    ballPhysics_t physics;
    ballLightStyle_t lightStyle;

    rectangle_t movementBounds;

    SpriteID id;
    
}ball_t;