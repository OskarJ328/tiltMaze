#pragma once

#include "assetManager.h"
#include "input.h"
#include "physicsManager.h"
#include "renderer.h"
#include "ui.h"

/*
Wybor stylu (materialu) gry: przycisk z nazwa stylu i przycisk z podgladem jego kafelkow.
Joystick lewo/prawo zmienia wyswietlany styl, CONFIRM ustawia go w grze (grafika + fizyka).
Uzywany w ustawieniach menu glownego oraz w menu pauzy.
*/

typedef enum
{
    STYLE_PICKER_ACTION_NONE,
    STYLE_PICKER_ACTION_NEW_STYLE
}stylePickerAction_t;

typedef struct
{
    input_t *input;
    assetManager_t *am;
    physicsManager_t *pm;

    uint8_t styleIdx;
    int16_t top_y;

    ButtonGraphic nameButton;
    ButtonGraphic previewButton;

    bool buttonGraphics_wereCreated;
    bool option_wasRendered;
}stylePicker_t;

void stylePicker_init(stylePicker_t *picker, input_t *input, assetManager_t *am, physicsManager_t *pm, int16_t top_y);
void stylePicker_setTop(stylePicker_t *picker, int16_t top_y);
void stylePicker_open(stylePicker_t *picker);
void stylePicker_requestRender(stylePicker_t *picker);
stylePickerAction_t stylePicker_update(stylePicker_t *picker);
void stylePicker_render(stylePicker_t *picker, renderer_t *renderer);
