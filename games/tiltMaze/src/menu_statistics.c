#include "menu_statistics.h"
#include "utils.h"
#include <stdio.h>

#define JOYSTICK_UP 80.0f
#define JOYSTICK_DOWN -80.0f

#define SPACE_BETWEEN_BUTTON_GRAPHICS_PXL 10
#define BUTTONS_TOP_Y_PXL 48

#define ROW_TEXT_LENGTH 32

static const char *mainOptionNames[MENU_STATISTICS_MAIN_OPTIONS_COUNT] =
{
    [MENU_STATISTICS_MAIN_TIMES] = "Times",
    [MENU_STATISTICS_MAIN_GAMES] = "Games"
};

static void createButtonGraphics(menu_statistics_t *statistics, Size screenSize)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(statistics->am);
    const sprite_t *textFrame = assetManager_getSprite(statistics->am, assets->textFrameID);

    vector2_t position;
    position.x = screenSize.width / 2 - textFrame->size.width / 2;
    position.y = BUTTONS_TOP_Y_PXL;

    for(uint8_t row = 0; row < MENU_STATISTICS_ROWS_COUNT; row++)
    {
        ui_createButtonGraphic(&statistics->rows[row], assets->fontID, assets->fontColor_1, assets->fontColor_2, assets->textFrameID, position);
        position.y += textFrame->size.height + SPACE_BETWEEN_BUTTON_GRAPHICS_PXL;
    }
}

static void drawBackground(menu_statistics_t *statistics, renderer_t *renderer)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(statistics->am);
    SpriteID sprites[7] = {assets->floorID_1, assets->floorID_2, assets->floorID_3, assets->wallID_1, assets->wallID_2, assets->wallID_3, assets->holeID};
    uint8_t thresholds[7] = {20, 40, 60, 72, 84, 96, 100};
    ui_drawScreenBackground(renderer, sprites, ARRAY_SIZE(sprites), thresholds, ARRAY_SIZE(thresholds));
}

static void resetRenderFlags(menu_statistics_t *statistics)
{
    statistics->window_wasRendered = false;
    statistics->option_wasRendered = false;
}

// h:mm:ss - liczba godzin nie jest ograniczona
static void formatUptime(char *text, const char *label, uint32_t time_s)
{
    unsigned long hours   = time_s / 3600;
    unsigned long minutes = (time_s / 60) % 60;
    unsigned long seconds = time_s % 60;
    snprintf(text, ROW_TEXT_LENGTH, "%s: %lu:%02lu:%02lu", label, hours, minutes, seconds);
}

// m:ss, a gdy nie bylo jeszcze zadnej wygranej: --:--
static void formatPlayTime(char *text, const char *label, bool hasValue, uint32_t time_ms)
{
    if(!hasValue)
    {
        snprintf(text, ROW_TEXT_LENGTH, "%s: --:--", label);
        return;
    }
    uint32_t time_s = time_ms / 1000;
    snprintf(text, ROW_TEXT_LENGTH, "%s: %lu:%02lu", label, (unsigned long)(time_s / 60), (unsigned long)(time_s % 60));
}

static void formatCounter(char *text, const char *label, uint32_t value)
{
    snprintf(text, ROW_TEXT_LENGTH, "%s: %lu", label, (unsigned long)value);
}

void menu_statistics_init(menu_statistics_t *statistics, input_t *input, assetManager_t *am, const statistics_t *stats)
{
    statistics->input = input;
    statistics->am = am;
    statistics->stats = stats;

    statistics->window = MENU_STATISTICS_WINDOW_MAIN;
    statistics->option = MENU_STATISTICS_MAIN_TIMES;
    statistics->renderedUptime_s = 0;

    resetRenderFlags(statistics);
    statistics->buttonGraphics_wereCreated = false;
}

// wywolywane przy wejsciu do statystyk z menu glownego
void menu_statistics_open(menu_statistics_t *statistics)
{
    statistics->window = MENU_STATISTICS_WINDOW_MAIN;
    statistics->option = MENU_STATISTICS_MAIN_TIMES;
    resetRenderFlags(statistics);
}

// ramki przyciskow i kolory czcionki zaleza od stylu
void menu_statistics_onAssetsChanged(menu_statistics_t *statistics)
{
    statistics->buttonGraphics_wereCreated = false;
    resetRenderFlags(statistics);
}

static void changeWindow(menu_statistics_t *statistics, menu_statisticsWindow_t window)
{
    statistics->window = window;
    resetRenderFlags(statistics);
}

menu_statisticsAction_t menu_statisticsUpdate(menu_statistics_t *statistics)
{
    button_t *button_back    = input_getButton(statistics->input, BUTTON_BACK);
    button_t *button_confirm = input_getButton(statistics->input, BUTTON_CONFIRM);
    joystick_t *joystick     = input_getJoystick(statistics->input, LEFT_ANALOG);

    switch(statistics->window)
    {
        case MENU_STATISTICS_WINDOW_MAIN:
            if(button_wasPressed(button_back))
            {
                resetRenderFlags(statistics);
                return MENU_STATISTICS_ACTION_BACK;
            }
            if(button_wasPressed(button_confirm))
            {
                if(statistics->option == MENU_STATISTICS_MAIN_TIMES)
                {
                    changeWindow(statistics, MENU_STATISTICS_WINDOW_TIMES);
                }
                else
                {
                    changeWindow(statistics, MENU_STATISTICS_WINDOW_GAMES);
                }
                break;
            }
            // dwie opcje - gora i dol przelaczaja na ta druga
            if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_UP) || joystick_hasCrossedThreshold_y(joystick, JOYSTICK_DOWN))
            {
                statistics->option = (statistics->option + 1) % MENU_STATISTICS_MAIN_OPTIONS_COUNT;
                statistics->option_wasRendered = false;
            }
            break;

        case MENU_STATISTICS_WINDOW_TIMES:
        case MENU_STATISTICS_WINDOW_GAMES:
            if(button_wasPressed(button_back))
            {
                changeWindow(statistics, MENU_STATISTICS_WINDOW_MAIN);
            }
            break;

        default:
            break;
    }
    return MENU_STATISTICS_ACTION_NONE;
}

static void mainWindow_render(menu_statistics_t *statistics, renderer_t *renderer)
{
    if(!statistics->window_wasRendered)
    {
        drawBackground(statistics, renderer);
        for(uint8_t option = 0; option < MENU_STATISTICS_MAIN_OPTIONS_COUNT; option++)
        {
            ui_drawButton(renderer, &statistics->rows[option], mainOptionNames[option]);
        }
        statistics->window_wasRendered = true;
        statistics->option_wasRendered = false;
    }
    if(!statistics->option_wasRendered)
    {
        for(uint8_t option = 0; option < MENU_STATISTICS_MAIN_OPTIONS_COUNT; option++)
        {
            if(option == statistics->option)
            {
                ui_pointAtButton(renderer, &statistics->rows[option]);
            }
            else
            {
                ui_unpointAtButton(renderer, &statistics->rows[option]);
            }
        }
        statistics->option_wasRendered = true;
    }
}

static void drawUptimeRow(menu_statistics_t *statistics, renderer_t *renderer, uint32_t uptime_s)
{
    char text[ROW_TEXT_LENGTH];
    formatUptime(text, "Uptime", uptime_s);
    ui_drawButton(renderer, &statistics->rows[0], text);
    statistics->renderedUptime_s = uptime_s;
}

static void timesWindow_render(menu_statistics_t *statistics, renderer_t *renderer)
{
    const statistics_t *stats = statistics->stats;
    uint32_t uptime_s = statistics_getUptime_s();

    if(!statistics->window_wasRendered)
    {
        char text[ROW_TEXT_LENGTH];
        drawBackground(statistics, renderer);

        drawUptimeRow(statistics, renderer, uptime_s);

        formatPlayTime(text, "Shortest", stats->hasWin, stats->shortestWin_ms);
        ui_drawButton(renderer, &statistics->rows[1], text);

        formatPlayTime(text, "Longest", stats->hasWin, stats->longestWin_ms);
        ui_drawButton(renderer, &statistics->rows[2], text);

        statistics->window_wasRendered = true;
    }
    else if(uptime_s != statistics->renderedUptime_s)
    {
        // czas dzialania odswiezany na zywo, co sekunde
        drawUptimeRow(statistics, renderer, uptime_s);
    }
}

static void gamesWindow_render(menu_statistics_t *statistics, renderer_t *renderer)
{
    const statistics_t *stats = statistics->stats;

    if(!statistics->window_wasRendered)
    {
        char text[ROW_TEXT_LENGTH];
        drawBackground(statistics, renderer);

        formatCounter(text, "Played", stats->gamesPlayed);
        ui_drawButton(renderer, &statistics->rows[0], text);

        formatCounter(text, "Wins", stats->wins);
        ui_drawButton(renderer, &statistics->rows[1], text);

        formatCounter(text, "Losses", stats->losses);
        ui_drawButton(renderer, &statistics->rows[2], text);

        statistics->window_wasRendered = true;
    }
}

void menu_statisticsRender(menu_statistics_t *statistics, renderer_t *renderer)
{
    if(!statistics->buttonGraphics_wereCreated)
    {
        Size screenSize;
        screenSize.width  = renderer->ili9341.width;
        screenSize.height = renderer->ili9341.height;
        createButtonGraphics(statistics, screenSize);
        statistics->buttonGraphics_wereCreated = true;
    }

    switch(statistics->window)
    {
        case MENU_STATISTICS_WINDOW_MAIN:
            mainWindow_render(statistics, renderer);
            break;
        case MENU_STATISTICS_WINDOW_TIMES:
            timesWindow_render(statistics, renderer);
            break;
        case MENU_STATISTICS_WINDOW_GAMES:
            gamesWindow_render(statistics, renderer);
            break;
        default:
            break;
    }
}
