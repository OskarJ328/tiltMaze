#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
Statystyki gry liczone od wlaczenia konsoli (przechowywane tylko w RAM).
- gamesPlayed  - wszystkie rozgrywki: wygrane, przegrane oraz przerwane opcja Exit w menu pauzy
- wins, losses - rozgrywki zakonczone wygrana / porazka
- shortestWin_ms, longestWin_ms - czasy liczone tylko z wygranych (bez czasu spedzonego w pauzie)
*/
typedef struct{
    uint32_t gamesPlayed;
    uint32_t wins;
    uint32_t losses;

    bool hasWin;
    uint32_t shortestWin_ms;
    uint32_t longestWin_ms;
}statistics_t;

void statistics_init(statistics_t *stats);

void statistics_recordWin(statistics_t *stats, uint32_t playTime_ms);
void statistics_recordLoss(statistics_t *stats);
void statistics_recordAbandoned(statistics_t *stats);

// czas dzialania konsoli od wlaczenia (licznik HAL_GetTick, przepelnia sie po ok. 49 dniach)
uint32_t statistics_getUptime_s(void);
