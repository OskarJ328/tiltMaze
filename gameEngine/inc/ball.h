#pragma once

typedef struct
{
    float restitution;
    float inertiaFactor;
    float frictionFactor;
    float dampingFactor;

}ballPhysics_t;

typedef struct 
{
    vector2_t position;

    floatVector2_t floatPosition;
    floatVector2_t velocity;
    floatVector2_t acceleration;

    float radius;

    ballPhysics_t physics;

    rectangle_t movementBounds;

    SpriteID id;
    
}ball_t;