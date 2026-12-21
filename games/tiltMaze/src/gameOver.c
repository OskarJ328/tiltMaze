#include "gameOver.h"
#include "utils.h"

#define JOYSTICK_UP 80.0f
#define JOYSTICK_DOWN -80.0f

#define SPACE_BETWEEN_BUTTON_GRAPHICS_PXL 10
#define MAP_BUTTON_TOP_Y_PXL 0

static const char *winMessage  = "You Win!";
static const char *loseMessage = "Game Over";

static const char *mainOptionNames[GAME_OVER_MAIN_OPTIONS_COUNT] =
{
    [GAME_OVER_MAIN_NEW_GAME]  = "New Game",
    [GAME_OVER_MAIN_MAIN_MENU] = "Main Menu"
};

static const char *newGameOptionNames[GAME_OVER_NEW_GAME_OPTIONS_COUNT] =
{
    [GAME_OVER_NEW_GAME_MAP]   = "Choose Map",
    [GAME_OVER_NEW_GAME_STYLE] = "Choose Style",
    [GAME_OVER_NEW_GAME_START] = "Start"
};

/*
Przyciski ukladane sa w 3 wierszach wysrodkowanych na ekranie:
okno glowne:        komunikat, New Game, Main Menu
okno nowej gry:     Choose Map, Choose Style, Start
*/
static void createButtonGraphics(gameOver_t *gameOver, Size screenSize)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(gameOver->am);
    const sprite_t *textFrame = assetManager_getSprite(gameOver->am, assets->textFrameID);

    uint16_t rowsHeight = GAME_OVER_ROWS_COUNT * textFrame->size.height + (GAME_OVER_ROWS_COUNT - 1) * SPACE_BETWEEN_BUTTON_GRAPHICS_PXL;

    vector2_t rowPositions[GAME_OVER_ROWS_COUNT];
    for(uint8_t row = 0; row < GAME_OVER_ROWS_COUNT; row++)
    {
        rowPositions[row].x = screenSize.width / 2 - textFrame->size.width / 2;
        rowPositions[row].y = (screenSize.height - rowsHeight) / 2 + row * (textFrame->size.height + SPACE_BETWEEN_BUTTON_GRAPHICS_PXL);
    }

    // wybor stylu zajmuje miejsce dwoch gornych wierszy
    stylePicker_setTop(&gameOver->stylePicker, rowPositions[0].y);

    ui_createButtonGraphic(&gameOver->messageButton, assets->fontID, assets->fontColor_1, assets->fontColor_2, assets->textFrameID, rowPositions[0]);
    for(uint8_t option = 0; option < GAME_OVER_MAIN_OPTIONS_COUNT; option++)
    {
        ui_createButtonGraphic(&gameOver->mainButtons[option], assets->fontID, assets->fontColor_1, assets->fontColor_2, assets->textFrameID, rowPositions[option + 1]);
    }
    for(uint8_t option = 0; option < GAME_OVER_NEW_GAME_OPTIONS_COUNT; option++)
    {
        ui_createButtonGraphic(&gameOver->newGameButtons[option], assets->fontID, assets->fontColor_1, assets->fontColor_2, assets->textFrameID, rowPositions[option]);
    }
}

static void resetRenderFlags(gameOver_t *gameOver)
{
    gameOver->window_wasRendered = false;
    gameOver->option_wasRendered = false;
}

// zmiana okna - plansza pod menu musi zostac odswiezona, aby usunac przyciski poprzedniego okna
static gameOverAction_t changeWindow(gameOver_t *gameOver, gameOverWindow_t window, uint8_t option)
{
    gameOver->window = window;
    gameOver->option = option;
    resetRenderFlags(gameOver);
    return GAME_OVER_ACTION_REDRAW;
}

// przesuwa wybrana opcje joystickiem gora/dol (z zawijaniem)
static void updateOption(gameOver_t *gameOver, uint8_t optionsCount)
{
    joystick_t *joystick = input_getJoystick(gameOver->input, LEFT_ANALOG);

    if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_UP))
    {
        gameOver->option = (gameOver->option + optionsCount - 1) % optionsCount;
        gameOver->option_wasRendered = false;
    }
    else if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_DOWN))
    {
        gameOver->option = (gameOver->option + 1) % optionsCount;
        gameOver->option_wasRendered = false;
    }
}

void gameOver_init(gameOver_t *gameOver, input_t *input, assetManager_t *am, physicsManager_t *pm)
{
    gameOver->input = input;
    gameOver->am = am;
    gameOver->pm = pm;

    gameOver->isWin = false;
    gameOver->window = GAME_OVER_WINDOW_MAIN;
    gameOver->option = GAME_OVER_MAIN_NEW_GAME;

    mapPicker_init(&gameOver->mapPicker, input, am, MAP_BUTTON_TOP_Y_PXL);
    stylePicker_init(&gameOver->stylePicker, input, am, pm, 0);

    resetRenderFlags(gameOver);
    gameOver->buttonGraphics_wereCreated = false;
}

// wywolywane przy kazdym zakonczeniu rozgrywki
void gameOver_open(gameOver_t *gameOver, bool isWin)
{
    gameOver->isWin = isWin;
    gameOver->window = GAME_OVER_WINDOW_MAIN;
    gameOver->option = GAME_OVER_MAIN_NEW_GAME;
    // styl mogl zostac zmieniony od ostatniego otwarcia - przyciski tworzone sa od nowa
    gameOver->buttonGraphics_wereCreated = false;
    resetRenderFlags(gameOver);
}

static gameOverAction_t mainWindow_update(gameOver_t *gameOver)
{
    button_t *button_confirm = input_getButton(gameOver->input, BUTTON_CONFIRM);

    if(button_wasPressed(button_confirm))
    {
        switch(gameOver->option)
        {
            case GAME_OVER_MAIN_NEW_GAME:
                return changeWindow(gameOver, GAME_OVER_WINDOW_NEW_GAME, GAME_OVER_NEW_GAME_START);
            case GAME_OVER_MAIN_MAIN_MENU:
                return GAME_OVER_ACTION_MAIN_MENU;
            default:
                return GAME_OVER_ACTION_NONE;
        }
    }
    updateOption(gameOver, GAME_OVER_MAIN_OPTIONS_COUNT);
    return GAME_OVER_ACTION_NONE;
}

static gameOverAction_t newGameWindow_update(gameOver_t *gameOver)
{
    button_t *button_back    = input_getButton(gameOver->input, BUTTON_BACK);
    button_t *button_confirm = input_getButton(gameOver->input, BUTTON_CONFIRM);

    if(button_wasPressed(button_back))
    {
        return changeWindow(gameOver, GAME_OVER_WINDOW_MAIN, GAME_OVER_MAIN_NEW_GAME);
    }

    if(button_wasPressed(button_confirm))
    {
        switch(gameOver->option)
        {
            case GAME_OVER_NEW_GAME_MAP:
                mapPicker_open(&gameOver->mapPicker);
                return changeWindow(gameOver, GAME_OVER_WINDOW_MAP, gameOver->option);
            case GAME_OVER_NEW_GAME_STYLE:
                stylePicker_open(&gameOver->stylePicker);
                return changeWindow(gameOver, GAME_OVER_WINDOW_STYLE, gameOver->option);
            case GAME_OVER_NEW_GAME_START:
                return GAME_OVER_ACTION_NEW_GAME;
            default:
                return GAME_OVER_ACTION_NONE;
        }
    }
    updateOption(gameOver, GAME_OVER_NEW_GAME_OPTIONS_COUNT);
    return GAME_OVER_ACTION_NONE;
}

static gameOverAction_t mapWindow_update(gameOver_t *gameOver)
{
    button_t *button_back = input_getButton(gameOver->input, BUTTON_BACK);

    if(button_wasPressed(button_back))
    {
        return changeWindow(gameOver, GAME_OVER_WINDOW_NEW_GAME, GAME_OVER_NEW_GAME_MAP);
    }
    if(mapPicker_update(&gameOver->mapPicker) == MAP_PICKER_ACTION_NEW_MAP)
    {
        // plansza pod spodem zostanie narysowana z nowa mapa, wiec wybor mapy trzeba narysowac ponownie
        resetRenderFlags(gameOver);
        return GAME_OVER_ACTION_NEW_MAP;
    }
    return GAME_OVER_ACTION_NONE;
}

static gameOverAction_t styleWindow_update(gameOver_t *gameOver)
{
    button_t *button_back = input_getButton(gameOver->input, BUTTON_BACK);

    if(button_wasPressed(button_back))
    {
        return changeWindow(gameOver, GAME_OVER_WINDOW_NEW_GAME, GAME_OVER_NEW_GAME_STYLE);
    }
    if(stylePicker_update(&gameOver->stylePicker) == STYLE_PICKER_ACTION_NEW_STYLE)
    {
        // ramki przyciskow zaleza od stylu
        gameOver->buttonGraphics_wereCreated = false;
        resetRenderFlags(gameOver);
        return GAME_OVER_ACTION_NEW_ASSETS;
    }
    return GAME_OVER_ACTION_NONE;
}

gameOverAction_t gameOver_update(gameOver_t *gameOver)
{
    switch(gameOver->window)
    {
        case GAME_OVER_WINDOW_MAIN:
            return mainWindow_update(gameOver);
        case GAME_OVER_WINDOW_NEW_GAME:
            return newGameWindow_update(gameOver);
        case GAME_OVER_WINDOW_MAP:
            return mapWindow_update(gameOver);
        case GAME_OVER_WINDOW_STYLE:
            return styleWindow_update(gameOver);
        default:
            return GAME_OVER_ACTION_NONE;
    }
}

// rysuje przyciski okna i zaznacza wybrana opcje
static void renderOptions(gameOver_t *gameOver, renderer_t *renderer, ButtonGraphic *buttons, const char **names, uint8_t optionsCount)
{
    if(!gameOver->window_wasRendered)
    {
        for(uint8_t option = 0; option < optionsCount; option++)
        {
            ui_drawButton(renderer, &buttons[option], names[option]);
        }
        gameOver->window_wasRendered = true;
        gameOver->option_wasRendered = false;
    }
    if(!gameOver->option_wasRendered)
    {
        for(uint8_t option = 0; option < optionsCount; option++)
        {
            if(option == gameOver->option)
            {
                ui_pointAtButton(renderer, &buttons[option]);
            }
            else
            {
                ui_unpointAtButton(renderer, &buttons[option]);
            }
        }
        gameOver->option_wasRendered = true;
    }
}

static void mainWindow_render(gameOver_t *gameOver, renderer_t *renderer)
{
    if(!gameOver->window_wasRendered)
    {
        ui_drawButton(renderer, &gameOver->messageButton, gameOver->isWin ? winMessage : loseMessage);
    }
    renderOptions(gameOver, renderer, gameOver->mainButtons, mainOptionNames, GAME_OVER_MAIN_OPTIONS_COUNT);
}

void gameOver_render(gameOver_t *gameOver, renderer_t *renderer)
{
    if(!gameOver->buttonGraphics_wereCreated)
    {
        Size screenSize;
        screenSize.width  = renderer->ili9341.width;
        screenSize.height = renderer->ili9341.height;
        createButtonGraphics(gameOver, screenSize);
        gameOver->buttonGraphics_wereCreated = true;
    }

    switch(gameOver->window)
    {
        case GAME_OVER_WINDOW_MAIN:
            mainWindow_render(gameOver, renderer);
            break;
        case GAME_OVER_WINDOW_NEW_GAME:
            renderOptions(gameOver, renderer, gameOver->newGameButtons, newGameOptionNames, GAME_OVER_NEW_GAME_OPTIONS_COUNT);
            break;
        case GAME_OVER_WINDOW_MAP:
            if(!gameOver->window_wasRendered)
            {
                // plansza pod menu zostala odswiezona - wybor mapy trzeba narysowac w calosci
                mapPicker_requestRender(&gameOver->mapPicker);
                gameOver->window_wasRendered = true;
            }
            mapPicker_render(&gameOver->mapPicker, renderer);
            break;
        case GAME_OVER_WINDOW_STYLE:
            if(!gameOver->window_wasRendered)
            {
                stylePicker_requestRender(&gameOver->stylePicker);
                gameOver->window_wasRendered = true;
            }
            stylePicker_render(&gameOver->stylePicker, renderer);
            break;
        default:
            break;
    }
}
