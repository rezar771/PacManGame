#include <stdio.h>
#include <stdint.h>
#include "../GLCD/GLCD.h"
#include "../timer/timer.h"
#include "game.h"
#include <stdlib.h>

uint8_t **grid = NULL;  // Initially set to NULL

void Game_Init(void) {
   
     if (grid != NULL) {
        FreeGrid();  // Free the previously allocated memory
    }
	// Allocate memory for the grid
    grid = (uint8_t **)malloc(GRID_HEIGHT * sizeof(uint8_t *));  // Allocate memory for rows
    for (int i = 0; i < GRID_HEIGHT; i++) {
        grid[i] = (uint8_t *)malloc(GRID_WIDTH * sizeof(uint8_t));  // Allocate memory for each row (columns)
    }

    // Initialize grid to 0 (empty)
    for ( i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            grid[i][j] = 0;
        }
    }

    // Now, call your initialization functions (draw background, walls, etc.)
    DrawBackground();
    DrawPauseButton('N');
    Walls();
}

// Free the dynamically allocated memory
void FreeGrid(void) {
    if (grid != NULL) {
        for (int i = 0; i < GRID_HEIGHT; i++) {
            free(grid[i]);  // Free each row
        }
        free(grid);  // Free the grid pointer
        grid = NULL;  // Set the pointer to NULL after freeing
    }
}

// Call this function in main to free memory when done
void Cleanup(void) {
    FreeGrid();  // Free the dynamically allocated memory
}
void DrawPauseButton(uint8_t option){
	//Case S: selezionato
	//Case N: non selezionato
	switch(option){
	case 'S':
		GUI_Text(149, 292, (uint8_t *) "PAUSE", White, Blue);
		break;
	case 'N':
		GUI_Text(149, 292, (uint8_t *) "PAUSE", White, Black);
	default:
		break;
	}
}

void DrawBackground(void) {
    LCD_Clear(Black);

    // Outer rectangle boundaries (4 boundary walls)
    // Top boundary
    LCD_DrawLine(0, 0, 240, 0, Blue);  // Top
	  LCD_DrawLine(0, 1, 240, 1, Blue);  // Top
	  LCD_DrawLine(0, 2, 240, 2, Blue);  // Top
	
    LCD_DrawLine(0, 320, 240, 320, Blue); // Bottom
  	LCD_DrawLine(0, 319, 240, 319, Blue); // Bottom
  	LCD_DrawLine(0, 318, 240, 318, Blue); // Bottom

    // Left boundary
    LCD_DrawLine(0, 0, 0, 320, Blue);  // Left
	  LCD_DrawLine(1, 0, 1, 280, Blue);  // Left
	  LCD_DrawLine(2, 0, 2, 280, Blue);  // Left
	
    LCD_DrawLine(240, 0, 240, 320, Blue);  // Right
	  LCD_DrawLine(239, 0, 239, 320, Blue);  // Right
	  LCD_DrawLine(238, 0, 238, 320, Blue);  // Right
}
void Walls(void) {
    // Horizontal walls
    LCD_DrawLine(7, 58, 49, 58, Blue);   // Top-left horizontal wall
    LCD_DrawLine(7, 59, 49, 59, Blue);
    LCD_DrawLine(7, 60, 49, 60, Blue);
    
    LCD_DrawLine(54, 58, 185, 58, Blue);  // Middle horizontal wall
    LCD_DrawLine(54, 59, 185, 59, Blue);
    LCD_DrawLine(54, 60, 185, 60, Blue);

    LCD_DrawLine(190, 58, 232, 58, Blue); // Top-right horizontal wall
    LCD_DrawLine(190, 59, 232, 59, Blue);
    LCD_DrawLine(190, 60, 232, 60, Blue);

    // Thick walls
    LCD_DrawLine(100, 65, 139, 65, Blue);
    LCD_DrawLine(100, 66, 139, 66, Blue);
    LCD_DrawLine(100, 67, 139, 67, Blue);

    LCD_DrawLine(137, 85, 146, 85, Blue);
    LCD_DrawLine(137, 86, 146, 86, Blue);
    LCD_DrawLine(137, 87, 146, 87, Blue);

    LCD_DrawLine(137, 150, 146, 150, Blue);
    LCD_DrawLine(137, 151, 146, 151, Blue);
    LCD_DrawLine(137, 152, 146, 152, Blue);

    LCD_DrawLine(100, 172, 139, 172, Blue);
    LCD_DrawLine(100, 173, 139, 173, Blue);
    LCD_DrawLine(100, 174, 139, 174, Blue);

    LCD_DrawLine(47, 179, 56, 179, Blue);
    LCD_DrawLine(47, 180, 56, 180, Blue);
    LCD_DrawLine(47, 181, 56, 181, Blue);

    LCD_DrawLine(93, 179, 146, 179, Blue);
    LCD_DrawLine(93, 180, 146, 180, Blue);
    LCD_DrawLine(93, 181, 146, 181, Blue);

    LCD_DrawLine(183, 177, 192, 177, Blue);
    LCD_DrawLine(183, 178, 192, 178, Blue);
    LCD_DrawLine(183, 179, 192, 179, Blue);

    LCD_DrawLine(7, 218, 55, 218, Blue);
    LCD_DrawLine(7, 219, 55, 219, Blue);
    LCD_DrawLine(7, 220, 55, 220, Blue);

    LCD_DrawLine(91, 218, 100, 218, Blue);
    LCD_DrawLine(91, 219, 100, 219, Blue);
    LCD_DrawLine(91, 220, 100, 220, Blue);

    LCD_DrawLine(139, 218, 232, 218, Blue);
    LCD_DrawLine(139, 219, 232, 219, Blue);
    LCD_DrawLine(139, 220, 232, 220, Blue);

    LCD_DrawLine(7, 225, 55, 225, Blue);
    LCD_DrawLine(7, 226, 55, 226, Blue);
    LCD_DrawLine(7, 227, 55, 227, Blue);

    LCD_DrawLine(146, 225, 232, 225, Blue);
    LCD_DrawLine(146, 226, 232, 226, Blue);
    LCD_DrawLine(146, 227, 232, 227, Blue);

    LCD_DrawLine(91, 249, 100, 249, Blue);
    LCD_DrawLine(91, 250, 100, 250, Blue);
    LCD_DrawLine(91, 251, 100, 251, Blue);

    LCD_DrawLine(139, 249, 148, 249, Blue);
    LCD_DrawLine(139, 250, 148, 250, Blue);
    LCD_DrawLine(139, 251, 148, 251, Blue);

    LCD_DrawLine(7, 280, 232, 280, Blue);
    LCD_DrawLine(7, 281, 232, 281, Blue);
    LCD_DrawLine(7, 282, 232, 282, Blue);

    // Vertical walls (with thick walls for portals)
    LCD_DrawLine(7, 61, 7, 159, Blue);  // Left vertical wall top segment
		LCD_DrawLine(8, 61, 8, 159, Blue);  // Left vertical wall top segment
		LCD_DrawLine(9, 61, 9, 159, Blue);  // Left vertical wall top segment
		
    LCD_DrawLine(7, 160, 7, 180, Cyan); // Left portal (thick cyan portal wall)
		LCD_DrawLine(8, 160, 8, 180, Cyan); // Left portal (thick cyan portal wall)

		
    LCD_DrawLine(7, 181, 7, 217, Blue); // Left vertical wall bottom segment
		LCD_DrawLine(8, 181, 8, 217, Blue); // Left vertical wall bottom segment
		LCD_DrawLine(9, 181, 9, 217, Blue); // Left vertical wall bottom segment

    LCD_DrawLine(232, 61, 232, 159, Blue);  // Right vertical wall top segment
		LCD_DrawLine(231, 61, 231, 159, Blue);  // Right vertical wall top segment
		LCD_DrawLine(230, 61, 230, 159, Blue);  // Right vertical wall top segment
		
    LCD_DrawLine(232, 160, 232, 180, Cyan); // Right portal (thick cyan portal wall)
		LCD_DrawLine(231, 160, 231, 180, Cyan); // Right portal (thick cyan portal wall)

		
    LCD_DrawLine(232, 181, 232, 217, Blue); // Right vertical wall bottom segment
		LCD_DrawLine(231, 181, 231, 217, Blue); // Right vertical wall bottom segment
		LCD_DrawLine(230, 181, 230, 217, Blue); // Right vertical wall bottom segment

    LCD_DrawLine(7, 228, 7, 279, Blue);
    LCD_DrawLine(8, 228, 8, 279, Blue);
    LCD_DrawLine(9, 228, 9, 279, Blue);

    LCD_DrawLine(47, 61, 47, 178, Blue);
    LCD_DrawLine(48, 61, 48, 178, Blue);
    LCD_DrawLine(49, 61, 49, 178, Blue);

    LCD_DrawLine(54, 61, 54, 178, Blue);
    LCD_DrawLine(55, 61, 55, 178, Blue);
    LCD_DrawLine(56, 61, 56, 178, Blue);

    LCD_DrawLine(53, 221, 53, 224, Blue);
    LCD_DrawLine(54, 221, 54, 224, Blue);
    LCD_DrawLine(55, 221, 55, 224, Blue);

    LCD_DrawLine(93, 61, 93, 178, Blue);
    LCD_DrawLine(94, 61, 94, 178, Blue);
    LCD_DrawLine(95, 61, 95, 178, Blue);

    LCD_DrawLine(100, 68, 100, 171, Blue);
    LCD_DrawLine(101, 68, 101, 171, Blue);
    LCD_DrawLine(102, 68, 102, 171, Blue);

    LCD_DrawLine(137, 153, 137, 171, Blue);
    LCD_DrawLine(138, 153, 138, 171, Blue);
    LCD_DrawLine(139, 153, 139, 171, Blue);

    LCD_DrawLine(137, 68, 137, 84, Blue);
    LCD_DrawLine(138, 68, 138, 84, Blue);
    LCD_DrawLine(139, 68, 139, 84, Blue);

    LCD_DrawLine(144, 61, 144, 84, Blue);
    LCD_DrawLine(145, 61, 145, 84, Blue);
    LCD_DrawLine(146, 61, 146, 84, Blue);

    LCD_DrawLine(144, 153, 144, 178, Blue);
    LCD_DrawLine(145, 153, 145, 178, Blue);
    LCD_DrawLine(146, 153, 146, 178, Blue);

    LCD_DrawLine(139, 96, 139, 141, 0xFFDF); // Ghost box white door
    LCD_DrawLine(140, 96, 140, 141, 0xFFDF);
    LCD_DrawLine(141, 96, 141, 141, 0xFFDF);
    LCD_DrawLine(142, 96, 142, 141, 0xFFDF);
    LCD_DrawLine(143, 96, 143, 141, 0xFFDF);

    LCD_DrawLine(183, 61, 183, 176, Blue);
    LCD_DrawLine(184, 61, 184, 176, Blue);
    LCD_DrawLine(185, 61, 185, 176, Blue);

    LCD_DrawLine(190, 61, 190, 176, Blue);
    LCD_DrawLine(191, 61, 191, 176, Blue);
    LCD_DrawLine(192, 61, 192, 176, Blue);

    LCD_DrawLine(91, 221, 91, 248, Blue);
    LCD_DrawLine(92, 221, 92, 248, Blue);
    LCD_DrawLine(93, 221, 93, 248, Blue);

    LCD_DrawLine(98, 221, 98, 248, Blue);
    LCD_DrawLine(99, 221, 99, 248, Blue);
    LCD_DrawLine(100, 221, 100, 248, Blue);

    LCD_DrawLine(139, 221, 139, 248, Blue);
    LCD_DrawLine(140, 221, 140, 248, Blue);
    LCD_DrawLine(141, 221, 141, 248, Blue);

    LCD_DrawLine(146, 225, 146, 248, Blue);
    LCD_DrawLine(147, 225, 147, 248, Blue);
    LCD_DrawLine(148, 225, 148, 248, Blue);

    LCD_DrawLine(230, 228, 230, 279, Blue);
    LCD_DrawLine(231, 228, 231, 279, Blue);
    LCD_DrawLine(232, 228, 232, 279, Blue);
}



void markWallsInGrid() {
    // Declare the loop variables outside the loops
    int i;

    // Start by marking the outer boundary (top, bottom, left, right) walls
    for (i = 0; i < GRID_WIDTH; i++) {
        grid[58][i] = 1;   // Top boundary
        grid[110][i] = 1;  // Bottom boundary (corrected from 218 to 110)
    }

    for (i = 58; i <= 110; i++) {  // Corrected bottom boundary range
        grid[i][7] = 1;    // Left boundary
        grid[i][111] = 1;  // Right boundary (corrected from 232 to 111)
    }

    // Now mark the internal walls (thick walls) based on your existing `Walls` function

    // Example thick walls:
    // Horizontal thick walls
    for (i = 7; i <= 49; i++) {
        grid[58][i] = 1;  // Top-left wall
        grid[59][i] = 1;
        grid[60][i] = 1;
    }

    // Middle horizontal wall
    for (i = 54; i <= 185; i++) {
        grid[58][i] = 1;
        grid[59][i] = 1;
        grid[60][i] = 1;
    }

    // More internal walls (just an example, extend based on your existing wall coordinates)
    grid[100][65] = 1; grid[100][66] = 1; grid[100][67] = 1;  // Thick vertical walls at (100, 65)
    // Continue marking all wall coordinates as needed
}
