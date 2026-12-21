#include "stylePicker.h"
#include "utils.h"

#define JOYSTICK_LEFT -80.0f
#define JOYSTICK_RIGHT 80.0f

#define SPACE_BETWEEN_BUTTON_GRAPHICS_PXL 10

typedef struct
{
    const char *name;
    AssetsID assetsID;
    TilePhysicsID tilePhysicsID;
    BallPhysicsID ballPhysicsID;
}style_t;

// kolejnosc w tablicy = kolejnosc przelaczania joystickiem
static const style_t styles[] =
{
    {"Ice",    ASSETS_ICE,    PHYSICS_TILE_ICE,    PHYSICS_BALL_ICE},
    {"Wood",   ASSETS_WOOD,   PHYSICS_TILE_WOOD,   PHYSICS_BALL_WOOD},
    {"Steel",  ASSETS_STEEL,  PHYSICS_TILE_STEEL,  PHYSICS_BALL_STEEL},
    {"Stone",  ASSETS_STONE,  PHYSICS_TILE_STONE,  PHYSICS_BALL_STONE},
    {"Rubber", ASSETS_RUBBER, PHYSICS_TILE_RUBBER, PHYSICS_BALL_RUBBER}
};

static void createButtonGraphics(stylePicker_t *picker, uint16_t screenWidth)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(picker->am);
    const sprite_t *textFrame = assetManager_getSprite(picker->am, assets->textFrameID);

    vector2_t name_pos;
    name_pos.x = screenWidth / 2 - (textFrame->size.width / 2);
    name_pos.y = picker->top_y;
    ui_createButtonGraphic(&picker->nameButton, assets->fontID, assets->fontColor_1, assets->fontColor_2, assets->textFrameID, name_pos);

    vector2_t preview_pos;
    preview_pos.x = name_pos.x;
    preview_pos.y = name_pos.y + textFrame->size.height + SPACE_BETWEEN_BUTTON_GRAPHICS_PXL;
    ui_createButtonGraphic(&picker->previewButton, assets->fontID, assets->fontColor_1, assets->fontColor_2, assets->textFrameID, preview_pos);
}

// rysuje kafelki wybranego stylu - na chwile przelacza paczke assetow, a potem przywraca aktualna
static void drawStyleSprites(renderer_t *renderer, ButtonGraphic *btnGrph, AssetsID assetsID)
{
    AssetsID currentAssetsID = assetManager_getCurrentAssetsID(renderer->am);
    assetManager_setAssetsPack(renderer->am, assetsID);

    const assetsPack_t *assets = assetManager_getAssetsPack(renderer->am);
    SpriteID sprites[5] = {assets->floorID_1, assets->floorID_3, assets->wallID_1, assets->wallID_3, assets->holeID};

    ui_drawSpritesInButtonGraphic(renderer, btnGrph, sprites, ARRAY_SIZE(sprites));

    assetManager_setAssetsPack(renderer->am, currentAssetsID);
}

static void applyStyle(stylePicker_t *picker)
{
    const style_t *style = &styles[picker->styleIdx];
    assetManager_setAssetsPack(picker->am, style->assetsID);
    physicsManager_setTilePhysics(picker->pm, style->tilePhysicsID);
    physicsManager_setBallPhysics(picker->pm, style->ballPhysicsID);
}

void stylePicker_init(stylePicker_t *picker, input_t *input, assetManager_t *am, physicsManager_t *pm, int16_t top_y)
{
    picker->input = input;
    picker->am = am;
    picker->pm = pm;
    picker->top_y = top_y;
    picker->styleIdx = 0;
    picker->buttonGraphics_wereCreated = false;
    picker->option_wasRendered = false;
}

void stylePicker_setTop(stylePicker_t *picker, int16_t top_y)
{
    if(picker->top_y != top_y)
    {
        picker->top_y = top_y;
        picker->buttonGraphics_wereCreated = false;
    }
}

// wywolywane przy wejsciu do wyboru stylu - jako pierwszy pokazywany jest aktualny styl
void stylePicker_open(stylePicker_t *picker)
{
    AssetsID currentAssetsID = assetManager_getCurrentAssetsID(picker->am);
    for(uint8_t idx = 0; idx < ARRAY_SIZE(styles); idx++)
    {
        if(styles[idx].assetsID == currentAssetsID)
        {
            picker->styleIdx = idx;
            break;
        }
    }
    picker->buttonGraphics_wereCreated = false;
    picker->option_wasRendered = false;
}

// wymusza ponowne narysowanie (np. gdy pod spodem zostalo odswiezone tlo)
void stylePicker_requestRender(stylePicker_t *picker)
{
    picker->option_wasRendered = false;
}

stylePickerAction_t stylePicker_update(stylePicker_t *picker)
{
    button_t *button_confirm = input_getButton(picker->input, BUTTON_CONFIRM);
    joystick_t *joystick     = input_getJoystick(picker->input, LEFT_ANALOG);

    if(button_wasPressed(button_confirm))
    {
        applyStyle(picker);
        // ramki przyciskow i kolory czcionki zaleza od stylu - trzeba je utworzyc na nowo
        picker->buttonGraphics_wereCreated = false;
        picker->option_wasRendered = false;
        return STYLE_PICKER_ACTION_NEW_STYLE;
    }

    uint8_t stylesCount = ARRAY_SIZE(styles);
    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
    {
        picker->styleIdx = (picker->styleIdx + stylesCount - 1) % stylesCount;
        picker->option_wasRendered = false;
    }
    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
    {
        picker->styleIdx = (picker->styleIdx + 1) % stylesCount;
        picker->option_wasRendered = false;
    }
    return STYLE_PICKER_ACTION_NONE;
}

void stylePicker_render(stylePicker_t *picker, renderer_t *renderer)
{
    if(!picker->buttonGraphics_wereCreated)
    {
        createButtonGraphics(picker, renderer->ili9341.width);
        picker->buttonGraphics_wereCreated = true;
        picker->option_wasRendered = false;
    }
    if(!picker->option_wasRendered)
    {
        const style_t *style = &styles[picker->styleIdx];
        ui_drawButton(renderer, &picker->nameButton, style->name);
        drawStyleSprites(renderer, &picker->previewButton, style->assetsID);
        picker->option_wasRendered = true;
    }
}
