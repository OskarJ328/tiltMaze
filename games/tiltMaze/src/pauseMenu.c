#include "pauseMenu.h"
#include "utils.h"

#define JOYSTICK_UP 80.0f
#define JOYSTICK_DOWN -80.0f

#define SPACE_BETWEEN_BUTTON_GRAPHICS_PXL 10

static const char *optionNames[PAUSE_MENU_OPTIONS_COUNT] =
{
    [PAUSE_MENU_OPTION_RESUME] = "Resume",
    [PAUSE_MENU_OPTION_STYLE]  = "Change Style",
    [PAUSE_MENU_OPTION_EXIT]   = "Exit"
};

// przyciski wysrodkowane w pionie i poziomie - menu lezy na srodku planszy
static void createButtonGraphics(pauseMenu_t *pauseMenu, Size screenSize)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(pauseMenu->am);
    const sprite_t *textFrame = assetManager_getSprite(pauseMenu->am, assets->textFrameID);

    uint16_t buttonsHeight = PAUSE_MENU_OPTIONS_COUNT * textFrame->size.height + (PAUSE_MENU_OPTIONS_COUNT - 1) * SPACE_BETWEEN_BUTTON_GRAPHICS_PXL;

    vector2_t position;
    position.x = screenSize.width / 2 - textFrame->size.width / 2;
    position.y = (screenSize.height - buttonsHeight) / 2;

    // wybor stylu zajmuje miejsce dwoch gornych przyciskow menu pauzy
    stylePicker_setTop(&pauseMenu->stylePicker, position.y);

    for(uint8_t option = 0; option < PAUSE_MENU_OPTIONS_COUNT; option++)
    {
        ui_createButtonGraphic(&pauseMenu->buttonGraphics[option], assets->fontID, assets->fontColor_1, assets->fontColor_2, assets->textFrameID, position);
        position.y += textFrame->size.height + SPACE_BETWEEN_BUTTON_GRAPHICS_PXL;
    }
}

static void resetRenderFlags(pauseMenu_t *pauseMenu)
{
    pauseMenu->window_wasRendered = false;
    pauseMenu->option_wasRendered = false;
}

void pauseMenu_init(pauseMenu_t *pauseMenu, input_t *input, assetManager_t *am, physicsManager_t *pm)
{
    pauseMenu->input = input;
    pauseMenu->am = am;
    pauseMenu->pm = pm;

    pauseMenu->window = PAUSE_MENU_WINDOW_MAIN;
    pauseMenu->option = PAUSE_MENU_OPTION_RESUME;

    stylePicker_init(&pauseMenu->stylePicker, input, am, pm, 0);

    resetRenderFlags(pauseMenu);
    pauseMenu->buttonGraphics_wereCreated = false;
}

// wywolywane przy kazdym wejsciu w pauze
void pauseMenu_open(pauseMenu_t *pauseMenu)
{
    pauseMenu->window = PAUSE_MENU_WINDOW_MAIN;
    pauseMenu->option = PAUSE_MENU_OPTION_RESUME;
    // styl mogl zostac zmieniony poza pauza (np. w ustawieniach menu glownego),
    // wiec przyciski sa tworzone od nowa w aktualnym stylu przy kazdym otwarciu
    pauseMenu->buttonGraphics_wereCreated = false;
    resetRenderFlags(pauseMenu);
}

static pauseMenuAction_t mainWindow_update(pauseMenu_t *pauseMenu)
{
    button_t *button_back    = input_getButton(pauseMenu->input, BUTTON_BACK);
    button_t *button_confirm = input_getButton(pauseMenu->input, BUTTON_CONFIRM);
    joystick_t *joystick     = input_getJoystick(pauseMenu->input, LEFT_ANALOG);

    if(button_wasPressed(button_back))
    {
        return PAUSE_MENU_ACTION_RESUME;
    }

    if(button_wasPressed(button_confirm))
    {
        switch(pauseMenu->option)
        {
            case PAUSE_MENU_OPTION_RESUME:
                return PAUSE_MENU_ACTION_RESUME;

            case PAUSE_MENU_OPTION_STYLE:
                pauseMenu->window = PAUSE_MENU_WINDOW_STYLE;
                stylePicker_open(&pauseMenu->stylePicker);
                resetRenderFlags(pauseMenu);
                return PAUSE_MENU_ACTION_REDRAW;

            case PAUSE_MENU_OPTION_EXIT:
                return PAUSE_MENU_ACTION_EXIT;

            default:
                return PAUSE_MENU_ACTION_NONE;
        }
    }

    if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_UP))
    {
        pauseMenu->option = (pauseMenu->option + PAUSE_MENU_OPTIONS_COUNT - 1) % PAUSE_MENU_OPTIONS_COUNT;
        pauseMenu->option_wasRendered = false;
    }
    else if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_DOWN))
    {
        pauseMenu->option = (pauseMenu->option + 1) % PAUSE_MENU_OPTIONS_COUNT;
        pauseMenu->option_wasRendered = false;
    }
    return PAUSE_MENU_ACTION_NONE;
}

static pauseMenuAction_t styleWindow_update(pauseMenu_t *pauseMenu)
{
    button_t *button_back = input_getButton(pauseMenu->input, BUTTON_BACK);

    if(button_wasPressed(button_back))
    {
        pauseMenu->window = PAUSE_MENU_WINDOW_MAIN;
        resetRenderFlags(pauseMenu);
        return PAUSE_MENU_ACTION_REDRAW;
    }

    if(stylePicker_update(&pauseMenu->stylePicker) == STYLE_PICKER_ACTION_NEW_STYLE)
    {
        // ramki przyciskow zaleza od stylu
        pauseMenu->buttonGraphics_wereCreated = false;
        resetRenderFlags(pauseMenu);
        return PAUSE_MENU_ACTION_NEW_ASSETS;
    }
    return PAUSE_MENU_ACTION_NONE;
}

pauseMenuAction_t pauseMenu_update(pauseMenu_t *pauseMenu)
{
    switch(pauseMenu->window)
    {
        case PAUSE_MENU_WINDOW_MAIN:
            return mainWindow_update(pauseMenu);
        case PAUSE_MENU_WINDOW_STYLE:
            return styleWindow_update(pauseMenu);
        default:
            return PAUSE_MENU_ACTION_NONE;
    }
}

static void mainWindow_render(pauseMenu_t *pauseMenu, renderer_t *renderer)
{
    if(!pauseMenu->window_wasRendered)
    {
        for(uint8_t option = 0; option < PAUSE_MENU_OPTIONS_COUNT; option++)
        {
            ui_drawButton(renderer, &pauseMenu->buttonGraphics[option], optionNames[option]);
        }
        pauseMenu->window_wasRendered = true;
        pauseMenu->option_wasRendered = false;
    }
    if(!pauseMenu->option_wasRendered)
    {
        for(uint8_t option = 0; option < PAUSE_MENU_OPTIONS_COUNT; option++)
        {
            if(option == pauseMenu->option)
            {
                ui_pointAtButton(renderer, &pauseMenu->buttonGraphics[option]);
            }
            else
            {
                ui_unpointAtButton(renderer, &pauseMenu->buttonGraphics[option]);
            }
        }
        pauseMenu->option_wasRendered = true;
    }
}

static void styleWindow_render(pauseMenu_t *pauseMenu, renderer_t *renderer)
{
    if(!pauseMenu->window_wasRendered)
    {
        // plansza pod menu zostala odswiezona - wybor stylu trzeba narysowac w calosci
        stylePicker_requestRender(&pauseMenu->stylePicker);
        pauseMenu->window_wasRendered = true;
    }
    stylePicker_render(&pauseMenu->stylePicker, renderer);
}

void pauseMenu_render(pauseMenu_t *pauseMenu, renderer_t *renderer)
{
    if(!pauseMenu->buttonGraphics_wereCreated)
    {
        Size screenSize;
        screenSize.width  = renderer->ili9341.width;
        screenSize.height = renderer->ili9341.height;
        createButtonGraphics(pauseMenu, screenSize);
        pauseMenu->buttonGraphics_wereCreated = true;
    }

    switch(pauseMenu->window)
    {
        case PAUSE_MENU_WINDOW_MAIN:
            mainWindow_render(pauseMenu, renderer);
            break;
        case PAUSE_MENU_WINDOW_STYLE:
            styleWindow_render(pauseMenu, renderer);
            break;
        default:
            break;
    }
}
