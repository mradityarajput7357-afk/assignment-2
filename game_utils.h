#ifndef GAME_UTILS_H
#define GAME_UTILS_H

#include <stdbool.h>

// --- CONSTANTS ---
#define MAX_OBSTACLES 10
#define MAX_PROJECTILES 5
#define GAME_HEIGHT 20
#define GAME_WIDTH 2 // 2 lanes: 0 and 1

// --- ENUMS ---
typedef enum {
  SOUND_SHOOT,
  SOUND_HIT,
  SOUND_GAME_OVER,
  SOUND_LEVEL_UP,
  SOUND_MENU_SELECT
} SoundType;

// --- STRUCTS ---
typedef struct {
  int x; // Lane (0 or 1)
  int y; // Vertical position (0 to GAME_HEIGHT)
  bool active;
  char symbol; // Visual representation
} Obstacle;

typedef struct {
  int x; // Lane (0 or 1)
  int y; // Vertical position
  bool active;
} Projectile;

// --- SHARED DATA ---
extern int g_high_score;

// --- FUNCTION PROTOTYPES ---
// File Handling
void load_high_score();
void save_high_score(int current_score);

// Sound
void play_sound(SoundType type);

// Menu
void show_start_menu();
bool show_game_over_menu(int score); // Returns true to restart, false to exit

#endif // GAME_UTILS_H
