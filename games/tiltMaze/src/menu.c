#include "menu.h"
#include "utils.h"



#define JOYSTICK_UP 80.0f
#define JOYSTICK_DOWN -80.0f
#define SPACE_BETWEEN_BUTTON_GRAPHICS_PXL 10

static ButtonGraphic newGame_buttonGraphic;
static ButtonGraphic settings_buttonGraphic;
static ButtonGraphic statistics_buttonGraphic;

/*
LETTER_NUMBER = NUMBER OF LETTERS FROM LONGEST BUTTON GRAPHIC
RECTANGLE_WIDTH     = (LETTER_NUMBER + 2) * LETTER_WIDTH
RECTANGLE_HEIGHT    = LETTER_HEIGHT * 2
*/
static void menu_createButtonGraphics(assetManager_t *am, Size screenSize){

    const assetsPack_t *assets = assetManager_getAssetsPack(am);
    
    FontID fontID = assets->fontID;
    color_t defaultColor = assets->fontColor_1;
    color_t pointedColor = assets->fontColor_2;
    SpriteID textFrameID = assets->textFrameID;

    const sprite_t *textFrame = assetManager_getSprite(am, textFrameID);

    Size btnGrphs_size = textFrame->size;
    
    vector2_t newGame_pos;
    newGame_pos.x = screenSize.width / 2 - (btnGrphs_size.width / 2);
    newGame_pos.y = 48;
    ui_createButtonGraphic(&newGame_buttonGraphic, fontID, defaultColor, pointedColor, textFrameID, newGame_pos);

    vector2_t settings_pos;
    settings_pos.x = newGame_pos.x;
    settings_pos.y = newGame_pos.y + btnGrphs_size.height + SPACE_BETWEEN_BUTTON_GRAPHICS_PXL;
    ui_createButtonGraphic(&settings_buttonGraphic, fontID, defaultColor, pointedColor, textFrameID, settings_pos);

    vector2_t statistics_pos;
    statistics_pos.x = settings_pos.x;
    statistics_pos.y = settings_pos.y + btnGrphs_size.height + SPACE_BETWEEN_BUTTON_GRAPHICS_PXL;
    ui_createButtonGraphic(&statistics_buttonGraphic, fontID, defaultColor, pointedColor, textFrameID, statistics_pos);
}

void menu_init(menu_t *menu, input_t *input, assetManager_t *am, physicsManager_t *pm, const statistics_t *stats){
    menu->input = input;
    menu->am = am;
    menu->pm = pm;

    menu->mainOption = MENU_MAIN_NEW_GAME;
    menu->window = MENU_WINDOW_MAIN;

    menu->window_wasRendered = false;
    menu->option_wasRendered = false;
    menu->buttonGraphics_wereCreated = false;

    menu_settings_init(&menu->settings, input, am, pm);
    menu_statistics_init(&menu->statistics, input, am, stats);
}

menuAction_t menu_update(menu_t *menu){
    button_t *button_confirm    = input_getButton(menu->input, BUTTON_CONFIRM);
    joystick_t *joystick        = input_getJoystick(menu->input, LEFT_ANALOG);

    switch (menu->window){
    case MENU_WINDOW_MAIN:
        switch(menu->mainOption){
        case MENU_MAIN_NEW_GAME:
            if(button_wasPressed(button_confirm)){
                menu->window_wasRendered = false;
                menu->option_wasRendered = false;
                return MENU_ACTION_NEW_GAME;
            }
            if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_UP)){
                menu->option_wasRendered = false;
                menu->mainOption = MENU_MAIN_STATISTICS;
            }
            else if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_DOWN)){
                menu->option_wasRendered = false;
                menu->mainOption = MENU_MAIN_SETTINGS;
            }
            break;

        case MENU_MAIN_STATISTICS:
            if(button_wasPressed(button_confirm)){
                menu->window_wasRendered = false;
                menu->option_wasRendered = false;
                menu->window = MENU_WINDOW_STATISTICS;
                menu_statistics_open(&menu->statistics);
                break;
            }
            if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_UP)){
                menu->option_wasRendered = false;
                menu->mainOption = MENU_MAIN_SETTINGS;
            }
            else if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_DOWN)){
                menu->option_wasRendered = false;
                menu->mainOption = MENU_MAIN_NEW_GAME;
            }
            break;
        case MENU_MAIN_SETTINGS:
            if(button_wasPressed(button_confirm)){
                menu->window_wasRendered = false;
                menu->option_wasRendered = false;
                menu->window = MENU_WINDOW_SETTINGS;
                break;
            }
            if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_UP)){
                menu->option_wasRendered = false;
                menu->mainOption = MENU_MAIN_NEW_GAME;
            }
            else if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_DOWN)){
                menu->option_wasRendered = false;
                menu->mainOption = MENU_MAIN_STATISTICS;
            }
            break;
        default:
            break;
            
        }
        break;
    case MENU_WINDOW_SETTINGS:
    {
        menu_settingsAction_t menu_settingsAction = menu_settingsUpdate(&menu->settings);
        if(menu_settingsAction == MENU_SETTINGS_ACTION_BACK){
            menu->window_wasRendered = false;
            menu->option_wasRendered = false;
            menu->window = MENU_WINDOW_MAIN;
        }
        else if(menu_settingsAction == MENU_SETTINGS_ACTION_NEW_ASSETS)
        {
            menu->buttonGraphics_wereCreated = false;
            menu_statistics_onAssetsChanged(&menu->statistics);
        }
        break;
    }
    case MENU_WINDOW_STATISTICS:
        if(menu_statisticsUpdate(&menu->statistics) == MENU_STATISTICS_ACTION_BACK){
            menu->window_wasRendered = false;
            menu->option_wasRendered = false;
            menu->window = MENU_WINDOW_MAIN;
        }
        break;
    }
    return MENU_ACTION_NONE;
}
/*
static void menu_drawOption(){
    uint16_t text_length = strlen(text);
    const font_t *font = assetManager_getFont(am, id);



}
*/

static void menu_renderMainWindow(menu_t *menu, renderer_t *renderer){
    if(!menu->buttonGraphics_wereCreated){
        Size screenSize;
        screenSize.width = renderer->ili9341.width;
        screenSize.height = renderer->ili9341.height;

        menu_createButtonGraphics(menu->am, screenSize);

        menu->buttonGraphics_wereCreated = true;
    }
    const assetsPack_t *assets = assetManager_getAssetsPack(renderer->am);
    SpriteID sprites[7] = {assets->floorID_1, assets->floorID_2, assets->floorID_3, assets->wallID_1, assets->wallID_2, assets->wallID_3, assets->holeID};
    uint8_t thresholds[7] = {20, 40, 60, 72, 84, 96, 100}; 
    ui_drawScreenBackground(renderer, sprites, ARRAY_SIZE(sprites), thresholds, ARRAY_SIZE(thresholds));
    ui_drawButton(renderer, &newGame_buttonGraphic, "New Game");
    ui_drawButton(renderer, &settings_buttonGraphic, "Settings");
    ui_drawButton(renderer, &statistics_buttonGraphic, "Statistics");

}

// wywolywane gdy styl zostal zmieniony poza menu (np. w menu pauzy) - przyciski trzeba utworzyc w nowym stylu
void menu_onAssetsChanged(menu_t *menu){
    menu->buttonGraphics_wereCreated = false;
    menu->window_wasRendered = false;
    menu->option_wasRendered = false;
    menu_settings_onAssetsChanged(&menu->settings);
    menu_statistics_onAssetsChanged(&menu->statistics);
}




/*
TILT MAZE

NEW GAME
SETTINGS
STATISTICS

*/

void menu_render(menu_t *menu, renderer_t *renderer){

    switch(menu->window){
    case MENU_WINDOW_MAIN:
        if(!menu->window_wasRendered){
            menu_renderMainWindow(menu, renderer);
            menu->window_wasRendered = true;
        }
        if(!menu->option_wasRendered){
            switch(menu->mainOption){
            case MENU_MAIN_NEW_GAME:
                ui_unpointAtButton(renderer, &statistics_buttonGraphic);
                ui_unpointAtButton(renderer, &settings_buttonGraphic);
                ui_pointAtButton(renderer, &newGame_buttonGraphic);
                //ui_clearButtonPointer(renderer, btnGrph_info);
                //ui_drawButtonPointer(renderer, btnGrph_newGame);
                break;
            case MENU_MAIN_STATISTICS:
                ui_unpointAtButton(renderer, &newGame_buttonGraphic);
                ui_unpointAtButton(renderer, &settings_buttonGraphic);
                ui_pointAtButton(renderer, &statistics_buttonGraphic);
                //ui_clearButtonPointer(renderer, btnGrph_newGame);
                //ui_drawButtonPointer(renderer, btnGrph_info);
                break;
            case MENU_MAIN_SETTINGS:
                ui_unpointAtButton(renderer, &newGame_buttonGraphic);
                ui_unpointAtButton(renderer, &statistics_buttonGraphic);
                ui_pointAtButton(renderer, &settings_buttonGraphic);
                break;
            default:
                break;
            }
            menu->option_wasRendered = true;
        }

        break;
    case MENU_WINDOW_SETTINGS:
        menu_settingsRender(&menu->settings, renderer);        
        break;
    case MENU_WINDOW_STATISTICS:
        menu_statisticsRender(&menu->statistics, renderer);
        break;
    default:
        break;
    }




    /*
    if(!menu->wasRendered){
        renderer_clear(renderer, ILI9341_WHITE);


        rectangle_t rec;
        rec.position.x = 50;
        rec.position.y = 50;
        rec.size.width = 16 * 14;
        rec.size.height = 16 * 2;

        buttonGraphic_t btnGrph;
        btnGrph.background = SPRITE_FLOOR;
        btnGrph.frame = SPRITE_WALL;
        btnGrph.fontColor = ILI9341_WHITE;
        btnGrph.fontID = FONT_GOTH;

        ui_drawButton(renderer, rec, btnGrph, "TILT MAZE :O");


        menu->wasRendered = true;
    }
    */
}