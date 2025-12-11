#ifndef __GAME_H
#define __GAME_H

#include <stdint.h>
#include <stdint.h> 

#define GRID_WIDTH 112   // Number of columns in the grid
#define GRID_HEIGHT 111  // Number of rows in the grid


// Declare grid in game.h as external


/*	User function	protoypes --------------------------------------------------*/



void Game_Init(void);
void DrawBackground(void);

void DrawPlayButton(uint8_t option);
void DrawPauseButton(uint8_t option);
void Walls(void);

void markWallsInGrid(void);
void FreeGrid(void);
void Cleanup(void);

extern uint8_t **grid;
#endif 
/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
