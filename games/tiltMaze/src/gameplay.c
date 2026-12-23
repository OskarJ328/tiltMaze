
#define MAX_VELOCITY 220.0f

#define GRAVITATIONAL_ACCELERATION 9.81f
#define PIXELS_PER_METER           45.0f
#define STOP_SPEED_THRESHOLD       0.5f          // Próg prędkości [px/s], poniżej którego kulka staje

#define IMPACT_DAMAGE_THRESHOLD    40.0f  // [px/s] predkosc, ponizej ktorej uderzenie nie szkodzi
#define IMPACT_REFERENCE_SPEED     200.0f  // [px/s] predkosc odniesienia
#define IMPACT_REFERENCE_DAMAGE    20.0f  // obrazenia przy predkosci odniesienia i twardosci 1.0

#include "gameplay.h"
#include "ui.h"
#include "utils.h"
#include "debug.h"

#include "math.h"

static inline float vec2f_length(floatVector2_t v){
    return sqrtf(v.x * v.x + v.y * v.y);
}

static TileID gameplay_getTileAtPixel(map_t *map, floatVector2_t pixel){

    if(pixel.x < 0 || pixel.y < 0){
        return TILE_NULL;
    }

    vector2_t TilePosition;
    TilePosition.x = (int16_t)(pixel.x / (float)map->tileSize_pixels.width);
    TilePosition.y = (int16_t)(pixel.y / (float)map->tileSize_pixels.height);

    if(TilePosition.x >= map->size_tiles.width || TilePosition.y >= map->size_tiles.height){
        return TILE_NULL;
    } 

    uint16_t TileIdx = TilePosition.y * map->size_tiles.width + TilePosition.x;
    return map->tileIds[TileIdx];
}

static vector2_t gameplay_getTileCenterPixel(vector2_t tilePosition, Size size){
    vector2_t tileCenterPixel;
    tileCenterPixel.x = tilePosition.x * size.width + size.width / 2;
    tileCenterPixel.y = tilePosition.y * size.height + size.height / 2;
    return tileCenterPixel;
}   

static rectangle_t gameplay_getTileRect(vector2_t tilePosition, Size tileSize){
    rectangle_t rect;

    rect.position.x = tilePosition.x * tileSize.width;
    rect.position.y = tilePosition.y * tileSize.height;

    rect.size = tileSize;

    return rect;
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

// impactSpeed - predkosc kulki prostopadla do sciany w chwili uderzenia [px/s], zawsze dodatnia
// wallHardness - twardosc sciany, w ktora uderzyla kulka (tile->physics.wallHardness)
static void gameplay_applyImpactDamage(gameplay_t *gameplay, float impactSpeed, float wallHardness){
    if(impactSpeed <= IMPACT_DAMAGE_THRESHOLD){
        return;
    }

    float relativeSpeed = (impactSpeed - IMPACT_DAMAGE_THRESHOLD) / (IMPACT_REFERENCE_SPEED - IMPACT_DAMAGE_THRESHOLD);
    float damage = wallHardness * IMPACT_REFERENCE_DAMAGE * relativeSpeed * relativeSpeed;

    gameplay->ball.durability = fmaxf(0.0f, gameplay->ball.durability - damage);
}

static void gameplay_resetDurability(gameplay_t *gameplay){
    gameplay->renderedDurabilityFill_px = -1;
    gameplay->ball.durability = gameplay->ball.physics.durability;
}

static void gameplay_resolveBallCollision(gameplay_t *gameplay){
    float radius = gameplay->ball.radius;

    int32_t left    = (int32_t)floorf(gameplay->ball.floatPosition.x - radius);
    int32_t right   = (int32_t)ceilf(gameplay->ball.floatPosition.x + radius);
    int32_t top     = (int32_t)floorf(gameplay->ball.floatPosition.y - radius);
    int32_t bottom  = (int32_t)ceilf(gameplay->ball.floatPosition.y + radius);
    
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
            TileID tileID = gameplay->map->tileIds[tileIdx];
            const tile_t *tile = assetManager_getTile(gameplay->am, tileID);
            
            if(tile->type != TILE_TYPE_WALL){
                continue;
            }
            vector2_t tilePosition = {x, y};
            rectangle_t wallRect = gameplay_getTileRect(tilePosition, tileSize);

            floatVector2_t closestPoint;

            closestPoint.x = clampf(gameplay->ball.floatPosition.x, (float)wallRect.position.x, (float)(wallRect.position.x + wallRect.size.width));
            closestPoint.y = clampf(gameplay->ball.floatPosition.y, (float)wallRect.position.y, (float)(wallRect.position.y + wallRect.size.height));

            floatVector2_t distanceVec;
            distanceVec.x = gameplay->ball.floatPosition.x - closestPoint.x;
            distanceVec.y = gameplay->ball.floatPosition.y - closestPoint.y;
            
            float distanceSquared = distanceVec.x * distanceVec.x + distanceVec.y * distanceVec.y;
            float radiusSquared = radius * radius;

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
                    normalVec.x = 0.0f;
                    normalVec.y = -1.0f;
                    penetration = radius;
                }

                floatVector2_t newBallPosition = gameplay->ball.floatPosition;
                newBallPosition.x += normalVec.x * penetration;
                newBallPosition.y += normalVec.y * penetration;
                gameplay_setBallPosition(&gameplay->ball, newBallPosition);

                float normalVelocity = gameplay->ball.velocity.x * normalVec.x + gameplay->ball.velocity.y * normalVec.y;
                if(normalVelocity < 0.0f){
                    gameplay_applyImpactDamage(gameplay, -normalVelocity, tile->physics.wallHardness);

                    floatVector2_t newBallVelocity = gameplay->ball.velocity;
                    newBallVelocity.x -= (1.0f + gameplay->ball.physics.restitution) * normalVelocity * normalVec.x;
                    newBallVelocity.y -= (1.0f + gameplay->ball.physics.restitution) * normalVelocity * normalVec.y;
                    gameplay_setBallVelocity(&gameplay->ball, newBallVelocity);
                }
            }
        }
    }
}

// typ kafelka, na ktorym znajduje sie srodek kulki
static TileType gameplay_getBallTileType(gameplay_t *gameplay){
    TileID tileID = gameplay_getTileAtPixel(gameplay->map, gameplay->ball.floatPosition);
    const tile_t *tile = assetManager_getTile(gameplay->am, tileID);
    if(tile == NULL){
        return TILE_TYPE_NULL;
    }
    return tile->type;
}

static void gameplay_updateBallPhysics(gameplay_t *gameplay, floatVector2_t gravAcc, float normalAcc, uint32_t deltaTime_ms){
    float dt_s = fminf(deltaTime_ms / 1000.0f, 0.05f);
    floatVector2_t vel = gameplay->ball.velocity;
    float speed = vec2f_length(vel);
    float gravAccLen = vec2f_length(gravAcc);

    // 1. KULKA W SPOCZYNKU — sprawdzamy tarcie statyczne
    if (speed < STOP_SPEED_THRESHOLD) {
        float maxStaticDecel = gameplay->effectiveMuStatic * normalAcc;

        if (gravAccLen <= maxStaticDecel) {
            // Tarcie statyczne utrzymuje kulkę w miejscu mimo lekkiego przechyłu / szumu IMU
            gameplay->ball.acceleration = (floatVector2_t){0.0f, 0.0f};
            gameplay_setBallVelocity(&gameplay->ball, (floatVector2_t){0.0f, 0.0f});
            return;
        }

        // Przekroczono próg tarcia statycznego — kulka rusza, a opór przechodzi w tarcie toczne
        float netScale = fmaxf(0.0f, gravAccLen - gameplay->effectiveMuRolling * normalAcc) / gravAccLen;
        gameplay->ball.acceleration.x = gravAcc.x * netScale;
        gameplay->ball.acceleration.y = gravAcc.y * netScale;

        vel.x = gameplay->ball.acceleration.x * dt_s;
        vel.y = gameplay->ball.acceleration.y * dt_s;
    }
    // 2. KULKA W RUCHU — przyspieszenie grawitacyjne + opór wiskotyczny + tarcie toczne
    else {
        gameplay->ball.acceleration = gravAcc;

        vel.x += gravAcc.x * dt_s;
        vel.y += gravAcc.y * dt_s;

        // Tłumienie proporcjonalne do prędkości
        float viscousFactor = fmaxf(0.0f, 1.0f - gameplay->effectiveDamping * dt_s);
        vel.x *= viscousFactor;
        vel.y *= viscousFactor;

        // Tarcie toczne Coulomba działające przeciwnie do wektora prędkości
        float newSpeed = vec2f_length(vel);
        float rollingDecelDeltaV = gameplay->effectiveMuRolling * normalAcc * dt_s;

        // Zabezpieczenie przed tzw. zero-crossing (drganiem wokół zera przy zatrzymaniu)
        if (newSpeed <= rollingDecelDeltaV) {
            vel.x = 0.0f;
            vel.y = 0.0f;
        } else {
            float scale = (newSpeed - rollingDecelDeltaV) / newSpeed;
            vel.x *= scale;
            vel.y *= scale;
        }
    }

    gameplay_setBallVelocity(&gameplay->ball, vel);

    floatVector2_t newPos = {
        .x = gameplay->ball.floatPosition.x + gameplay->ball.velocity.x * dt_s,
        .y = gameplay->ball.floatPosition.y + gameplay->ball.velocity.y * dt_s
    };
    gameplay_setBallPosition(&gameplay->ball, newPos);
}

void gameplay_setBallAtStartingPosition(ball_t *ball, map_t *map){
    vector2_t ball_startingPosition = gameplay_getTileCenterPixel(map->startingTile, map->tileSize_pixels);
    ball->position.x = ball_startingPosition.x;
    ball->position.y = ball_startingPosition.y;

    ball->floatPosition.x = (float)ball_startingPosition.x;
    ball->floatPosition.y = (float)ball_startingPosition.y;
    ball->velocity.x = 0.0f;
    ball->velocity.y = 0.0f;
    ball->acceleration.x = 0.0f;
    ball->acceleration.y = 0.0f;
}

static gameplayAction_t gameplay_moveBall(gameplay_t *gameplay, uint32_t deltaTime_ms){
    imu_t *imu = input_getImu(gameplay->input);
    orientation_t orient = imu_getOrientation_rad(imu);

    float baseAcc = GRAVITATIONAL_ACCELERATION * PIXELS_PER_METER;

    // Składowa styczna do planszy (uwzględniająca moment bezwładności toczącej się kuli)
    floatVector2_t gravAcc = {
        .x = -baseAcc * gameplay->ball.physics.inertiaFactor * sinf(orient.pitch),
        .y = -baseAcc * gameplay->ball.physics.inertiaFactor * sinf(orient.roll)
    };

    // Składowa prostopadła do planszy (siła nacisku); fmaxf chroni przed ujemnym tarciem przy odwróceniu konsoli
    float cosTilt = fmaxf(0.0f, cosf(orient.pitch) * cosf(orient.roll));
    float normalAcc = baseAcc * cosTilt;

    gameplay_updateBallPhysics(gameplay, gravAcc, normalAcc, deltaTime_ms);
    gameplay_resolveBallCollision(gameplay);

    if(gameplay->ball.durability == 0){
        return GAMEPLAY_ACTION_GAME_OVER;
    }

    TileType ballTileType = gameplay_getBallTileType(gameplay);
    if (ballTileType == TILE_TYPE_HOLE) {
        return GAMEPLAY_ACTION_GAME_OVER;
    }
    if (ballTileType == TILE_TYPE_GOAL) {
        return GAMEPLAY_ACTION_LEVEL_COMPLETED;
    }

    return GAMEPLAY_ACTION_NONE;
}

static void gameplay_setup(gameplay_t *gameplay){
    map_t *map = assetManager_getCurrentMap(gameplay->am);
    gameplay->map = map;
    
    const assetsPack_t *assetsPack = assetManager_getAssetsPack(gameplay->am);

    const sprite_t *sprite = assetManager_getSprite(gameplay->am, assetsPack->ballID);
    gameplay->ball.radius = (float)(sprite->size.width) / 2.00f;

    gameplay->ball.movementBounds.position.x = map->tileSize_pixels.width;
    gameplay->ball.movementBounds.position.y = map->tileSize_pixels.height;
    gameplay->ball.movementBounds.size.width = (map->size_tiles.width * map->tileSize_pixels.width) - 1;
    gameplay->ball.movementBounds.size.height = (map->size_tiles.height * map->tileSize_pixels.height) -1;

    gameplay->ball.id = assetsPack->ballID;

    gameplay->ball.physics = physicsManager_getBallPhysics(gameplay->pm);
    gameplay->ball.lightStyle = physicsManager_getBallLightStyle(gameplay->pm);

    tilePhysics_t tilePhysics = physicsManager_getTilePhysics(gameplay->pm);
    gameplay->effectiveMuStatic = tilePhysics.muStatic * gameplay->ball.physics.frictionFactor;
    gameplay->effectiveMuRolling = tilePhysics.muRolling * gameplay->ball.physics.frictionFactor;
    gameplay->effectiveDamping = tilePhysics.viscousDamping * gameplay->ball.physics.dampingFactor;

}

void gameplay_init(gameplay_t *gameplay, input_t *input, assetManager_t *am, physicsManager_t *pm){
    gameplay->am = am;
    gameplay->pm = pm;
    gameplay->input = input;
    gameplay->wasLaunched_render = false;
    gameplay->wasLaunched_update = false;
    gameplay->background_wasGenerated = false;
    gameplay->playTime_ms = 0;
    gameplay->playTime_pos.x = 0;
    gameplay->playTime_pos.y = 0;

    gameplay_setup(gameplay);
    gameplay_setBallAtStartingPosition(&gameplay->ball, gameplay->map);
    gameplay_resetDurability(gameplay);
}



void gameplay_start(gameplay_t *gameplay){
    gameplay_setup(gameplay);
    gameplay_setBallAtStartingPosition(&gameplay->ball, gameplay->map);
    gameplay_resetDurability(gameplay);
    gameplay->playTime_ms = 0;
    // nowa rozgrywka - nowe tlo
    gameplay->background_wasGenerated = false;
}

gameplayAction_t gameplay_update(gameplay_t *gameplay, uint32_t deltaTime_ms){
    if(!gameplay->wasLaunched_update){
        gameplay_start(gameplay);
        gameplay->wasLaunched_update = true;
        return GAMEPLAY_ACTION_NONE;
    }

    gameplay->playTime_ms += deltaTime_ms;

    button_t *button_back = input_getButton(gameplay->input, BUTTON_BACK);
    if(button_wasPressed(button_back)){
        return GAMEPLAY_ACTION_PAUSE;
    }
    
    // po zakonczeniu rozgrywki (GAME_OVER / LEVEL_COMPLETED) plansza zostaje narysowana pod menu konca gry,
    // a nowa gre rozpoczyna dopiero gameplay_exit
    return gameplay_moveBall(gameplay, deltaTime_ms);
}

// drawBorder = true  - rysowanie razem z plansza: ramka i wypelnienie zawsze
// drawBorder = false - w trakcie gry: tylko wypelnienie i tylko gdy zmienila sie jego wysokosc
static void gameplay_renderDurabilityBar(gameplay_t *gameplay, renderer_t *renderer, bool drawBorder){
    float fraction = gameplay->ball.durability / gameplay->ball.physics.durability;
    int16_t durabilityBarFill = gameplayRenderer_getDurabilityBarFill_px(gameplay->map, fraction);
    
    if(durabilityBarFill == gameplay->renderedDurabilityFill_px && !drawBorder){
        return;
    }

    gameplayRenderer_drawDurabilityBar(renderer, gameplay->map, fraction, drawBorder);
    
    gameplay->renderedDurabilityFill_px = durabilityBarFill;
}

// force = true  - rysowanie razem z plansza: tlo zamalowalo stary tekst, wiec czas rysowany zawsze
// force = false - w trakcie gry: tylko gdy zmienila sie wyswietlana sekunda
static void gameplay_renderPlayTime(gameplay_t *gameplay, renderer_t *renderer, bool force){
    uint32_t playTime_s = gameplay->playTime_ms / 1000;

    if(playTime_s == gameplay->renderedPlayTime_s && !force){
        return;
    }

    gameplayRenderer_drawPlayTime(renderer, &gameplay->background, gameplay->playTime_pos, gameplay->playTime_ms);

    gameplay->renderedPlayTime_s = playTime_s;
}

// plansza: tlo + mapa. Tlo jest losowane tylko raz na rozgrywke, przy kolejnych rysowaniach jest odtwarzane.
static void gameplay_renderBoard(gameplay_t *gameplay, renderer_t *renderer){
    if(!gameplay->background_wasGenerated){
        renderer_clear(renderer, ILI9341_WHITE);
        TileID tiles[3] = {TILE_FLOOR_1, TILE_FLOOR_2, TILE_FLOOR_3};
        uint8_t thresholds[3] = {33, 66, 100};
        Size screenSize;
        screenSize.width  = renderer->ili9341.width;
        screenSize.height = renderer->ili9341.height;
        gameplay->background_wasGenerated = background_generate(&gameplay->background, screenSize, gameplay->map->tileSize_pixels, tiles, thresholds, ARRAY_SIZE(tiles));
    }
    if(gameplay->background_wasGenerated){
        renderer_drawBackground(renderer, &gameplay->background);
    }
    renderer_drawMap(renderer, gameplay->map);
    gameplay_renderDurabilityBar(gameplay, renderer, true);
    gameplay_renderPlayTime(gameplay, renderer, true);
    gameplay->wasLaunched_render = true;
}

static void gameplay_renderBall(gameplay_t *gameplay, renderer_t *renderer){
    imu_t *imu = input_getImu(gameplay->input);
    orientation_t orient = imu_getOrientation_rad(imu);
    gameplayRenderer_drawBall(renderer, gameplay->ball.id, &gameplay->ball.lightStyle, gameplay->ball.floatPosition, -orient.pitch,- orient.roll);
}

void gameplay_render(gameplay_t *gameplay, renderer_t *renderer){
    if(gameplay->wasLaunched_update){
        if(!gameplay->wasLaunched_render){
            gameplay_renderBoard(gameplay, renderer);
        }
        else{
            gameplay_renderBall(gameplay, renderer);
            gameplay_renderDurabilityBar(gameplay, renderer, false);
            gameplay_renderPlayTime(gameplay, renderer, false);
        }
    }
}

// wymusza narysowanie calej planszy (tla i mapy) przy nastepnym renderowaniu
void gameplay_requestRedraw(gameplay_t *gameplay){
    gameplay->wasLaunched_render = false;
}

// wczytuje aktualny styl (grafika kulki, fizyka) bez zmiany pozycji i predkosci kulki
void gameplay_reloadSettings(gameplay_t *gameplay){
    float fraction = gameplay->ball.durability / gameplay->ball.physics.durability;

    gameplay_setup(gameplay);
    gameplay->ball.durability = gameplay->ball.physics.durability * fraction;

    gameplay_requestRedraw(gameplay);
}

uint32_t gameplay_getPlayTime_ms(gameplay_t *gameplay){
    return gameplay->playTime_ms;
}

// rozpoczyna rozgrywke od nowa na aktualnej mapie i w aktualnym stylu, zachowujac wylosowane tlo
void gameplay_restart(gameplay_t *gameplay){
    gameplay_setup(gameplay);
    gameplay_setBallAtStartingPosition(&gameplay->ball, gameplay->map);
    gameplay_resetDurability(gameplay);
    gameplay->playTime_ms = 0;
    gameplay_requestRedraw(gameplay);
}

// przerwanie / zakonczenie rozgrywki - kolejne wywolanie gameplay_update rozpocznie nowa gre
void gameplay_exit(gameplay_t *gameplay){
    gameplay->wasLaunched_update = false;
    gameplay->wasLaunched_render = false;
}

// renderowanie gdy rozgrywka stoi (pauza, menu konca gry): plansza z kulka rysowana tylko wtedy, gdy trzeba ja odswiezyc
void gameplay_renderFrozen(gameplay_t *gameplay, renderer_t *renderer){
    if(!gameplay->wasLaunched_update){
        return;
    }
    if(!gameplay->wasLaunched_render){
        gameplay_renderBoard(gameplay, renderer);
        gameplay_renderBall(gameplay, renderer);
    }
    else{
        gameplay_renderDurabilityBar(gameplay, renderer, false);
    }
}
