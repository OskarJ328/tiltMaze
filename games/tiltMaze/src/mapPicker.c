#include "mapPicker.h"
#include "utils.h"

#define JOYSTICK_LEFT -80.0f
#define JOYSTICK_RIGHT 80.0f

typedef struct
{
    const char *name;
    MapID mapID;
}mapOption_t;

// kolejnosc w tablicy = kolejnosc przelaczania joystickiem
static const mapOption_t mapOptions[] =
{
    {"Level 1", MAP_LEVEL_1},
    {"Level 2", MAP_LEVEL_2},
    {"Level 3", MAP_LEVEL_3},
    {"Level 4", MAP_LEVEL_4},
    {"Level 5", MAP_LEVEL_5}
};

static void createButtonGraphics(mapPicker_t *picker, uint16_t screenWidth)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(picker->am);
    const sprite_t *textFrame = assetManager_getSprite(picker->am, assets->textFrameID);

    vector2_t position;
    position.x = screenWidth / 2 - (textFrame->size.width / 2);
    position.y = picker->top_y;
    ui_createButtonGraphic(&picker->nameButton, assets->fontID, assets->fontColor_1, assets->fontColor_2, assets->textFrameID, position);
}

void mapPicker_init(mapPicker_t *picker, input_t *input, assetManager_t *am, int16_t top_y)
{
    picker->input = input;
    picker->am = am;
    picker->top_y = top_y;
    picker->mapIdx = 0;
    picker->buttonGraphics_wereCreated = false;
    picker->option_wasRendered = false;
}

// wywolywane przy wejsciu do wyboru mapy - pokazywana jest aktualnie ustawiona mapa
void mapPicker_open(mapPicker_t *picker)
{
    MapID currentMapID = assetManager_getCurrentMap(picker->am)->id;
    for(uint8_t idx = 0; idx < ARRAY_SIZE(mapOptions); idx++)
    {
        if(mapOptions[idx].mapID == currentMapID)
        {
            picker->mapIdx = idx;
            break;
        }
    }
    picker->buttonGraphics_wereCreated = false;
    picker->option_wasRendered = false;
}

// wymusza ponowne narysowanie (np. gdy pod spodem zostalo odswiezone tlo)
void mapPicker_requestRender(mapPicker_t *picker)
{
    picker->option_wasRendered = false;
}

mapPickerAction_t mapPicker_update(mapPicker_t *picker)
{
    joystick_t *joystick = input_getJoystick(picker->input, LEFT_ANALOG);

    uint8_t mapsCount = ARRAY_SIZE(mapOptions);
    uint8_t newIdx = picker->mapIdx;
    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
    {
        newIdx = (picker->mapIdx + mapsCount - 1) % mapsCount;
    }
    else if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
    {
        newIdx = (picker->mapIdx + 1) % mapsCount;
    }

    if(newIdx != picker->mapIdx)
    {
        picker->mapIdx = newIdx;
        assetManager_setMap(picker->am, mapOptions[newIdx].mapID);
        picker->option_wasRendered = false;
        return MAP_PICKER_ACTION_NEW_MAP;
    }
    return MAP_PICKER_ACTION_NONE;
}

void mapPicker_render(mapPicker_t *picker, renderer_t *renderer)
{
    if(!picker->buttonGraphics_wereCreated)
    {
        createButtonGraphics(picker, renderer->ili9341.width);
        picker->buttonGraphics_wereCreated = true;
        picker->option_wasRendered = false;
    }
    if(!picker->option_wasRendered)
    {
        ui_drawButton(renderer, &picker->nameButton, mapOptions[picker->mapIdx].name);
        renderer_drawMap(renderer, assetManager_getCurrentMap(picker->am));
        picker->option_wasRendered = true;
    }
}
