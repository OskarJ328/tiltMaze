#pragma once

#include "assetManager.h"
#include "input.h"
#include "mapPicker.h"
#include "physicsManager.h"
#include "renderer.h"
#include "stylePicker.h"
#include "ui.h"

/*
Menu konca gry wyswietlane na planszy po zakonczeniu rozgrywki.
Okno glowne: komunikat (wygrana / przegrana) oraz opcje New Game i Main Menu.
New Game otwiera okno z opcjami Choose Map, Choose Style i Start; BACK cofa o jedno okno.
Menu rysuje tylko swoje przyciski - plansze pod nim odswieza gameplay
(gdy jest to potrzebne, menu zwraca REDRAW, NEW_ASSETS lub NEW_MAP).
*/

typedef enum{
    GAME_OVER_ACTION_NONE,
    GAME_OVER_ACTION_NEW_GAME,      // start nowej rozgrywki
    GAME_OVER_ACTION_MAIN_MENU,     // wyjscie do menu glownego
    GAME_OVER_ACTION_REDRAW,        // plansza pod menu musi zostac narysowana od nowa
    GAME_OVER_ACTION_NEW_ASSETS,    // zmieniono styl - plansza do odswiezenia w nowym stylu
    GAME_OVER_ACTION_NEW_MAP        // zmieniono mape - plansza do odswiezenia z nowa mapa
}gameOverAction_t;

typedef enum{
    GAME_OVER_WINDOW_MAIN,
    GAME_OVER_WINDOW_NEW_GAME,
    GAME_OVER_WINDOW_MAP,
    GAME_OVER_WINDOW_STYLE
}gameOverWindow_t;

// opcje okna glownego
typedef enum{
    GAME_OVER_MAIN_NEW_GAME,
    GAME_OVER_MAIN_MAIN_MENU,
    GAME_OVER_MAIN_OPTIONS_COUNT
}gameOverMainOption_t;

// opcje okna nowej rozgrywki
typedef enum{
    GAME_OVER_NEW_GAME_MAP,
    GAME_OVER_NEW_GAME_STYLE,
    GAME_OVER_NEW_GAME_START,
    GAME_OVER_NEW_GAME_OPTIONS_COUNT
}gameOverNewGameOption_t;

// komunikat + przyciski okna glownego / przyciski okna nowej rozgrywki - po 3 wiersze
#define GAME_OVER_ROWS_COUNT 3

typedef struct{
    input_t *input;
    assetManager_t *am;
    physicsManager_t *pm;

    bool isWin;

    gameOverWindow_t window;
    uint8_t option;

    ButtonGraphic messageButton;
    ButtonGraphic mainButtons[GAME_OVER_MAIN_OPTIONS_COUNT];
    ButtonGraphic newGameButtons[GAME_OVER_NEW_GAME_OPTIONS_COUNT];

    mapPicker_t mapPicker;
    stylePicker_t stylePicker;

    bool window_wasRendered;
    bool option_wasRendered;
    bool buttonGraphics_wereCreated;
}gameOver_t;

void gameOver_init(gameOver_t *gameOver, input_t *input, assetManager_t *am, physicsManager_t *pm);
void gameOver_open(gameOver_t *gameOver, bool isWin);
gameOverAction_t gameOver_update(gameOver_t *gameOver);
void gameOver_render(gameOver_t *gameOver, renderer_t *renderer);
