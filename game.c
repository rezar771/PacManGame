#include "game.h"
#include "GLCD.h" 
#include <stdlib.h> // For random number generation
#include <stdio.h> /*for sprintf*/
#include "../RIT/RIT.h"

int maze[MAP_WIDTH][MAP_HEIGHT];

int score = 0;
int lives = 1;
int pacManX = PACMAN_START_X;
int pacManY = PACMAN_START_Y;
int numPlacedPills = 240;
int numPlacedPowerPills = 6;
int collectedPills = 0;

volatile int pacManDirection = LEFT;

void setWall(int xStart, int xEnd, int yStart, int yEnd) {
	int x;
	int y;
	for (x = xStart; x < xEnd; x++) {
		for (y = yStart; y < yEnd; y++) {
				maze[x][y] = WALL;  // Example internal wall block
		}
	}
}

void setMazeBoundaries() {
	int x, y;
	// set horizontal boundaries
	for (x = 0; x < MAP_WIDTH; x++) {
		maze[x][0] = WALL;
		maze[x][MAP_HEIGHT - 1] = WALL;
	}
	// set vertical boundaries
	for (y = 0; y < MAP_HEIGHT; y++) {
		maze[0][y] = WALL;
		maze[MAP_WIDTH - 1][y] = WALL;
	}
}

void createPortals() {
	int y;
    for (y = MAP_HEIGHT / 2 - 5; y < MAP_HEIGHT / 2 + 5; y++) {
        maze[0][y] = EMPTY;  // Left portal
        maze[MAP_WIDTH - 1][y] = EMPTY;  // Right portal
    }
}

void setGhostBox(int x1, int x2, int y1, int y2) { //31, 50, 36, 49
	int x, y;
//    for (x = x1; x < x2; x++) {
//        for (y = y1; y < y2; y++) {
//            maze[x][y] = WALL;
//        }
//    }
	setWall(x1, x1 + 2, y1, y2);
	setWall(x2 - 2, x2, y1, y2);
	setWall(x1, x2, y1, y1 + 2);
	setWall(x1, x2, y2 - 2, y2);
}

void setInternalWalls() {
	// Array of wall coordinates for cleaner initialization
    const struct WallSection {
        int x1, x2, y1, y2;
    } walls[] = {
        {7, 24, 10, 12}, {57, 74, 10, 12},
		{7, 9, 10, 18}, {72, 74, 10, 18},
		{1, 15, 25, 27}, {66, 84, 25, 27},
		{27, 54, 25, 27},
		
		{7, 24, 74, 76}, {57, 74, 74, 76},
		{7, 9, 68, 76}, {72, 74, 68, 76},
		{1, 15, 59, 61}, {66, 84, 59, 61},
		{27, 54, 59, 61},

		{39, 41, 1, 14},
		{39, 41, 72, 85},
		//{20, 22, 36, 49}, {59, 61, 36, 49}
		//{39, 41, 60, 83}
        /*{18, 20, 19, 32}, {60, 62, 19, 32},
        {1, 20, 39, 41}, {60, 79, 39, 41},
        {1, 20, 51, 53}, {60, 79, 51, 53},
        {39, 41, 39, 53},
        {28, 52, 64, 66},
        {39, 41, 75, 84},
        {1, 20, 75, 77}, {60, 79, 75, 77}*/
    };
    
	int i;
    for (i = 0; i < sizeof(walls) / sizeof(walls[0]); i++) {
        setWall(walls[i].x1, walls[i].x2, walls[i].y1, walls[i].y2);
    }
}

void initializeMaze() {
	// Clear maze
	int x = 0;
	int y = 0;
	for (x = 0; x < MAP_WIDTH; x++) {
		for (y = 0; y < MAP_HEIGHT; y++) {
			maze[x][y] = EMPTY;
		}
	}
	
	setMazeBoundaries();
	createPortals();
//	setGhostBox(30, 50, 10, 28);
	setGhostBox(30, 51, 36, 49);
	setInternalWalls();
	
	placePills(numPlacedPills, 2);         // Place standard pills
	placePowerPills(numPlacedPowerPills, 2);
}

void drawCell(int x, int y, int mapX, int mapY) {
    uint16_t color;
    switch (maze[mapX][mapY]) {
        case WALL:
            color = WALL_COLOR;
            break;
        case PORTAL:
            color = PORTAL_COLOR;
            break;
        case PILL:
            color = PILL_COLOR;
            break;
        case POWER_PILL:
            color = POWER_PILL_COLOR;
            break;
        default:
            return;
    }
    LCD_SetPoint(x, y, color);
}

void drawPacMan(int x, int y, int color) {
	int i, j;
    for (i = x * 3; i < x * 3 + 15; i++) {
        for (j = y * 3; j < y * 3 + 15; j++) {
            if (i < LARGE_MAP_WIDTH && j < LARGE_MAP_HEIGHT) {
                LCD_SetPoint(i, j, color);
            }
        }
    }
}

void drawSquare(int startX, int endX, int startY, int endY, int color) {
	int i, j;
	for (i = startX; i < endX; i++){
			for (j = startY; j < endY; j++){
				LCD_SetPoint(i, j, color);
			}
	}
}

int isValidPosition(int x, int y) {
    return x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT;
}

int checkCollision(int newX, int newY) {
	int i, j;
    for (i = newX; i < newX + 5; i++) {
        for (j = newY; j < newY + 5; j++) {
            if (maze[i][j] == WALL) return 1;
        }
    }
    return 0;
}

void collectPills(int x, int y) {
	int i, j;
    for (i = x; i < x + 5; i++) {
        for (j = y; j < y + 5; j++) {
            if (maze[i][j] == PILL) {
                score += 10;
                maze[i][j] = EMPTY;
				collectedPills += 1;
            } else if (maze[i][j] == POWER_PILL) {
                score += 50;
                maze[i][j] = EMPTY;
				collectedPills += 1;
            }
        }
    }
}

void handleTeleport(int* newX, int newY) {
    if (*newX == 0 && maze[*newX][newY] != WALL) {
        *newX = MAP_WIDTH - 1;
    } else if (*newX == MAP_WIDTH - 1 && maze[*newX][newY] != WALL) {
        *newX = 0;
    }
}

int isFarEnough(int x, int y, int minDistance) {
	// Check surrounding area to ensure minimum distance from other pills and walls
	int dx, dy;
	for (dx = -minDistance; dx <= minDistance; dx++) {
		for (dy = -minDistance; dy <= minDistance; dy++) {
			int nx = x + dx;
			int ny = y + dy;

			// Ensure the coordinates are within bounds
			if (nx >= 0 && nx < MAP_WIDTH && ny >= 0 && ny < MAP_HEIGHT) {
				// Check if it's too close to a wall or another pill
				if (maze[nx][ny] == WALL || maze[nx][ny] == PILL || maze[nx][ny] == POWER_PILL || maze[nx][ny] == PORTAL) {
						return 0;  // Not far enough
				}
			}
		}
	}
	return 1;  // Far enough
}

void placePills(int numPills, int minDistance) {
	int placedPills = 0;
	while (placedPills < numPills) {
		int x = rand() % MAP_WIDTH;
		int y = rand() % MAP_HEIGHT;

		// Check if the spot is empty and far enough from other pills and walls
		if (maze[x][y] == EMPTY && isFarEnough(x, y, minDistance)) {
			if (x >= 30 && x <= 51 && y >= 36 && y <= 49) {
				continue;
			}
			maze[x][y] = PILL;  // Place standard pill
			placedPills++;
		}
	}
}

void placePowerPills(int numPowerPills, int minDistance) {
	int placedPowerPills = 0;
	while (placedPowerPills < numPowerPills) {
		int x = rand() % MAP_WIDTH;
		int y = rand() % MAP_HEIGHT;

		// Check if the spot is empty and far enough from other pills and walls
		if (maze[x][y] == EMPTY && isFarEnough(x, y, minDistance)) {
			if (x >= 30 && x <= 51 && y >= 36 && y <= 49) {
				continue;
			}
			maze[x][y] = POWER_PILL;  // Place power pill
			placedPowerPills++;
		}
	}
}

void drawMaze() {
    // Draw the static elements of the maze (walls, pills, portals, etc.)
	int x, y;
	for (x = 0; x < LARGE_MAP_WIDTH; x++) {
		for (y = 0; y < LARGE_MAP_HEIGHT; y++) {
			// Calculate corresponding indices in the 80x85 array
			int mapX = x / 3;  // Scale down to the 80x85 array size
			int mapY = y / 3;  // Scale down to the 80x85 array size

			// Map each 80x85 array element to a 3x3 block
			drawCell(x, y, mapX, mapY);
		}
	}
	GUI_Text(120, 300, (uint8_t *) "Time: 60", Blue, White);
}

void movePacMan(int pacManDirection) {
    int newX = pacManX;
    int newY = pacManY;

    // Determine the new position based on pacManDirection
    switch (pacManDirection) {
        case UP:
            newY--;
            break;
        case DOWN:
            newY++;
            break;
        case LEFT:
            newX--;
            break;
        case RIGHT:
            newX++;
            break;
    }

    // Ensure the new position is within the maze boundaries
	
	if (!isValidPosition(newX, newY) || checkCollision(newX, newY)) {
        return;
    }
	
	// Clear old position
	drawPacMan(pacManX, pacManY, Black);
    if (maze[pacManX][pacManY] != WALL) {
        maze[pacManX][pacManY] = EMPTY;
    }
	
	// Collect pills
	collectPills(newX, newY);
	if (collectedPills == numPlacedPills + numPlacedPowerPills) {
		disable_RIT();
		disable_timer(0);
		disable_timer(1);
		GUI_Text(85, 130, (uint8_t *) "VICTORY", Green, White);
	}
	lives = (score / 1000) + 1;
	
	// Handle teleport
    handleTeleport(&newX, newY);
	
	// Update position
	pacManX = newX;
    pacManY = newY;
    maze[pacManX][pacManY] = PACMAN;
    
    // Draw at new position
    drawPacMan(pacManX, pacManY, PACMAN_COLOR);
	
	
}