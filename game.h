#ifndef GAME_H
#define GAME_H

#define MAP_WIDTH 80
#define MAP_HEIGHT 85

#define LARGE_MAP_WIDTH (MAP_WIDTH * 3)
#define LARGE_MAP_HEIGHT (MAP_HEIGHT * 3)

#define EMPTY 0
#define WALL 1
#define PORTAL 2
#define PILL 3
#define POWER_PILL 4
#define PACMAN 5

#define WALL_COLOR 0x001F       // Blue
#define PILL_COLOR 0xF7DE     // Grey (for pills)
#define POWER_PILL_COLOR 0xF800 // Red
#define PORTAL_COLOR 0x00FFFF   // Cyan
#define PACMAN_COLOR 0xFFE0   // Yellow (for Pac-Man)

#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

#define PACMAN_START_X 37
#define PACMAN_START_Y 65

void setWall(int xStart, int xEnd, int yStart, int yEnd);
void setMazeBoundaries(void);
void createPortals(void);
void setGhostBox(int x1, int x2, int y1, int y2);
void setInternalWalls(void);
void initializeMaze(void);         // Initialize maze with walls, portals, and pills
void drawCell(int x, int y, int mapX, int mapY);
void drawPacMan(int x, int y, int color);
void drawSquare(int startX, int endX, int startY, int endY, int color);
int isValidPosition(int x, int y);
int checkCollision(int newX, int newY);
void collectPills(int x, int y);
void handleTeleport(int* newX, int newY);
void drawMaze(void);               // Draw the maze and its contents on the screen
void placePills(int numPills, int minDistance);     // Place standard pills in available spaces
void placePowerPills(int numPowerPills, int minDistance); // Place power pills in random empty spaces
int isFarEnough(int x, int y, int minDistance);
void movePacMan(int pacManDirection);

extern int maze[MAP_WIDTH][MAP_HEIGHT]; // The maze array
extern int score;  // Player's current score
extern int lives;  // Player's remaining lives
extern int pacManX, pacManY;             // Pac-Man's position in the maze

#endif