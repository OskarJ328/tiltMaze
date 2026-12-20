#pragma once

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

}ballPhysics_t;

typedef struct 
{
    vector2_t position;

    floatVector2_t floatPosition;
    floatVector2_t velocity;
    floatVector2_t acceleration;

    float radius;

    ballPhysics_t physics;
    ballLightStyle_t lightStyle;

    rectangle_t movementBounds;

    SpriteID id;
    
}ball_t;