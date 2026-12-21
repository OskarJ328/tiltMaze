#pragma once

#include "assetManager.h"
#include "input.h"
#include "renderer.h"
#include "ui.h"

/*
Wybor mapy: przycisk z nazwa mapy i podglad calej mapy na srodku ekranu.
Joystick lewo/prawo od razu zmienia mape w grze.
Uzywany w ustawieniach menu glownego oraz w menu konca gry.
Podglad rysuje tylko mape - tlo pod nia rysuje wlasciciel (menu).
*/

typedef enum
{
    MAP_PICKER_ACTION_NONE,
    MAP_PICKER_ACTION_NEW_MAP
}mapPickerAction_t;

typedef struct
{
    input_t *input;
    assetManager_t *am;

    uint8_t mapIdx;
    int16_t top_y;

    ButtonGraphic nameButton;

    bool buttonGraphics_wereCreated;
    bool option_wasRendered;
}mapPicker_t;

void mapPicker_init(mapPicker_t *picker, input_t *input, assetManager_t *am, int16_t top_y);
void mapPicker_open(mapPicker_t *picker);
void mapPicker_requestRender(mapPicker_t *picker);
mapPickerAction_t mapPicker_update(mapPicker_t *picker);
void mapPicker_render(mapPicker_t *picker, renderer_t *renderer);
