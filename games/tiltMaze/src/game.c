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
    
    statistics_init(&game->stats);
    menu_init(&game->menu, input, &game->am, &game->pm, &game->stats);
    gameplay_init(&game->gameplay, input, &game->am, &game->pm);
    gameOver_init(&game->gameOver, input, &game->am, &game->pm);
    pauseMenu_init(&game->pauseMenu, input, &game->am, &game->pm);
    //renderer_drawMap(renderer, MAP_FANTASY);
}

void game_update(game_t *game, uint32_t deltaTime_ms){
    gameplayAction_t gameplayAction;
    menuAction_t menuAction;
    gameOverAction_t gameOverAction;
    pauseMenuAction_t pauseMenuAction;

    switch(game->state){
    case GAME_STATE_MENU:
        menuAction = menu_update(&game->menu);
        if(menuAction == MENU_ACTION_NEW_GAME){
            game->state = GAME_STATE_PLAYING;
        }
        break;
    case GAME_STATE_PLAYING:
        gameplayAction = gameplay_update(&game->gameplay, deltaTime_ms);
        if(gameplayAction == GAMEPLAY_ACTION_LEVEL_COMPLETED){
            statistics_recordWin(&game->stats, gameplay_getPlayTime_ms(&game->gameplay));
        }
        else if(gameplayAction == GAMEPLAY_ACTION_GAME_OVER){
            statistics_recordLoss(&game->stats);
        }

        if(gameplayAction == GAMEPLAY_ACTION_GAME_OVER || gameplayAction == GAMEPLAY_ACTION_LEVEL_COMPLETED){
            // menu konca gry pojawia sie na planszy, z komunikatem zaleznym od wyniku
            gameOver_open(&game->gameOver, gameplayAction == GAMEPLAY_ACTION_LEVEL_COMPLETED);
            game->state = GAME_STATE_GAME_OVER;
        }
        else if(gameplayAction == GAMEPLAY_ACTION_PAUSE){
            pauseMenu_open(&game->pauseMenu);
            game->state = GAME_STATE_PAUSED;
        }
        break;
    case GAME_STATE_PAUSED:
        pauseMenuAction = pauseMenu_update(&game->pauseMenu);
        switch(pauseMenuAction){
        case PAUSE_MENU_ACTION_RESUME:
            // plansza jest rysowana od nowa z zapisanego tla, wiec menu pauzy znika bez zmiany wygladu
            gameplay_requestRedraw(&game->gameplay);
            game->state = GAME_STATE_PLAYING;
            break;
        case PAUSE_MENU_ACTION_EXIT:
            // przerwana rozgrywka liczy sie do wszystkich rozgrywek, ale nie jako porazka
            statistics_recordAbandoned(&game->stats);
            gameplay_exit(&game->gameplay);
            game->state = GAME_STATE_MENU;
            break;
        case PAUSE_MENU_ACTION_REDRAW:
            gameplay_requestRedraw(&game->gameplay);
            break;
        case PAUSE_MENU_ACTION_NEW_ASSETS:
            // nowa fizyka i grafika kulki, kulka zostaje w miejscu
            gameplay_reloadSettings(&game->gameplay);
            // przyciski menu glownego maja ramki w starym stylu
            menu_onAssetsChanged(&game->menu);
            break;
        default:
            break;
        }
        break;
    case GAME_STATE_GAME_OVER:
        gameOverAction = gameOver_update(&game->gameOver);
        switch(gameOverAction){
        case GAME_OVER_ACTION_NEW_GAME:
            // gameplay_update rozpocznie nowa rozgrywke na wybranej mapie i w wybranym stylu
            gameplay_exit(&game->gameplay);
            game->state = GAME_STATE_PLAYING;
            break;
        case GAME_OVER_ACTION_MAIN_MENU:
            gameplay_exit(&game->gameplay);
            game->state = GAME_STATE_MENU;
            break;
        case GAME_OVER_ACTION_REDRAW:
            gameplay_requestRedraw(&game->gameplay);
            break;
        case GAME_OVER_ACTION_NEW_ASSETS:
            gameplay_reloadSettings(&game->gameplay);
            menu_onAssetsChanged(&game->menu);
            break;
        case GAME_OVER_ACTION_NEW_MAP:
            // plansza w tle pokazuje nowa mape z kulka na pozycji startowej
            gameplay_restart(&game->gameplay);
            break;
        default:
            break;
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
    case GAME_STATE_PAUSED:
        // najpierw (w razie potrzeby) plansza, potem menu pauzy na wierzchu
        gameplay_renderFrozen(&game->gameplay, &game->renderer);
        pauseMenu_render(&game->pauseMenu, &game->renderer);
        break;
    case GAME_STATE_GAME_OVER:
        gameplay_renderFrozen(&game->gameplay, &game->renderer);
        gameOver_render(&game->gameOver, &game->renderer);
        break;
    default:
        break;
    }
}