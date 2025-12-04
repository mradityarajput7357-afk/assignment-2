<<<<<<< HEAD
# Game Improvement Project

## Overview
This project is a simple C-based console game where the player dodges falling obstacles. It has been enhanced with two key features: **Player Lives** and **High Score Storage**.

## Analysis of Original Game
- **Game Flow**: The game runs in a `while(!g_game_over)` loop, handling input, updating logic, and rendering each frame.
- **Input Handling**: Uses `conio.h` functions `kbhit()` and `getch()` for non-blocking input.
- **State Management**: Tracks player position, obstacle position, score, and game over state using global variables.
- **Collision Point**: Collision is detected when the obstacle reaches the player's line (row 19) and is in the same lane.

## Modifications Implemented

### 1. Player Lives (Simple Feature)
- **Logic**: A global variable `g_player_lives` is initialized to 3.
- **Collision Update**: Instead of ending the game immediately upon collision, `g_player_lives` is decremented. The game only ends when lives reach 0.
- **Feedback**: The player gets a visual "OUCH!" message and the obstacle is reset to give them a chance to recover.

### 2. High Score Storage (High-Level Feature)
- **Modular Structure**: High score logic is separated into `game_utils.h` and `game_utils.c`.
- **Persistence**: 
    - `load_high_score()`: Reads the previous high score from `highscores.txt` at startup.
    - `save_high_score()`: Writes the new high score to `highscores.txt` if the current score is higher.
- **File I/O**: Uses standard C `fopen`, `fscanf`, and `fprintf` for file operations.

## How to Compile and Run
1.  Ensure you have a C compiler (like GCC).
2.  Compile the source files:
    ```bash
    gcc main.c game_utils.c -o game
    ```
3.  Run the executable:
    ```bash
    .\game.exe
    ```
=======
# assignment-2
>>>>>>> 2da7fa197eaa099e98fe8a42056df5e4bcf67f0f
