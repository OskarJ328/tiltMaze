#include "background.h"
#include <stdlib.h>

bool background_generate(background_t *background, Size screenSize_pixels, Size tileSize_pixels, const TileID *tiles, const uint8_t *thresholds, uint8_t tilesCount){
    if(tilesCount == 0 || tileSize_pixels.width == 0 || tileSize_pixels.height == 0){
        return false;
    }

    Size size_tiles;
    size_tiles.width  = screenSize_pixels.width / tileSize_pixels.width;
    size_tiles.height = screenSize_pixels.height / tileSize_pixels.height;

    if(size_tiles.width * size_tiles.height > BACKGROUND_MAX_TILES){
        return false;
    }

    background->size_tiles = size_tiles;
    background->tileSize_pixels = tileSize_pixels;

    for(uint16_t idx = 0; idx < size_tiles.width * size_tiles.height; idx++){
        uint8_t randomValue = rand() % 100;

        // gdyby progi nie konczyly sie na 100 - zostaje ostatni kafelek
        TileID id = tiles[tilesCount - 1];
        for(uint8_t i = 0; i < tilesCount; i++){
            if(randomValue < thresholds[i]){
                id = tiles[i];
                break;
            }
        }
        background->tileIds[idx] = id;
    }
    return true;
}
