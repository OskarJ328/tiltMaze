#include "statistics.h"
#include "stm32l4xx_hal.h"

void statistics_init(statistics_t *stats){
    stats->gamesPlayed = 0;
    stats->wins = 0;
    stats->losses = 0;

    stats->hasWin = false;
    stats->shortestWin_ms = 0;
    stats->longestWin_ms = 0;
}

void statistics_recordWin(statistics_t *stats, uint32_t playTime_ms){
    stats->gamesPlayed++;
    stats->wins++;

    if(!stats->hasWin){
        stats->shortestWin_ms = playTime_ms;
        stats->longestWin_ms = playTime_ms;
        stats->hasWin = true;
        return;
    }
    if(playTime_ms < stats->shortestWin_ms){
        stats->shortestWin_ms = playTime_ms;
    }
    if(playTime_ms > stats->longestWin_ms){
        stats->longestWin_ms = playTime_ms;
    }
}

void statistics_recordLoss(statistics_t *stats){
    stats->gamesPlayed++;
    stats->losses++;
}

// rozgrywka przerwana w menu pauzy - liczona do wszystkich rozgrywek, ale nie jako porazka
void statistics_recordAbandoned(statistics_t *stats){
    stats->gamesPlayed++;
}

uint32_t statistics_getUptime_s(void){
    return HAL_GetTick() / 1000;
}
