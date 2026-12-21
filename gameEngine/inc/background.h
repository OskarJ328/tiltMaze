#pragma once

#include "basicTypes.h"
#include "tile.h"
#include <stdbool.h>
#include <stdint.h>

// 320x240 px / kafelki 16x16 px = 20x15 kafelkow
#define BACKGROUND_MAX_TILES 300

/*
Tlo ekranu zapisane podobnie jak mapa - jako siatka TileID.
Dzieki temu raz wylosowane tlo mozna narysowac ponownie w identycznej postaci
(np. po wyjsciu z menu pauzy), a po zmianie stylu zachowuje ono uklad i zmienia tylko grafike.
*/
typedef struct {
    Size size_tiles;
    Size tileSize_pixels;
    TileID tileIds[BACKGROUND_MAX_TILES];
}background_t;

/*
Losuje tlo pokrywajace ekran.
tiles       - kafelki, z ktorych losowane jest tlo
thresholds  - progi w skali 0..100, kafelek tiles[i] wybierany jest gdy wylosowana wartosc < thresholds[i]
              (progi musza byc rosnace, ostatni powinien wynosic 100)
*/
bool background_generate(background_t *background, Size screenSize_pixels, Size tileSize_pixels, const TileID *tiles, const uint8_t *thresholds, uint8_t tilesCount);
