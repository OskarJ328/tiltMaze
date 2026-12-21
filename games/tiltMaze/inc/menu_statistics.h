#pragma once

#include "assetManager.h"
#include "input.h"
#include "renderer.h"
#include "statistics.h"
#include "ui.h"

/*
Podmodul menu glownego wyswietlajacy statystyki.
Okno glowne: wybor Times / Games.
Times: czas dzialania konsoli (odswiezany co sekunde), najkrotsza i najdluzsza wygrana.
Games: liczba wszystkich rozgrywek, wygranych i porazek.
BACK cofa o jedno okno.
*/

typedef enum
{
    MENU_STATISTICS_ACTION_NONE,
    MENU_STATISTICS_ACTION_BACK
}menu_statisticsAction_t;

typedef enum
{
    MENU_STATISTICS_WINDOW_MAIN,
    MENU_STATISTICS_WINDOW_TIMES,
    MENU_STATISTICS_WINDOW_GAMES
}menu_statisticsWindow_t;

typedef enum
{
    MENU_STATISTICS_MAIN_TIMES,
    MENU_STATISTICS_MAIN_GAMES,
    MENU_STATISTICS_MAIN_OPTIONS_COUNT
}menu_statisticsMainOption_t;

// okna Times i Games maja po 3 wiersze, okno glowne uzywa dwoch pierwszych
#define MENU_STATISTICS_ROWS_COUNT 3

typedef struct
{
    input_t *input;
    assetManager_t *am;
    const statistics_t *stats;

    menu_statisticsWindow_t window;
    menu_statisticsMainOption_t option;

    ButtonGraphic rows[MENU_STATISTICS_ROWS_COUNT];

    // czas dzialania wyswietlony ostatnio - wiersz odswiezany jest tylko przy zmianie sekundy
    uint32_t renderedUptime_s;

    bool window_wasRendered;
    bool option_wasRendered;
    bool buttonGraphics_wereCreated;
}menu_statistics_t;

void menu_statistics_init(menu_statistics_t *statistics, input_t *input, assetManager_t *am, const statistics_t *stats);
void menu_statistics_open(menu_statistics_t *statistics);
menu_statisticsAction_t menu_statisticsUpdate(menu_statistics_t *statistics);
void menu_statisticsRender(menu_statistics_t *statistics, renderer_t *renderer);
void menu_statistics_onAssetsChanged(menu_statistics_t *statistics);
