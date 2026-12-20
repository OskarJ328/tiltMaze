#pragma once

#include "assetManager.h"
#include "input.h"
#include "physicsManager.h"
#include "ui.h"

typedef enum
{
    MENU_SETTINGS_ACTION_NONE,
    MENU_SETTINGS_ACTION_BACK,
    MENU_SETTINGS_ACTION_NEW_ASSETS

}menu_settingsAction_t;

typedef enum
{
    MENU_SETTINGS_MAIN_MAP,
    MENU_SETTINGS_MAIN_STYLE,
    MENU_SETTINGS_MAP_EASY,
    MENU_SETTINGS_MAP_NORMAL,
    MENU_SETTINGS_STYLE_ICE,
    MENU_SETTINGS_STYLE_ICE_FAKE,
    MENU_SETTINGS_STYLE_WOOD,
    MENU_SETTINGS_STYLE_WOOD_FAKE,
    MENU_SETTINGS_STYLE_STEEL,
    MENU_SETTINGS_STYLE_STEEL_FAKE,
    MENU_SETTINGS_STYLE_STONE,
    MENU_SETTINGS_STYLE_STONE_FAKE,
    MENU_SETTINGS_STYLE_RUBBER,
    MENU_SETTINGS_STYLE_RUBBER_FAKE

}menu_settingsOption_t;

typedef enum
{
    MENU_SETTINGS_WINDOW_MAP,
    MENU_SETTINGS_WINDOW_STYLE,
    MENU_SETTINGS_WINDOW_MAIN

}menu_settingsWindow_t;

typedef struct
{
    input_t *input;
    assetManager_t *am;
    physicsManager_t *pm;

    ButtonGraphic buttonGraphics[14];
    
    menu_settingsOption_t main_option;
    menu_settingsOption_t map_option;
    menu_settingsOption_t style_option;

    menu_settingsWindow_t window;

    bool window_wasRendered;
    bool option_wasRendered;
    bool buttonGraphics_wereCreated;

}menu_settings_t;

void menu_settings_init(menu_settings_t *settings, input_t *input, assetManager_t *am, physicsManager_t *pm);
menu_settingsAction_t menu_settingsUpdate(menu_settings_t *settings);
void menu_settingsRender(menu_settings_t *settings, renderer_t *renderer);