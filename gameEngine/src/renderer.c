#include "assetManager.h"
#include "basicTypes.h"
#include "fonts.h"
#include "ili9341.h"
#include "images.h"
#include "sprite.h"
#include <stdint.h>
#define MAX_TILES 4
#define MAX_TILE_SIZE_PXL 16

#include "renderer.h"
#include "string.h"


void renderer_init(renderer_t *renderer, assetManager_t *am, color_t backgroundColor){
    ili9341_t ili9341 = {
        .csPort = CS_GPIO_Port,
        .csPin = CS_Pin,
        .resPort = RESET_GPIO_Port,
        .resPin = RESET_Pin,
        .dcPort = DC_GPIO_Port,
        .dcPin = DC_Pin,
        .spiHandle = &hspi1,
        .height = ILI9341_HEIGHT,
        .width = ILI9341_WIDTH,
        .colorFormat = BGR
    };
    
    renderer->ili9341 = ili9341;
    renderer->am = am;
    renderer->backgroundColor = backgroundColor;

    
    ILI9341_init(&renderer->ili9341);
    ILI9341_fillScreen(&renderer->ili9341, renderer->backgroundColor);
    ILI9341_swapAxes(&renderer->ili9341);
    ILI9341_invertAxis(&renderer->ili9341, invertBoth);

}

void renderer_setBackgroundColor(renderer_t *renderer, color_t color){
    renderer->backgroundColor = color;
}

void renderer_drawPixel(renderer_t *renderer, vector2_t position, color_t color){
    ILI9341_drawPixel(&renderer->ili9341, position.x, position.y, color);
}

void renderer_drawRectangle(renderer_t *renderer, rectangle_t rectangle, color_t color){
    ILI9341_drawRectangle(&renderer->ili9341, rectangle.position.x, rectangle.position.y, rectangle.size.width, rectangle.size.height, color);
}

void renderer_drawSprite(renderer_t *renderer, SpriteID id, vector2_t position){
    const sprite_t *sprite = assetManager_getSprite(renderer->am, id);
    if(sprite == NULL){
        return;
    }
    image_t spriteImage = {sprite->data, sprite->size.width, sprite->size.height};
    ILI9341_drawImage(&renderer->ili9341, position.x, position.y, &spriteImage);
}

void renderer_drawTile(renderer_t *renderer, TileID id, vector2_t position){
    const tile_t *tile = assetManager_getTile(renderer->am, id);
    if(tile == NULL){
        return;
    }
    renderer_drawSprite(renderer, tile->spriteId, position);
}

void renderer_clear(renderer_t *renderer, color_t color){
    ILI9341_fillScreen(&renderer->ili9341, color);
}

void renderer_drawMap(renderer_t *renderer, map_t *map){
    if(map == NULL){
        return;
    }
    map_CountOffset(map, renderer->ili9341.width, renderer->ili9341.height);
    for(uint8_t y = 0; y < map->size_tiles.height; y++){
        for(uint8_t x = 0; x < map->size_tiles.width; x++){
            vector2_t position;
            position.x = map->offset.x + x * map->tileSize_pixels.width;
            position.y = map->offset.y + y * map->tileSize_pixels.height;
            uint16_t mapIdx = y * map->size_tiles.width + x;
            renderer_drawTile(renderer, map->tileIds[mapIdx], position);
        }
    }
}

void renderer_drawBackground(renderer_t *renderer, const background_t *background){
    if(background == NULL){
        return;
    }
    for(uint8_t y = 0; y < background->size_tiles.height; y++){
        for(uint8_t x = 0; x < background->size_tiles.width; x++){
            vector2_t position;
            position.x = x * background->tileSize_pixels.width;
            position.y = y * background->tileSize_pixels.height;
            uint16_t idx = y * background->size_tiles.width + x;
            renderer_drawTile(renderer, background->tileIds[idx], position);
        }
    }
}

void renderer_drawSpriteWithAlphaMask(renderer_t *renderer, SpriteID id, vector2_t position){
    const sprite_t *sprite = assetManager_getSprite(renderer->am, id);
    if(sprite == NULL){
        return;
    }
    if(sprite->mask == NULL){
        return;
    }
    for(uint8_t y = 0; y < sprite->size.height; y++){
        for(uint8_t x = 0; x < sprite->size.width; x++){
            if(sprite->mask[y] & (1 << (31 - x))){
                uint16_t idx = x + y * sprite->size.width;
                color_t pxl = sprite->data[idx];

                vector2_t currentPosition;
                currentPosition.x = position.x + x;
                currentPosition.y = position.y + y;

                renderer_drawPixel(renderer, currentPosition, pxl);
            }
            
        }
    }
}

void renderer_drawText(renderer_t *renderer, FontID id, const char *text, vector2_t position, color_t color){
    const font_t *font = assetManager_getFont(renderer->am, id);
    if(font == NULL){
        return;
    }
    ILI9341_writeString(&renderer->ili9341, position.x, position.y, font, text, strlen(text), color, renderer->backgroundColor);
}

void renderer_drawText_noBackgroung(renderer_t *renderer, FontID id, const char *text, vector2_t position, color_t color){
    const font_t *font = assetManager_getFont(renderer->am, id);
    if(font == NULL){
        return;
    }
    ILI9341_writeStringWithoutBackground(&renderer->ili9341, position.x, position.y, font, text, strlen(text), color);
}

void renderer_drawText_spriteBackground(renderer_t *renderer, FontID fontID, const char *text, vector2_t position, color_t color, SpriteID backgroundID){
    const font_t *font = assetManager_getFont(renderer->am, fontID);
    if(font == NULL){
        return;
    }
    const sprite_t *sprite = assetManager_getSprite(renderer->am, backgroundID);
    if(sprite == NULL){
        return;
    }
    image_t image = {
        .Buffer = sprite->data,
        .Width = sprite->size.width,
        .Height = sprite->size.height
    };
    ILI9341_writeString_2(&renderer->ili9341, position.x, position.y, font, text, strlen(text), color, &image);
}
