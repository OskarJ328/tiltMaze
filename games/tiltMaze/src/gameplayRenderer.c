#include "gameplayRenderer.h"
#include "utils.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_TILES 16
#define MAX_TILE_SIZE_PXL 16

static uint16_t finalSpriteData[MAX_TILE_SIZE_PXL * MAX_TILE_SIZE_PXL * MAX_TILES];

static inline float calcLen_vec3f(floatVector3_t vec){
    return sqrtf(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
}

static inline float fastSpecularPow(float x, uint8_t lvl)
{
    float x2 = x * x;
    float x4 = x2 * x2;
    if(lvl <= 1)
    {
        return x4;
    }
    float x8 = x4 * x4;
    if(lvl == 2)
    {
        return x8;
    }
    float x16 = x8 * x8;
    return x16 * x16;
}

// mieszanie dwoch kolorow - tak na prawde polega na policzeniu sredniej wazonej w ktorej wagi wyznacz alpha
// skomplikowanie funkcji wynika z checi optymalizacji
static uint16_t fastBlendRGB565(uint16_t foregroundColor, uint16_t backgroundColor, float alpha) {
    //zamiana na uint8_t w skali od 0 do 32 w celu przyspieszenia obliczen
    uint8_t alpha32 = (uint8_t)(alpha * 32.0f + 0.5f);
    if (alpha32 == 0)  return backgroundColor;
    if (alpha32 >= 32) return foregroundColor;

    uint32_t foreground_redBlue = foregroundColor & 0xF81F;
    uint32_t foreground_green   = foregroundColor & 0x07E0;
    uint32_t background_redBlue = backgroundColor & 0xF81F;
    uint32_t background_green   = backgroundColor & 0x07E0;

    // na początku liczymy średnią ważoną z pierwszego i drugiego planu, następnie dzielimy przez 32 (>>5 = 2^5)
    uint32_t final_redBlue = ((foreground_redBlue * alpha32 + background_redBlue * (32 - alpha32)) >> 5) & 0xF81F;
    uint32_t final_green  = ((foreground_green * alpha32 + background_green * (32 - alpha32)) >> 5) & 0x07E0;
    return (uint16_t)(final_redBlue | final_green);
}

// Bezpieczny odczyt piksela ze sprite'a z uwzględnieniem maski bitowej
static inline uint16_t getMaskedSpritePixel(const sprite_t *sprite, int32_t x, int32_t y, uint16_t fallbackColor) {
    if (sprite->mask != NULL)
    {
        if (!(sprite->mask[y] & (1U << (31 - x))))
        {
            return fallbackColor; // Piksel poza maską nie zanieczyszcza interpolacji kolorem tła
        }
    }
    return sprite->data[y * sprite->size.width + x];
}

// uśrednia 4 sąsiednie pixele.
static void sampleSpriteBilinear(const sprite_t *sprite, floatVector2_t floatPixel, float *outR, float *outG, float *outB)
{

    vector2_t max;
    max.x = sprite->size.width - 1;
    max.y = sprite->size.height - 1;

    floatPixel.x = clampf(floatPixel.x, 0.0f, (float)max.x);
    floatPixel.y = clampf(floatPixel.y, 0.0f, (float)max.y);

    vector2_t leftTopPixel;
    leftTopPixel.x = (int16_t)floorf(floatPixel.x);
    leftTopPixel.y = (int16_t)floorf(floatPixel.y);

    vector2_t rightBottomPixel;
    rightBottomPixel.x = clamp_i16(leftTopPixel.x + 1, 0, max.x);
    rightBottomPixel.y = clamp_i16(leftTopPixel.y + 1, 0, max.y);

    floatVector2_t f;
    f.x = floatPixel.x - (float)leftTopPixel.x;
    f.y = floatPixel.y - (float)leftTopPixel.y;

    floatVector2_t invF;
    invF.x = 1.0f - f.x;
    invF.y = 1.0f - f.y;


    // kolory - Pobieramy 4 sąsiednie piksele; jeśli któryś leży poza maską, zastępujemy go c00
    uint16_t lt_c   = sprite->data[leftTopPixel.y * sprite->size.width + leftTopPixel.x];
    uint16_t rt_c   = getMaskedSpritePixel(sprite, rightBottomPixel.x, leftTopPixel.y, lt_c);
    uint16_t lb_c   = getMaskedSpritePixel(sprite, leftTopPixel.x, rightBottomPixel.y, lt_c);
    uint16_t rb_c   = getMaskedSpritePixel(sprite, rightBottomPixel.x, rightBottomPixel.y, lt_c);

    // wagi - lt, rt, lb, rb tworza kwadrat 1 x 1, f to punkt znajdujacy sie w tym kwadracie dzielacy kwadrat na 4 prostakaty
    // waga danego naroznika jest rowna polu lezacego po przekatnej tego naroznika
    float lt_w = invF.x * invF.y;
    float rt_w = f.x    * invF.y;
    float lb_w = invF.x * f.y;
    float rb_w = f.x    * f.y;

    *outR = ((lt_c >> 11) & 0x1F) * lt_w + ((rt_c >> 11) & 0x1F) * rt_w +
            ((lb_c >> 11) & 0x1F) * lb_w + ((rb_c >> 11) & 0x1F) * rb_w;

    *outG = ((lt_c >> 5)  & 0x3F) * lt_w + ((rt_c >> 5)  & 0x3F) * rt_w +
            ((lb_c >> 5)  & 0x3F) * lb_w + ((rb_c >> 5)  & 0x3F) * rb_w;

    *outB = ( lt_c        & 0x1F) * lt_w + ( rt_c        & 0x1F) * rt_w +
            ( lb_c        & 0x1F) * lb_w + ( rb_c        & 0x1F) * rb_w;

}

void ball_renderDynamic3D(uint16_t *buffer, Size bufferSize,
                          Size tilesCount, Size tileSize, uint16_t wallTileMask,
                          floatVector2_t ballInBuffer, const sprite_t *ballSprite,
                          float roll_rad, float pitch_rad,
                          float shadowOpacity, const ballLightStyle_t *lightStyle)
{
    if (buffer == NULL || ballSprite == NULL || lightStyle == NULL) {
        return;
    }

    float radius = (float)ballSprite->size.width * 0.5f;
    floatVector2_t ballCenter = ballInBuffer;

    // 1. Kierunek światła L na podstawie przechyłu konsoli
    floatVector3_t lightVec;

    lightVec.x = -0.30f - 0.85f * sinf(roll_rad);
    lightVec.y = -0.30f - 0.85f * sinf(pitch_rad);
    lightVec.z =  1.00f;

    float invLenL = 1.0f / calcLen_vec3f(lightVec);

    // normalizacja wektora światłą
    lightVec.x *= invLenL;
    lightVec.y *= invLenL;
    lightVec.z *= invLenL;

    // 2. ETAP A: Miękki cień na podłożu (rysowany przed kulką)
    if (shadowOpacity > 0.01f) {
        float safeLz = fmaxf(lightVec.z, 0.45f);
        float projScale = (radius * 0.85f) / safeLz;

        floatVector2_t shadowCenter;
        shadowCenter.x = ballCenter.x - lightVec.x * projScale;
        shadowCenter.y = ballCenter.y - lightVec.y * projScale;

        float innerR = radius * 0.55f;
        float outerR = radius * 1.35f;

        float invFadeWidth = 1.0f / (outerR - innerR);

        vector2_t shadowMin;
        shadowMin.x = clamp_i16((int16_t)floorf(shadowCenter.x - outerR), 0, bufferSize.width -  1);
        shadowMin.y = clamp_i16((int16_t)floorf(shadowCenter.y - outerR), 0, bufferSize.height - 1);
        vector2_t shadowMax;
        shadowMax.x = clamp_i16((int16_t)ceilf(shadowCenter.x + outerR), 0, bufferSize.width  - 1);
        shadowMax.y = clamp_i16((int16_t)ceilf(shadowCenter.y + outerR), 0, bufferSize.height - 1);

        for (int16_t y = shadowMin.y; y <= shadowMax.y; y++) {
            int16_t tileY = y / tileSize.height;
            for (int16_t x = shadowMin.x; x <= shadowMax.x; x++) {
                int16_t tileX = x / tileSize.width;
                uint16_t tileBitIdx = (uint16_t)(tileY * tilesCount.width + tileX);
                
                if(wallTileMask & (1U << tileBitIdx)){
                    continue;
                }
                
                // dodanie 0.5f wynika z tego ze wyznaczamy dokladny srodek pixela (pxl traktujemy jako kwadrat 1x1)
                float dx = ((float)x + 0.5f) - shadowCenter.x;
                float dy = ((float)y + 0.5f) - shadowCenter.y;
                float dist = sqrtf(dx * dx + dy * dy);

                if (dist < outerR) {
                    float t = clampf((outerR - dist) * invFadeWidth, 0.0f, 1.0f);
                    // zamiana liniowej funkcji t na wielomian 3 stopnia w celu usuniecia wyraznej obreczy wokol srodka cienia
                    float smooth = t * t * (3.0f - 2.0f * t);
                    int32_t idx = (int32_t)(y * bufferSize.width) + x;
                    buffer[idx] = fastBlendRGB565(0x0000, buffer[idx], smooth * shadowOpacity);
                }
            }
        }
    }

    // 3. ETAP B: Teksturowana kulka 3D z subpikselowym wygładzaniem krawędzi
    floatVector3_t halfwayVec = lightVec;
    halfwayVec.z += 1.0f;

    float invLenH = 1.0f / calcLen_vec3f(halfwayVec);
    halfwayVec.x *= invLenH;
    halfwayVec.y *= invLenH;
    halfwayVec.z *= invLenH;
    vector2_t ballMin;
    ballMin.x = clamp_i16((int16_t)floorf(ballCenter.x - radius - 1.00f), 0, bufferSize.width - 1);
    ballMin.y = clamp_i16((int16_t)floorf(ballCenter.y - radius - 1.00f), 0, bufferSize.height - 1);

    vector2_t ballMax;
    ballMax.x = clamp_i16((int16_t)ceilf(ballCenter.x + radius + 1.00f), 0, bufferSize.width - 1);
    ballMax.y = clamp_i16((int16_t)ceilf(ballCenter.y + radius + 1.00f), 0, bufferSize.height - 1);
    
    float invRadius = 1.0f / radius;

    for (int32_t y = ballMin.y; y <= ballMax.y; y++) {
        for (int32_t x = ballMin.x; x <= ballMax.x; x++) {
            float dx = ((float)x + 0.5f) - ballCenter.x;
            float dy = ((float)y + 0.5f) - ballCenter.y;
            float dist = sqrtf(dx * dx + dy * dy);

            // Pokrycie krawędzi na obwodzie kulki (0.0 .. 1.0)
            float alpha = (radius + 0.5f) - dist;
            if (alpha <= 0.0f) continue;
            if (alpha > 1.0f) alpha = 1.0f;

            // Pobranie subpikselowego koloru z tekstury ballSprite
            floatVector2_t floatPixel;
            floatPixel.x = dx + radius - 0.5f;
            floatPixel.y = dy + radius - 0.5f;

            float texR, texG, texB;
            sampleSpriteBilinear(ballSprite, floatPixel, &texR, &texG, &texB);

            // Wektor normalny 3D półkuli
            floatVector3_t normalVec;
            normalVec.x = dx * invRadius;
            normalVec.y = dy * invRadius;
            normalVec.z = sqrtf(fmaxf(0.0f, 1.0f - (normalVec.x * normalVec.x + normalVec.y * normalVec.y)));

            // Oświetlenie Blinn-Phong nałożone na piksel tekstury
            float nDotL = fmaxf(0.0f, normalVec.x * lightVec.x + normalVec.y * lightVec.y + normalVec.z * lightVec.z);
            float diffuse = lightStyle->ambient + (1.0f - lightStyle->ambient) * nDotL;

            float nDotH = fmaxf(0.0f, normalVec.x * halfwayVec.x + normalVec.y * halfwayVec.y + normalVec.z * halfwayVec.z);
            float spec = lightStyle->specularStrength * fastSpecularPow(nDotH, lightStyle->shininessLevel);

            float r = texR * diffuse + 31.0f * spec;
            float g = texG * diffuse + 63.0f * spec;
            float b = texB * diffuse + 31.0f * spec;

            uint16_t shadedColor = ((uint16_t)clampf(r, 0.0f, 31.0f) << 11) |
                                   ((uint16_t)clampf(g, 0.0f, 63.0f) << 5)  |
                                    (uint16_t)clampf(b, 0.0f, 31.0f);

            int32_t idx = y * bufferSize.width + x;
            buffer[idx] = fastBlendRGB565(shadedColor, buffer[idx], alpha);
        }
    }
}


void gameplayRenderer_drawBall(renderer_t *renderer, SpriteID ballSpriteID, const ballLightStyle_t *ballLight, floatVector2_t ballPosition, float roll_rad, float pitch_rad){
    map_t *map = assetManager_getCurrentMap(renderer->am);
    if(map == NULL){
        return;
    }

    const sprite_t *ballSprite = assetManager_getSprite(renderer->am, ballSpriteID);
    if(ballSprite == NULL){
        return;
    }

    map_CountOffset(map, renderer->ili9341.width, renderer->ili9341.height);
    float ballRadius = (float)ballSprite->size.width / 2.0f;

    // wyznaczanie wektora światła L i położenia cienia na planszy na podstawie przechylenia konsoli
    floatVector3_t lightVector;
    lightVector.x = -0.30f - 0.85f * sinf(roll_rad);
    lightVector.y = -0.30f - 0.85f * sinf(pitch_rad);
    lightVector.z = 1.00f;

    // wyznaczenie długości wektora światła
    float lightVector_invLen = 1 / calcLen_vec3f(lightVector);

    // normalizacja wektora światła
    lightVector.x *= lightVector_invLen;
    lightVector.y *= lightVector_invLen;
    lightVector.z *= lightVector_invLen;

    // ograniczenie składowej "z" światła, aby cień nie był nienaturalnie długi
    lightVector.z = fmaxf(lightVector.z, 0.45f);

    // wyznaczanie współczynnika skalowania do określenia środka cienia kulki
    float projScale = (ballRadius * 0.85f) / lightVector.z;

    // wyznaczanie położenia środka kulki
    floatVector2_t shadowCenter;
    shadowCenter.x = ballPosition.x - lightVector.x * projScale;
    shadowCenter.y = ballPosition.y - lightVector.y * projScale;

    // wyznaczanie promienia zewnętrznego cienia
    float shadow_outerR = ballRadius * 1.35f;

    // wyznaczenie prostokąta obejmującego kulke wraz z marginesem na cień
    rectangle_t currentBallRectangle;
    currentBallRectangle.position.x  = (int32_t)floorf(fminf(ballPosition.x - ballRadius - 1.0f, shadowCenter.x - shadow_outerR));
    currentBallRectangle.position.y  = (int32_t)floorf(fminf(ballPosition.y - ballRadius - 1.0f, shadowCenter.y - shadow_outerR));
    currentBallRectangle.size.width  = (int32_t)ceilf(fmaxf( ballPosition.x + ballRadius + 1.0f, shadowCenter.x + shadow_outerR));
    currentBallRectangle.size.height = (int32_t)ceilf(fmaxf( ballPosition.y + ballRadius + 1.0f, shadowCenter.y + shadow_outerR));

    // połączenie aktualnego prostokąta z prostokątem z poprzedniej klatki
    static rectangle_t previousBallRectangle;
    static bool hasPrevRect = false;

    rectangle_t combinedBallRectangle = currentBallRectangle;
    if(hasPrevRect){
        // sprawdzenie czy nie doszło do teleportacji (np. podczas rozpoczęcia kolejnej rozgrywki)
        if(abs(currentBallRectangle.position.x - previousBallRectangle.position.x) < 40 && abs(currentBallRectangle.position.y - previousBallRectangle.position.y) < 40){
            if(previousBallRectangle.position.x < currentBallRectangle.position.x){
                combinedBallRectangle.position.x = previousBallRectangle.position.x;
            }
            if(previousBallRectangle.position.y < currentBallRectangle.position.y){
                combinedBallRectangle.position.y = previousBallRectangle.position.y;
            }
            if(previousBallRectangle.size.width > currentBallRectangle.size.width){
                combinedBallRectangle.size.width = previousBallRectangle.size.width;
            }
            if(previousBallRectangle.size.height > currentBallRectangle.size.height){
                combinedBallRectangle.size.height = previousBallRectangle.size.height;
            }
        }
    }
    hasPrevRect = true;
    previousBallRectangle.position.x = currentBallRectangle.position.x;
    previousBallRectangle.position.y = currentBallRectangle.position.y;
    previousBallRectangle.size.width = currentBallRectangle.size.width;
    previousBallRectangle.size.height = currentBallRectangle.size.height;

    vector2_t maxTile;
    maxTile.x = map->size_tiles.width - 1;
    maxTile.y = map->size_tiles.height - 1;

    vector2_t leftTopTile;
    leftTopTile.x = clamp(combinedBallRectangle.position.x / map->tileSize_pixels.width, 0, maxTile.x);
    leftTopTile.y = clamp(combinedBallRectangle.position.y / map->tileSize_pixels.height, 0, maxTile.y);

    vector2_t rightBottomTile;
    rightBottomTile.x = clamp(combinedBallRectangle.size.width / map->tileSize_pixels.width, 0, maxTile.x);
    rightBottomTile.y = clamp(combinedBallRectangle.size.height / map->tileSize_pixels.height, 0, maxTile.y);

    vector2_t finalSpriteOffset_pxl;
    finalSpriteOffset_pxl.x = leftTopTile.x * map->tileSize_pixels.width;
    finalSpriteOffset_pxl.y = leftTopTile.y * map->tileSize_pixels.height;

    Size finalSpriteSize_tiles;
    finalSpriteSize_tiles.width  = rightBottomTile.x - leftTopTile.x + 1;
    finalSpriteSize_tiles.height = rightBottomTile.y - leftTopTile.y + 1;

    Size finalSpriteSize_pxl;
    finalSpriteSize_pxl.width  = finalSpriteSize_tiles.width * map->tileSize_pixels.width;
    finalSpriteSize_pxl.height = finalSpriteSize_tiles.height * map->tileSize_pixels.height;

    
    uint16_t wallTileMask = 0;
    // skopiowanie czystych kafelkow (tła) do bufora
    for(int16_t y = leftTopTile.y; y <= rightBottomTile.y; y++){
        for(int16_t x = leftTopTile.x; x <= rightBottomTile.x; x++){
            TileID id = map->tileIds[y * map->size_tiles.width + x];
            const tile_t *tile     = assetManager_getTile(renderer->am, id);
            const sprite_t *sprite = assetManager_getSprite(renderer->am, tile->spriteId);

            vector2_t localTile;
            localTile.x = x - leftTopTile.x;
            localTile.y = y - leftTopTile.y;

            if(tile->type == TILE_TYPE_WALL){
                uint16_t tileBitIdx = (uint16_t)(localTile.y * finalSpriteSize_tiles.width + localTile.x);
                wallTileMask |= (1U << tileBitIdx);
            }

            vector2_t tileOffset;
            tileOffset.x = localTile.x * map->tileSize_pixels.width;
            tileOffset.y = localTile.y * map->tileSize_pixels.height;

            for(int16_t py = 0; py < map->tileSize_pixels.height; py++){
                for(int16_t px = 0; px < map->tileSize_pixels.width; px++){
                    uint32_t bufferIdx = (tileOffset.y + py) * finalSpriteSize_pxl.width + (tileOffset.x + px);
                    uint32_t spriteIdx = py * sprite->size.width + px;

                    finalSpriteData[bufferIdx] = sprite->data[spriteIdx];
                }
            }
        }
    }
    floatVector2_t localBall;
    localBall.x = ballPosition.x - (float)finalSpriteOffset_pxl.x;
    localBall.y = ballPosition.y - (float)finalSpriteOffset_pxl.y;

    ball_renderDynamic3D(finalSpriteData, finalSpriteSize_pxl, finalSpriteSize_tiles, map->tileSize_pixels, wallTileMask, localBall, ballSprite, roll_rad, pitch_rad, 0.50f, ballLight);
    
    image_t finalSpriteImage = {
        .Buffer = finalSpriteData,
        .Width  = finalSpriteSize_pxl.width,
        .Height = finalSpriteSize_pxl.height
    };
    ILI9341_drawImage(&renderer->ili9341, map->offset.x + finalSpriteOffset_pxl.x, map->offset.y + finalSpriteOffset_pxl.y, &finalSpriteImage);
}


#define DURABILITY_BAR_WIDTH_PXL    10
#define DURABILITY_BAR_BORDER_PXL   2
#define DURABILITY_BAR_OFFSET       20
#define DURABILITY_BAR_EMPTY_COLOR  0x2104      // ciemnoszary

// polozenie i rozmiar calego paska (z ramka) na ekranie
static rectangle_t durabilityBar_getOuterRect(const map_t *map)
{
    rectangle_t rect = {0};

    Size size;
    size.width = DURABILITY_BAR_WIDTH_PXL;
    size.height = map->size_tiles.height * map->tileSize_pixels.height;
    
    vector2_t position;
    position.x = map->offset.x - DURABILITY_BAR_OFFSET - size.width;
    position.y = map->offset.y;

    rect.size = size;
    rect.position = position;

    return rect;
}

// wysokosc wnetrza paska (bez ramki)
static int16_t durabilityBar_getInnerHeight_px(const map_t *map)
{
    int16_t height = map->size_tiles.height * map->tileSize_pixels.height - 2 * DURABILITY_BAR_BORDER_PXL;

    return height;
}

static rectangle_t durabilityBar_getInnerRect(rectangle_t outerRect)
{
    rectangle_t innerRect = {0};
    
    innerRect.size.width = outerRect.size.width - DURABILITY_BAR_BORDER_PXL * 2;
    innerRect.size.height = outerRect.size.height - DURABILITY_BAR_BORDER_PXL * 2;

    innerRect.position.x = outerRect.position.x + DURABILITY_BAR_BORDER_PXL;
    innerRect.position.y = outerRect.position.y + DURABILITY_BAR_BORDER_PXL;

    return innerRect;
}

// kolor wypelnienia zalezny od pozostalej wytrzymalosci (np. zielony -> zolty -> czerwony)
static color_t durabilityBar_getColor(float fraction)
{
    if(fraction > 0.66f)
    {
        return ILI9341_GREEN;
    }
    
    if(fraction > 0.33f)
    {
        return ILI9341_YELLOW;
    }
    
    return ILI9341_RED;
}

// wysokosc wypelnienia w pikselach dla danego ulamka wytrzymalosci
int16_t gameplayRenderer_getDurabilityBarFill_px(const map_t *map, float fraction)
{
    int16_t fill = (int16_t)ceilf(durabilityBar_getInnerHeight_px(map) * fraction);
    
    return fill;
}

// drawBorder = true rysuje takze ramke; wnetrze: pusta czesc u gory, wypelnienie u dolu
void gameplayRenderer_drawDurabilityBar(renderer_t *renderer, const map_t *map, float fraction, bool drawBorder)
{
    rectangle_t outerRect = durabilityBar_getOuterRect(map);

    if(drawBorder)
    {
        renderer_drawRectangle(renderer, outerRect, ILI9341_BLACK);
    }
    
    color_t barColor = durabilityBar_getColor(fraction);
    int16_t barFill = gameplayRenderer_getDurabilityBarFill_px(map, fraction);
    rectangle_t innerRect = durabilityBar_getInnerRect(outerRect);

    rectangle_t emptyRect    = innerRect;
    emptyRect.size.height   -= barFill;

    rectangle_t fillRect     = innerRect;
    fillRect.position.y      += innerRect.size.height - barFill;
    fillRect.size.height     = barFill;

    if(barFill < innerRect.size.height)
    {
        renderer_drawRectangle(renderer, emptyRect, DURABILITY_BAR_EMPTY_COLOR);
    }
    if(barFill > 0)
    {
        renderer_drawRectangle(renderer, fillRect, barColor);
    }

}

#define PLAY_TIME_COLOR ILI9341_GREEN
static uint16_t playTimeBuffer[16 * 16 * 10];

static void playTime_copyBackground(renderer_t *renderer, background_t *background, vector2_t firstTile, Size tilesCount, uint16_t bufferWidth)
{
    Size tileSize = background->tileSize_pixels;

    for(uint16_t ty = 0; ty < tilesCount.height; ty++)
    {
        for(uint16_t tx = 0; tx < tilesCount.width; tx++)
        {
            uint16_t tileIdx = (firstTile.y + ty) * background->size_tiles.width + (firstTile.x + tx);
            const tile_t *tile = assetManager_getTile(renderer->am, background->tileIds[tileIdx]);
            if(tile == NULL)
            {
                continue;
            }
        
            const sprite_t *sprite = assetManager_getSprite(renderer->am, tile->spriteId);
            if(sprite == NULL)
            {
                continue;
            }

            uint32_t offset = (uint32_t)ty * tileSize.height * bufferWidth + (uint32_t)tx * tileSize.width;
            for(uint16_t sy = 0; sy < tileSize.height; sy++)
            {
                for(uint16_t sx = 0; sx < tileSize.width; sx++)
                {
                    playTimeBuffer[offset + sy * bufferWidth + sx] = sprite->data[sy * tileSize.width + sx];
                }
            }
        }
    }
}

static void playTime_drawText(const font_t *font, const char *text, vector2_t origin, uint16_t bufferWidth, color_t color)
{
    for(uint16_t i = 0; text[i] != '\0'; i++)
    {
        char ch = text[i];
        if(ch < 32 || ch > 126)
        {
            continue;
        }
        uint16_t charX = origin.x + i * (font->width + font->charSpacing);

        for(uint16_t y = 0; y < font->height; y++)
        {
            uint16_t row = font->data[(ch - 32) * font->height + y];
            for(uint16_t x = 0; x < font->width; x++)
            {
                // ta sama kolejnosc bitow co w ILI9341_writeChar
                if(row & (1U << (16 - x)))
                {
                    playTimeBuffer[(uint32_t)(origin.y + y) * bufferWidth + charX + x] = color;
                }
            }
        }
    }
}

void gameplayRenderer_drawPlayTime(renderer_t *renderer, background_t *background, vector2_t position, uint32_t playTime_ms)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(renderer->am);
    if(assets == NULL)
    {
        return;
    }

    const font_t *font = assetManager_getFont(renderer->am, assets->fontID);
    if(font == NULL)
    {
        return;
    }

    uint8_t seconds = (playTime_ms / 1000) % 60;
    uint8_t minutes = playTime_ms / (1000 * 60);

    char text[12];

    snprintf(text, ARRAY_SIZE(text), "%02d:%02d", minutes, seconds);

    Size textSize;
    textSize.width  = strlen(text) * (font->width + font->charSpacing);
    textSize.height = font->height;

    Size tileSize = background->tileSize_pixels;
    
    vector2_t firstTile;
    firstTile.x = position.x / tileSize.width;
    firstTile.y = position.y / tileSize.height;
    
    vector2_t lastTile;
    lastTile.x = (position.x + textSize.width  - 1) / tileSize.width;
    lastTile.y = (position.y + textSize.height - 1) / tileSize.height;

    Size tilesCount;
    tilesCount.width  = lastTile.x - firstTile.x + 1;
    tilesCount.height = lastTile.y - firstTile.y + 1;

    if(lastTile.x >= background->size_tiles.width || lastTile.y >= background->size_tiles.height)
    {
        return;
    }

    Size bufferSize;
    bufferSize.width = tilesCount.width * tileSize.width;
    bufferSize.height = tilesCount.height * tileSize.height;

    playTime_copyBackground(renderer, background, firstTile, tilesCount, bufferSize.width);

    vector2_t textInBuffer;
    textInBuffer.x = position.x - firstTile.x * tileSize.width;
    textInBuffer.y = position.y - firstTile.y * tileSize.height;

    playTime_drawText(font, text, textInBuffer, bufferSize.width, PLAY_TIME_COLOR);

    image_t image = 
    {
        .Buffer = playTimeBuffer,
        .Width  = bufferSize.width,
        .Height = bufferSize.height
    };
    ILI9341_drawImage(&renderer->ili9341, firstTile.x * tileSize.width, firstTile.y * tileSize.height, &image);
}