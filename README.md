# Pac-Man Clone for LPC17xx

This project is a Pac-Man game implementation for the LPC17xx microcontroller (e.g., LPC1768). It is designed to run on a development board equipped with a GLCD display and joystick/button controls (such as the LandTiger board).

## Features

*   **Classic Gameplay**: Navigate Pac-Man through a maze, collecting pills and avoiding obstacles.
*   **Maze Generation**: Custom maze layout with walls, boundaries, and internal structures.
*   **Scoring System**:
    *   Standard Pills: 10 points
    *   Power Pills: 50 points
*   **Collision Detection**: Prevents movement through walls and boundaries.
*   **Teleportation**: Warp tunnels allow travel between the left and right edges of the map.
*   **Victory Condition**: The game is won when all pills (standard and power) are collected.
*   **Display**: Graphics rendered on a GLCD screen.
*   **Controls**: Joystick support for UP, DOWN, LEFT, RIGHT movement.

## Hardware Requirements

*   **Microcontroller**: LPC17xx series (ARM Cortex-M3), e.g., NXP LPC1768.
*   **Display**: GLCD (Graphic LCD) module.
*   **Input**: Joystick and/or buttons.

## Software Requirements

*   **IDE**: Keil MDK (Microcontroller Development Kit) uVision.
*   **Drivers**: CMSIS and peripheral drivers (GLCD, RIT, Timer, Joystick, etc.) included in the project.

## Project Structure

*   **`sample.uvprojx`**: Keil uVision project file. Open this to build the project.
*   **`game.c` / `game.h`**: Core game logic, including:
    *   Maze initialization and rendering (`initializeMaze`, `drawMaze`).
    *   Pac-Man movement and collision logic (`movePacMan`, `checkCollision`).
    *   Pill placement and collection (`placePills`, `collectPills`).
*   **`Source/`**: Contains hardware drivers and the main application entry point.
    *   `sample.c`: Main entry point. Initializes hardware (LCD, Joystick, RIT, Timers) and starts the game loop.
    *   `GLCD/`: Drivers for the Graphic LCD.
    *   `joystick/`: Drivers for joystick input.
    *   `RIT/`: Repetitive Interrupt Timer configuration.
    *   `timer/`: Hardware timer configuration.
    *   `button_EXINT/`: External interrupt handling for buttons.

## How to Run

1.  **Open Project**: Launch Keil uVision and open `sample.uvprojx` located in the root directory.
2.  **Build**: Compile and link the project (Project -> Build Target).
3.  **Flash**: Download the compiled binary to the LPC17xx board.
4.  **Play**: Use the joystick to control Pac-Man. The game starts immediately after initialization.

## Credits

*   Base structure based on GLCD application template.
*   Modified by: Paolo Bernardi (v2.0).
