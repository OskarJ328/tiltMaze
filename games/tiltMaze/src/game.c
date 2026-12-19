#include "game.h"
#include "assetManager.h"
#include "physicsManager.h"
#include "renderer.h"
#include "ui.h"


void game_init(game_t *game, input_t *input){
    game->input = input;
    game->state = GAME_STATE_MENU;

    assetManager_init(&game->am);
    physicsManager_init(&game->pm);
    renderer_init(&game->renderer, &game->am, ILI9341_WHITE);
    
    menu_init(&game->menu, input, &game->am, &game->pm);
    gameplay_init(&game->gameplay, input, &game->am, &game->pm);
    gameOver_init(&game->gameOver, input, &game->am);
    //renderer_drawMap(renderer, MAP_FANTASY);
}

void game_update(game_t *game, uint32_t deltaTime_ms){
    gameplayAction_t gameplayAction;
    menuAction_t menuAction;
    gameOverAction_t gameOverAction;

    switch(game->state){
    case GAME_STATE_MENU:
        menuAction = menu_update(&game->menu);
        if(menuAction == MENU_ACTION_NEW_GAME){
            game->state = GAME_STATE_PLAYING;
        }
        break;
    case GAME_STATE_PLAYING:
        gameplayAction = gameplay_update(&game->gameplay, deltaTime_ms);
        if(gameplayAction == GAMEPLAY_ACTION_GAME_OVER){
            game->state = GAME_STATE_GAME_OVER;
        }
        break;
    case GAME_STATE_GAME_OVER:
        gameOverAction = gameOver_update(&game->gameOver);
        if(gameOverAction == GAME_OVER_ACTION_RESUME){
            game->state = GAME_STATE_MENU;
        }
        break;
    default:
        break;
    }
}

void game_render(game_t *game){
    switch (game->state){
    case GAME_STATE_MENU:
        menu_render(&game->menu, &game->renderer);
        break;
    case GAME_STATE_PLAYING:
        gameplay_render(&game->gameplay, &game->renderer);
        break;
    case GAME_STATE_GAME_OVER:
        gameOver_render(&game->gameOver, &game->renderer);
        break;
    default:
        break;
    }
}