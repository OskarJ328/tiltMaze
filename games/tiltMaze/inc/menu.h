#pragma once

#include "menu_settings.h"
#include "menu_statistics.h"
#include "statistics.h"

typedef enum{
    MENU_ACTION_NONE,
    MENU_ACTION_NEW_GAME
}menuAction_t;

typedef enum{
    MENU_WINDOW_MAIN,
    MENU_WINDOW_SETTINGS,
    MENU_WINDOW_STATISTICS
}menuWindow_t;

typedef enum{
    MENU_MAIN_NEW_GAME,
    MENU_MAIN_SETTINGS,
    MENU_MAIN_STATISTICS
}menu_mainOption_t;

typedef struct{
    input_t *input;
    assetManager_t *am;
    physicsManager_t *pm;

    menuWindow_t window;
    menu_mainOption_t mainOption;
    
    bool buttonGraphics_wereCreated;
    bool window_wasRendered;
    bool option_wasRendered;

    menu_settings_t settings;
    menu_statistics_t statistics;

}menu_t;


void menu_init(menu_t *menu, input_t *input, assetManager_t *am, physicsManager_t *pm, const statistics_t *stats);
menuAction_t menu_update(menu_t *menu);
void menu_render(menu_t *menu, renderer_t *renderer);
void menu_onAssetsChanged(menu_t *menu);