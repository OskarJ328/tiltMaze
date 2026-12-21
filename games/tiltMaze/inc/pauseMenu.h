#pragma once

#include "assetManager.h"
#include "input.h"
#include "physicsManager.h"
#include "renderer.h"
#include "stylePicker.h"
#include "ui.h"

/*
Menu pauzy wyswietlane na planszy w trakcie rozgrywki (otwierane przyciskiem BACK).
Menu rysuje tylko swoje przyciski - plansze pod nim odswieza gameplay.
Gdy menu potrzebuje czystej planszy pod soba (zmiana okna, zmiana stylu),
zwraca PAUSE_MENU_ACTION_REDRAW lub PAUSE_MENU_ACTION_NEW_ASSETS.
*/

typedef enum{
    PAUSE_MENU_ACTION_NONE,
    PAUSE_MENU_ACTION_RESUME,       // powrot do rozgrywki
    PAUSE_MENU_ACTION_EXIT,         // wyjscie do menu glownego
    PAUSE_MENU_ACTION_REDRAW,       // plansza pod menu musi zostac narysowana od nowa
    PAUSE_MENU_ACTION_NEW_ASSETS    // zmieniono styl - nowa grafika i fizyka, plansza do odswiezenia
}pauseMenuAction_t;

typedef enum{
    PAUSE_MENU_WINDOW_MAIN,
    PAUSE_MENU_WINDOW_STYLE
}pauseMenuWindow_t;

typedef enum{
    PAUSE_MENU_OPTION_RESUME,
    PAUSE_MENU_OPTION_STYLE,
    PAUSE_MENU_OPTION_EXIT,
    PAUSE_MENU_OPTIONS_COUNT
}pauseMenuOption_t;

typedef struct{
    input_t *input;
    assetManager_t *am;
    physicsManager_t *pm;

    pauseMenuWindow_t window;
    pauseMenuOption_t option;

    ButtonGraphic buttonGraphics[PAUSE_MENU_OPTIONS_COUNT];
    stylePicker_t stylePicker;

    bool window_wasRendered;
    bool option_wasRendered;
    bool buttonGraphics_wereCreated;
}pauseMenu_t;

void pauseMenu_init(pauseMenu_t *pauseMenu, input_t *input, assetManager_t *am, physicsManager_t *pm);
void pauseMenu_open(pauseMenu_t *pauseMenu);
pauseMenuAction_t pauseMenu_update(pauseMenu_t *pauseMenu);
void pauseMenu_render(pauseMenu_t *pauseMenu, renderer_t *renderer);
