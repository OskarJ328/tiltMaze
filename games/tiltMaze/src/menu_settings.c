#include "menu_settings.h"
#include "utils.h"

#define JOYSTICK_UP 80.0f
#define JOYSTICK_DOWN -80.0f
#define JOYSTICK_LEFT -80.0f
#define JOYSTICK_RIGHT 80.0f

#define SPACE_BETWEEN_BUTTON_GRAPHICS_PXL 10

static void createButtonGraphics(assetManager_t *am, Size screenSize, ButtonGraphic *btnGrphs)
{   
    const assetsPack_t *assets = assetManager_getAssetsPack(am);
    
    FontID fontID = assets->fontID;
    color_t defaultColor = assets->fontColor_1;
    color_t pointedColor = assets->fontColor_2;
    SpriteID textFrameID = assets->textFrameID;

    const sprite_t *textFrame = assetManager_getSprite(am, textFrameID);

    Size btnGrphs_size = textFrame->size;
    
    /*
    MAIN
    */

    vector2_t changeMap_pos;
    changeMap_pos.x = screenSize.width / 2 - (btnGrphs_size.width / 2);
    changeMap_pos.y = 48;
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_MAIN_MAP], fontID, defaultColor, pointedColor, textFrameID, changeMap_pos);

    vector2_t changeStyle_pos;
    changeStyle_pos.x = changeMap_pos.x;
    changeStyle_pos.y = changeMap_pos.y + btnGrphs_size.height + SPACE_BETWEEN_BUTTON_GRAPHICS_PXL;
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_MAIN_STYLE], fontID, defaultColor, pointedColor, textFrameID, changeStyle_pos);

    /*
    MAP
    */
    vector2_t mapOption_pos;
    mapOption_pos.x = changeMap_pos.x;
    mapOption_pos.y = 0;
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_MAP_EASY], fontID, defaultColor, pointedColor, textFrameID, mapOption_pos);
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_MAP_NORMAL], fontID, defaultColor, pointedColor, textFrameID, mapOption_pos);

    /*
    STYLE
    */
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_ICE], fontID, defaultColor, pointedColor, textFrameID, changeMap_pos);
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_ICE_FAKE], fontID, defaultColor, pointedColor, textFrameID, changeStyle_pos);
    
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_WOOD], fontID, defaultColor, pointedColor, textFrameID, changeMap_pos);
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_WOOD_FAKE], fontID, defaultColor, pointedColor, textFrameID, changeStyle_pos);

    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_STEEL], fontID, defaultColor, pointedColor, textFrameID, changeMap_pos);
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_STEEL_FAKE], fontID, defaultColor, pointedColor, textFrameID, changeStyle_pos);

    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_STONE], fontID, defaultColor, pointedColor, textFrameID, changeMap_pos);
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_STONE_FAKE], fontID, defaultColor, pointedColor, textFrameID, changeStyle_pos);

    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_RUBBER], fontID, defaultColor, pointedColor, textFrameID, changeMap_pos);
    ui_createButtonGraphic(&btnGrphs[MENU_SETTINGS_STYLE_RUBBER_FAKE], fontID, defaultColor, pointedColor, textFrameID, changeStyle_pos);
}

static void main_renderWindow(menu_settings_t *settings, renderer_t *renderer)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(settings->am);
    SpriteID sprites[7] = {assets->floorID_1, assets->floorID_2, assets->floorID_3, assets->wallID_1, assets->wallID_2, assets->wallID_3, assets->holeID};
    uint8_t thresholds[7] = {20, 40, 60, 72, 84, 96, 100}; 
    ui_drawScreenBackground(renderer, sprites, ARRAY_SIZE(sprites), thresholds, ARRAY_SIZE(thresholds));
    ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAIN_MAP], "Choose Map");
    ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAIN_STYLE], "Choose Style");
}

static void map_renderWindow(menu_settings_t *settings, renderer_t *renderer)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(settings->am);
    SpriteID sprites[7] = {assets->floorID_1, assets->floorID_2, assets->floorID_3, assets->wallID_1, assets->wallID_2, assets->wallID_3, assets->holeID};
    uint8_t thresholds[7] = {20, 40, 60, 72, 84, 96, 100}; 
    ui_drawScreenBackground(renderer, sprites, ARRAY_SIZE(sprites), thresholds, ARRAY_SIZE(thresholds));
    //ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAP_EASY], "Easy Map");
    //ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAP_NORMAL], "Normal Map");
}

static void style_renderWindow(menu_settings_t *settings, renderer_t *renderer)
{
    const assetsPack_t *assets = assetManager_getAssetsPack(settings->am);
    SpriteID sprites[7] = {assets->floorID_1, assets->floorID_2, assets->floorID_3, assets->wallID_1, assets->wallID_2, assets->wallID_3, assets->holeID};
    uint8_t thresholds[7] = {20, 40, 60, 72, 84, 96, 100}; 
    ui_drawScreenBackground(renderer, sprites, ARRAY_SIZE(sprites), thresholds, ARRAY_SIZE(thresholds));
    //ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_ICE], "Ice Style");
    //ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_WOOD], "Wood Style");
}

static void style_drawSprites(renderer_t *renderer, ButtonGraphic *btnGrph, AssetsID assetsID)
{
    AssetsID currentAssetsID = assetManager_getCurrentAssetsID(renderer->am);
    assetManager_setAssetsPack(renderer->am, assetsID);

    const assetsPack_t *assets = assetManager_getAssetsPack(renderer->am);
    SpriteID sprites[5] = {assets->floorID_1, assets->floorID_3, assets->wallID_1, assets->wallID_3, assets->holeID};

    ui_drawSpritesInButtonGraphic(renderer, btnGrph, sprites, ARRAY_SIZE(sprites));

    assetManager_setAssetsPack(renderer->am, currentAssetsID);  
}


void menu_settings_init(menu_settings_t *settings, input_t *input, assetManager_t *am, physicsManager_t *pm)
{
    settings->input = input;
    settings->am = am;
    settings->pm = pm;

    settings->main_option = MENU_SETTINGS_MAIN_MAP;
    // opcja wyswietlana w menu musi odpowiadac mapie ustawionej w assetManagerze
    if(assetManager_getCurrentMap(am)->id == MAP_FANTASY_2)
    {
        settings->map_option = MENU_SETTINGS_MAP_NORMAL;
    }
    else
    {
        settings->map_option = MENU_SETTINGS_MAP_EASY;
    }
    settings->style_option = MENU_SETTINGS_STYLE_ICE;
    settings->window = MENU_SETTINGS_WINDOW_MAIN;
    settings->option_wasRendered = false;
    settings->window_wasRendered = false;
    settings->buttonGraphics_wereCreated = false;
}

menu_settingsAction_t menu_settingsUpdate(menu_settings_t *settings){
    button_t *button_back    = input_getButton(settings->input, BUTTON_BACK);
    button_t *button_confirm = input_getButton(settings->input, BUTTON_CONFIRM);
    joystick_t *joystick     = input_getJoystick(settings->input, LEFT_ANALOG);

    switch(settings->window)
    {
        case MENU_SETTINGS_WINDOW_MAIN:
            if(button_wasPressed(button_back))
            {
                settings->window_wasRendered = false;
                settings->option_wasRendered = false;
                return MENU_SETTINGS_ACTION_BACK;
            }
            switch(settings->main_option)
            {
                case MENU_SETTINGS_MAIN_MAP:
                    if(button_wasPressed(button_confirm))
                    {
                        settings->window_wasRendered = false;
                        settings->option_wasRendered = false;
                        settings->window = MENU_SETTINGS_WINDOW_MAP;
                    }
                    if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_UP))
                    {
                        settings->option_wasRendered = false;
                        settings->main_option = MENU_SETTINGS_MAIN_STYLE;
                    }
                    else if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_DOWN))
                    {   
                        settings->option_wasRendered = false;
                        settings->main_option = MENU_SETTINGS_MAIN_STYLE;                        
                    }
                    break;
                case MENU_SETTINGS_MAIN_STYLE:
                    if(button_wasPressed(button_confirm))
                    {
                        settings->window_wasRendered = false;
                        settings->option_wasRendered = false;
                        settings->window = MENU_SETTINGS_WINDOW_STYLE;
                    }
                    if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_UP))
                    {
                        settings->option_wasRendered = false;
                        settings->main_option = MENU_SETTINGS_MAIN_MAP;
                    }
                    else if(joystick_hasCrossedThreshold_y(joystick, JOYSTICK_DOWN))
                    {   
                        settings->option_wasRendered = false;
                        settings->main_option = MENU_SETTINGS_MAIN_MAP;                        
                    }
                    break;
                default:
                    break;
            }
            break;
        case MENU_SETTINGS_WINDOW_MAP:
            if(button_wasPressed(button_back))
            {
                settings->window_wasRendered = false;
                settings->option_wasRendered = false;
                settings->window = MENU_SETTINGS_WINDOW_MAIN;
                break;
            }
            switch(settings->map_option)
            {
                case MENU_SETTINGS_MAP_EASY:
                    
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
                    {
                        settings->map_option = MENU_SETTINGS_MAP_NORMAL;
                        assetManager_setMap(settings->am, MAP_FANTASY_2);
                        settings->option_wasRendered = false;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
                    {
                        settings->map_option = MENU_SETTINGS_MAP_NORMAL;
                        assetManager_setMap(settings->am, MAP_FANTASY_2);
                        settings-> option_wasRendered = false;
                    }
                    break;

                case MENU_SETTINGS_MAP_NORMAL:

                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
                    {
                        settings->map_option = MENU_SETTINGS_MAP_EASY;
                        assetManager_setMap(settings->am, MAP_FANTASY_1);
                        settings->option_wasRendered = false;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
                    {
                        settings->map_option = MENU_SETTINGS_MAP_EASY;
                        assetManager_setMap(settings->am, MAP_FANTASY_1);
                        settings-> option_wasRendered = false;
                    } 
                    break;

                default:
                    break;
            }

            break;
        case MENU_SETTINGS_WINDOW_STYLE:
            if(button_wasPressed(button_back))
            {
                settings->window_wasRendered = false;
                settings->option_wasRendered = false;
                settings->window = MENU_SETTINGS_WINDOW_MAIN;
                break;
            }
            switch(settings->style_option)
            {
                case MENU_SETTINGS_STYLE_ICE:
                    if(button_wasPressed(button_confirm))
                    {
                        settings->window_wasRendered = false;
                        settings->option_wasRendered = false;
                        settings->buttonGraphics_wereCreated = false;

                        assetManager_setAssetsPack(settings->am, ASSETS_ICE);
                        
                        physicsManager_setTilePhysics(settings->pm, PHYSICS_TILE_ICE);
                        physicsManager_setBallPhysics(settings->pm, PHYSICS_BALL_ICE);

                        return MENU_SETTINGS_ACTION_NEW_ASSETS;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_RUBBER;
                        settings->option_wasRendered = false;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_WOOD;
                        settings-> option_wasRendered = false;
                    }
                    break;

                case MENU_SETTINGS_STYLE_WOOD:
                    if(button_wasPressed(button_confirm))
                    {
                        settings->window_wasRendered = false;
                        settings->option_wasRendered = false;
                        settings->buttonGraphics_wereCreated = false;

                        assetManager_setAssetsPack(settings->am, ASSETS_WOOD);

                        physicsManager_setTilePhysics(settings->pm, PHYSICS_TILE_WOOD);
                        physicsManager_setBallPhysics(settings->pm, PHYSICS_BALL_WOOD);

                        return MENU_SETTINGS_ACTION_NEW_ASSETS;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_ICE;
                        settings->option_wasRendered = false;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_STEEL;
                        settings-> option_wasRendered = false;
                    } 
                    break;

                case MENU_SETTINGS_STYLE_STEEL:
                    if(button_wasPressed(button_confirm))
                    {
                        settings->window_wasRendered = false;
                        settings->option_wasRendered = false;
                        settings->buttonGraphics_wereCreated = false;

                        assetManager_setAssetsPack(settings->am, ASSETS_STEEL);

                        physicsManager_setTilePhysics(settings->pm, PHYSICS_TILE_STEEL);
                        physicsManager_setBallPhysics(settings->pm, PHYSICS_BALL_STEEL);

                        return MENU_SETTINGS_ACTION_NEW_ASSETS;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_WOOD;
                        settings->option_wasRendered = false;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_STONE;
                        settings-> option_wasRendered = false;
                    } 
                    break;

                case MENU_SETTINGS_STYLE_STONE:
                    if(button_wasPressed(button_confirm))
                    {
                        settings->window_wasRendered = false;
                        settings->option_wasRendered = false;
                        settings->buttonGraphics_wereCreated = false;

                        assetManager_setAssetsPack(settings->am, ASSETS_STONE);

                        physicsManager_setTilePhysics(settings->pm, PHYSICS_TILE_STONE);
                        physicsManager_setBallPhysics(settings->pm, PHYSICS_BALL_STONE);

                        return MENU_SETTINGS_ACTION_NEW_ASSETS;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_STEEL;
                        settings->option_wasRendered = false;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_RUBBER;
                        settings-> option_wasRendered = false;
                    } 
                    break;

                case MENU_SETTINGS_STYLE_RUBBER:
                    if(button_wasPressed(button_confirm))
                    {
                        settings->window_wasRendered = false;
                        settings->option_wasRendered = false;
                        settings->buttonGraphics_wereCreated = false;

                        assetManager_setAssetsPack(settings->am, ASSETS_RUBBER);

                        physicsManager_setTilePhysics(settings->pm, PHYSICS_TILE_RUBBER);
                        physicsManager_setBallPhysics(settings->pm, PHYSICS_BALL_RUBBER);

                        return MENU_SETTINGS_ACTION_NEW_ASSETS;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_LEFT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_STONE;
                        settings->option_wasRendered = false;
                    }
                    if(joystick_hasCrossedThreshold_x(joystick, JOYSTICK_RIGHT))
                    {
                        settings->style_option = MENU_SETTINGS_STYLE_ICE;
                        settings-> option_wasRendered = false;
                    } 
                    break;
                
                default:
                    break;
            }
            break;
        default:
            break;
    }
    return MENU_SETTINGS_ACTION_NONE;
}

void menu_settingsRender(menu_settings_t *settings, renderer_t *renderer)
{
    if(!settings->buttonGraphics_wereCreated)
    {
        Size screenSize;
        screenSize.width  = renderer->ili9341.width;
        screenSize.height = renderer->ili9341.height;
        createButtonGraphics(settings->am, screenSize, settings->buttonGraphics);
        settings->buttonGraphics_wereCreated = true;
    }

    switch(settings->window)
    {
        case MENU_SETTINGS_WINDOW_MAIN:
            if(!settings->window_wasRendered)
            {
                main_renderWindow(settings, renderer);
                settings->window_wasRendered = true;
            }
            if(!settings->option_wasRendered)
            {
                switch(settings->main_option)
                {
                    case MENU_SETTINGS_MAIN_MAP:
                        ui_unpointAtButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAIN_STYLE]);
                        ui_pointAtButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAIN_MAP]);
                        break;
                    case MENU_SETTINGS_MAIN_STYLE:
                        ui_unpointAtButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAIN_MAP]);
                        ui_pointAtButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAIN_STYLE]);
                        break;
                    default:
                        break;
                }
                settings->option_wasRendered = true;
            }
            break;

        case MENU_SETTINGS_WINDOW_MAP:
            if(!settings->window_wasRendered)
            {
                map_renderWindow(settings, renderer);
                settings->window_wasRendered = true;
            }
            if(!settings->option_wasRendered)
            {
                map_t *map = assetManager_getCurrentMap(renderer->am); 
                switch(settings->map_option)
                {
                    case MENU_SETTINGS_MAP_EASY:
                        map_renderWindow(settings, renderer);
                        ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAP_EASY],   "Easy");
                        renderer_drawMap(renderer, map);    
                        break;
                    case MENU_SETTINGS_MAP_NORMAL:
                        map_renderWindow(settings, renderer);
                        ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_MAP_NORMAL], "Normal");
                        renderer_drawMap(renderer, map);   
                        break;
                    default:
                        break;
                }
                settings->option_wasRendered = true;
            }
            break;
        case MENU_SETTINGS_WINDOW_STYLE:
            if(!settings->window_wasRendered)
            {
                style_renderWindow(settings, renderer);
                settings->window_wasRendered = true;
            }
            if(!settings->option_wasRendered)
            {
                switch(settings->style_option)
                {
                    case MENU_SETTINGS_STYLE_ICE:                        
                        ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_ICE], "Ice");
                        style_drawSprites(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_ICE_FAKE], ASSETS_ICE);
                        break;

                    case MENU_SETTINGS_STYLE_WOOD:                        
                        ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_WOOD], "Wood");
                        style_drawSprites(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_WOOD_FAKE], ASSETS_WOOD);
                        break;

                    case MENU_SETTINGS_STYLE_STEEL:
                        ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_STEEL], "Steel");
                        style_drawSprites(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_STEEL_FAKE], ASSETS_STEEL);
                        break;

                    case MENU_SETTINGS_STYLE_STONE:
                        ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_STONE], "Stone");
                        style_drawSprites(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_STONE_FAKE], ASSETS_STONE);
                        break;

                    case MENU_SETTINGS_STYLE_RUBBER:
                        ui_drawButton(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_RUBBER], "Rubber");
                        style_drawSprites(renderer, &settings->buttonGraphics[MENU_SETTINGS_STYLE_RUBBER_FAKE], ASSETS_RUBBER);
                        break;

                    default:
                        break;      
                }
                settings->option_wasRendered = true;
            }
            break;
        default:
            break;
    }
}