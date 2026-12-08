/*
!!! PRZYJMUJE KONWENCJE ZE PRZY PARZYSTEJ SZEROKOSCI/WYSOKOSCI OBJECTU SRODEK ZNAJDUJE SIE W PIXELU BARDZIEJ NA PRAWO/NIZEJ CZYLI O WYZSZYM INDEKSIE !!!
!!! PRZYKLADOWO: WIDTH = 8, INDEKSY = {0,1,2...7} -> SRODEK = 4, HEIGHT = 10, INDEKSY = {0,1,2...9} -> SRODEK = 5 !!!


*/

#include "basicTypes.h"
#define MAX_VELOCITY 20.0f

#define GRAVITATIONAL_ACCELERATION 9.81f

#include "gameplay.h"
#include "ui.h"
#include "utils.h"

#include "math.h"


static TileID gameplay_getTileAtPixel(map_t *map, vector2_t pixel){

    if(pixel.x < 0 || pixel.y < 0){
        return TILE_NULL;
    }

    vector2_t TilePosition;
    TilePosition.x = pixel.x / map->tileSize_pixels.width;
    TilePosition.y = pixel.y / map->tileSize_pixels.height;

    if(TilePosition.x >= map->size_tiles.width || TilePosition.y >= map->size_tiles.height){
        return TILE_NULL;
    } 

    uint16_t TileIdx = TilePosition.y * map->size_tiles.width + TilePosition.x;
    return map->tileIds[TileIdx];
}

/*
@param tilePosition tile idx in map 
*/
static vector2_t gameplay_getTileCenterPixel(vector2_t tilePosition, Size size){
    vector2_t tileCenterPixel;
    tileCenterPixel.x = tilePosition.x * size.width + size.width / 2;
    tileCenterPixel.y = tilePosition.y * size.height + size.height / 2;
    return tileCenterPixel;
}   
/*
@param tilePosition tile idx in map 
*/
static vector2_t gameplay_getTileLeftTopPixel(vector2_t tilePosition, Size size){
    vector2_t tileLeftTopPixel;
    tileLeftTopPixel.x = tilePosition.x * size.width;
    tileLeftTopPixel.y = tilePosition.y * size.height;
    return tileLeftTopPixel;
}
/*
@param tilePosition tile idx in map 
*/
static vector2_t gameplay_getTileRightBottomPixel(vector2_t tilePosition, Size size){
    vector2_t tileRightBottomPixel;
    tileRightBottomPixel.x = tilePosition.x * size.width + size.width - 1;
    tileRightBottomPixel.y = tilePosition.y * size.height + size.height - 1;
    return tileRightBottomPixel;
}
/*
@param objectPosition center pixel of Sprite 
*/
static vector2_t gameplay_getObjectLeftTopPixel(vector2_t objectPosition, Size size){
    vector2_t objectLeftTopPixel;
    objectLeftTopPixel.x = objectPosition.x - size.width / 2;
    objectLeftTopPixel.y = objectPosition.y - size.height / 2;
    return objectLeftTopPixel;
}
/*
@param objectPosition center pixel of Sprite 
*/
static vector2_t gameplay_getObjectRightBottomPixel(vector2_t objectPosition, Size size){
    vector2_t objectRightBottomPixel;
    objectRightBottomPixel.x = objectPosition.x + (size.width - 1) / 2;
    objectRightBottomPixel.y = objectPosition.y + (size.height - 1) / 2;
    return objectRightBottomPixel;
}

/*
@param objectPosition center pixel of Sprite 
*/
static vector2_t gameplay_getObjectLeftBottomPixel(vector2_t objectPosition, Size size){
    vector2_t objectLeftBottomPixel;
    objectLeftBottomPixel.x = objectPosition.x - size.width / 2;
    objectLeftBottomPixel.y = objectPosition.y + (size.height - 1) / 2;
    return objectLeftBottomPixel;
}
/*
@param objectPosition center pixel of Sprite 
*/
static vector2_t gameplay_getObjectRightTopPixel(vector2_t objectPosition, Size size){
    vector2_t objectRightTopPixel;
    objectRightTopPixel.x = objectPosition.x + (size.width - 1) / 2;
    objectRightTopPixel.y = objectPosition.y - size.height / 2;
    return objectRightTopPixel;
}

static rectangle_t gameplay_getTileRect(vector2_t tilePosition, Size tileSize){
    rectangle_t rect;

    rect.position.x = tilePosition.x * tileSize.width;
    rect.position.y = tilePosition.y * tileSize.height;

    rect.size = tileSize;

    return rect;
}

static bool gameplay_isBallColidingWithRect(vector2_t ballCenter, uint8_t radius, rectangle_t rect){
    vector2_t closestPoint;

    closestPoint.x = clampf(ballCenter.x, rect.position.x, rect.position.x + rect.size.width - 1);
    closestPoint.y = clampf(ballCenter.y, rect.position.y, rect.position.y + rect.size.height - 1);

    int32_t dx = ballCenter.x - closestPoint.x;
    int32_t dy = ballCenter.y - closestPoint.y;
    
    int32_t distanceSquared = dx * dx + dy * dy;
    int32_t radiusSquared = radius * radius;

    return distanceSquared <= radiusSquared;
}

static void gameplay_setBallVelocity(ball_t *ball, floatVector2_t velocity){
    ball->velocity.x = clampf(velocity.x, -MAX_VELOCITY, MAX_VELOCITY);
    ball->velocity.y = clampf(velocity.y, -MAX_VELOCITY, MAX_VELOCITY);
}

static void gameplay_setBallPosition(ball_t *ball, floatVector2_t position){
    ball->floatPosition.x = clampf(position.x, (float)ball->movementBounds.position.x, (float)ball->movementBounds.size.width);
    ball->floatPosition.y = clampf(position.y, (float)ball->movementBounds.position.y, (float)ball->movementBounds.size.height);
    ball->position.x = floatToInt(ball->floatPosition.x);
    ball->position.y = floatToInt(ball->floatPosition.y); 
}


static void gameplay_resolveBallCollision(gameplay_t *gameplay){
    uint8_t radius = gameplay->ball.radius;

    int32_t left    = gameplay->ball.position.x - radius;
    int32_t right   = gameplay->ball.position.x + (radius * 2 - 1) / 2;
    int32_t top     = gameplay->ball.position.y - radius;
    int32_t bottom  = gameplay->ball.position.y + (radius * 2 - 1) / 2;
    
    Size tileSize = gameplay->map->tileSize_pixels;

    vector2_t firstTile;
    firstTile.x = left / tileSize.width;
    firstTile.y = top /  tileSize.height;

    vector2_t lastTile;
    lastTile.x = right / tileSize.width;
    lastTile.y = bottom / tileSize.height;

    for(int16_t y = firstTile.y; y <= lastTile.y; y++){
        for(int16_t x = firstTile.x; x <= lastTile.x; x++){
            if(x < 0 || x >= gameplay->map->size_tiles.width){
                continue;
            }
            if(y < 0 || y >= gameplay->map->size_tiles.height){
                continue;
            }
            uint16_t tileIdx = y * gameplay->map->size_tiles.width + x;
            TileType tileID = gameplay->map->tileIds[tileIdx];
            const tile_t *tile = assetManager_getTile(gameplay->assets, tileID);
            
            if(tile->type != TILE_TYPE_WALL){
                continue;
            }
            vector2_t tilePosition = {x, y};
            rectangle_t wallRect = gameplay_getTileRect(tilePosition, tileSize);

            vector2_t closestPoint;

            closestPoint.x = clamp(gameplay->ball.position.x, wallRect.position.x, wallRect.position.x + wallRect.size.width - 1);
            closestPoint.y = clamp(gameplay->ball.position.y, wallRect.position.y, wallRect.position.y + wallRect.size.height - 1);

            vector2_t distanceVec;
            distanceVec.x = gameplay->ball.position.x - closestPoint.x;
            distanceVec.y = gameplay->ball.position.y - closestPoint.y;
            
            uint32_t distanceSquared = distanceVec.x * distanceVec.x + distanceVec.y * distanceVec.y;
            uint32_t radiusSquared = radius * radius;

            if(distanceSquared < radiusSquared){
                float distance = sqrtf((float)distanceSquared);
                floatVector2_t normalVec;
                float penetration;
                
                if(distance > 0.001f){
                    normalVec.x = distanceVec.x / distance;
                    normalVec.y = distanceVec.y / distance;
                    penetration = radius - distance;
                }
                else{
                    normalVec.x = 0;
                    normalVec.y = -1;
                    penetration = radius;
                }

                floatVector2_t newBallPosition = gameplay->ball.floatPosition;;
                newBallPosition.x += normalVec.x * penetration;
                newBallPosition.y += normalVec.y * penetration;
                gameplay_setBallPosition(&gameplay->ball, newBallPosition);

                float normalVelocity = gameplay->ball.velocity.x * normalVec.x + gameplay->ball.velocity.y * normalVec.y;
                if(normalVelocity < 0.0f){
                    floatVector2_t newBallVelocity = gameplay->ball.velocity;
                    newBallVelocity.x -= (1.0f + gameplay->ball.restitution) * normalVelocity * normalVec.x;
                    newBallVelocity.y -= (1.0f + gameplay->ball.restitution) * normalVelocity * normalVec.y;
                    gameplay_setBallVelocity(&gameplay->ball, newBallVelocity);
                }
            }
        }
    }
}

static bool gameplay_isBallInHole(gameplay_t *gameplay){
    TileID tileID = gameplay_getTileAtPixel(gameplay->map, gameplay->ball.position);
    const tile_t *tile = assetManager_getTile(gameplay->assets, tileID);
    if(tile->type == TILE_TYPE_HOLE){
        return true;
    }
    return false;
}

static void gameplay_countNewBallPosition(gameplay_t *gameplay, uint32_t deltaTime_ms){
    float dt_s = deltaTime_ms / 1000.0f;
    
    floatVector2_t newBallVelocity = gameplay->ball.velocity;
    newBallVelocity.x += gameplay->ball.acceleration.x * dt_s;
    newBallVelocity.y += gameplay->ball.acceleration.y * dt_s;
    gameplay_setBallVelocity(&gameplay->ball, newBallVelocity);

    floatVector2_t newBallPosition = gameplay->ball.floatPosition;
    newBallPosition.x += gameplay->ball.velocity.x * dt_s;
    newBallPosition.y += gameplay->ball.velocity.y * dt_s;
    gameplay_setBallPosition(&gameplay->ball, newBallPosition);
}

void gameplay_setBallAtStartingPosition(ball_t *ball, map_t *map){
    vector2_t ball_startingPosition = gameplay_getTileCenterPixel(map->startingTile, map->tileSize_pixels);
    ball->position.x = ball_startingPosition.x;
    ball->position.y = ball_startingPosition.y;

    ball->floatPosition.x = ball_startingPosition.x;
    ball->floatPosition.y = ball_startingPosition.y;
    ball->velocity.x = 0.0f;
    ball->velocity.y = 0.0f;
    ball->acceleration.x = 0.0f;
    ball->acceleration.y = 0.0f;
}

static gameplayAction_t gameplay_moveBall(gameplay_t *gameplay, uint32_t deltaTime_ms){
    imu_t *imu = input_getImu(gameplay->input);
    orientation_t orient = imu_getOrientation_rad(imu);

    gameplay->ball.acceleration.x = -GRAVITATIONAL_ACCELERATION * sinf(orient.pitch);
    gameplay->ball.acceleration.y = -GRAVITATIONAL_ACCELERATION * sinf(orient.roll);
    
    gameplay_countNewBallPosition(gameplay, deltaTime_ms);

    gameplay_resolveBallCollision(gameplay);
    
    if(gameplay_isBallInHole(gameplay)){
        return GAMEPLAY_ACTION_GAME_OVER;
    }

    return GAMEPLAY_ACTION_NONE;  
}

void gameplay_init(gameplay_t *gameplay, input_t *input, assetManager_t *assets, MapID mapId, SpriteID spriteId){
    gameplay->assets = assets;
    gameplay->input = input;

    map_t *map = assetManager_getMap(assets, mapId);
    gameplay->map = map;
    
    const sprite_t *sprite = assetManager_getSprite(assets, spriteId);
    gameplay->ball.radius = (uint8_t)(sprite->size.width / 2);
    gameplay->ball.restitution = 0.5f;

    gameplay->ball.movementBounds.position.x = map->tileSize_pixels.width;
    gameplay->ball.movementBounds.position.y = map->tileSize_pixels.height;
    gameplay->ball.movementBounds.size.width = map->size_tiles.width * (map->tileSize_pixels.width - 1);
    gameplay->ball.movementBounds.size.height = map->size_tiles.height * (map->tileSize_pixels.height -1);

    gameplay->ball.id = spriteId;

    gameplay->wasLaunched = false;

    gameplay_setBallAtStartingPosition(&gameplay->ball, gameplay->map);
}

void gameplay_start(gameplay_t *gameplay){
    gameplay_setBallAtStartingPosition(&gameplay->ball, gameplay->map);
}

gameplayAction_t gameplay_update(gameplay_t *gameplay, uint32_t deltaTime_ms){
    if(!gameplay->wasLaunched){
        gameplay_start(gameplay);
        gameplay->wasLaunched = true;
        return GAMEPLAY_ACTION_NONE;
    }
    
    gameplayAction_t action = gameplay_moveBall(gameplay, deltaTime_ms);
    if(action == GAMEPLAY_ACTION_GAME_OVER){
        gameplay->wasLaunched = false;
    }
    return action;
}

void gameplay_render(gameplay_t *gameplay, renderer_t *renderer){
    if(!gameplay->wasLaunched){
        renderer_clear(renderer, ILI9341_WHITE);
        SpriteID sprites[3] = {SPRITE_FLOOR_1,SPRITE_FLOOR_2, SPRITE_FLOOR_3};
        uint8_t thresholds[3] = {33, 66, 100};
        ui_drawScreenBackground(renderer, sprites, ARRAY_SIZE(sprites), thresholds, ARRAY_SIZE(thresholds));
        renderer_drawMap(renderer, gameplay->map->id);
    }
    else{
        renderer_drawMovingObject(renderer, gameplay->ball.id, gameplay->map->id, gameplay->ball.position);
    }
}
