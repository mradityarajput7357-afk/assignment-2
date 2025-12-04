#include "game_utils.h"
#include <conio.h> // For kbhit() and getch()
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>    // For srand(time(NULL))
#include <windows.h> // For Sleep()


// --- GLOBAL VARIABLES ---
int g_player_score = 0;
int g_player_lives = 3;
bool g_game_over = false;
int g_player_position = 0; // 0 = Left, 1 = Right
int g_difficulty_level = 1;

// Arrays for obstacles and projectiles
Obstacle g_obstacles[MAX_OBSTACLES];
Projectile g_projectiles[MAX_PROJECTILES];

// --- FUNCTION PROTOTYPES ---
void initialize_game();
void draw_game_state();
void handle_input();
void update_game_logic();
void check_collision();
void spawn_obstacle();
void spawn_projectile();

// --- MAIN FUNCTION ---
int main() {
  // Seed random number generator
  srand((unsigned int)time(NULL));

  // Load high score once at startup
  load_high_score();

  bool play_again = true;

  while (play_again) {
    // Show Start Menu
    show_start_menu();

    // Initialize game state
    initialize_game();

    // Game Loop
    while (!g_game_over) {
      // 1. Clear screen (Double buffering would be better, but system("cls") is
      // simple) To reduce flicker, we could use specific cursor movement, but
      // sticking to simple method for now. A common trick to reduce flicker in
      // simple C console games is to build the string buffer first. For now,
      // we'll stick to cls but maybe optimize if needed.

      // 2. Draw everything
      draw_game_state();

      // 3. Handle input
      handle_input();

      // 4. Update logic
      update_game_logic();

      // 5. Check collisions
      check_collision();

      // 6. Delay based on difficulty (Speed increases as difficulty goes up)
      // Base speed 100ms, subtract 5ms per level, min 20ms
      int sleep_time = 100 - (g_difficulty_level * 5);
      if (sleep_time < 20)
        sleep_time = 20;
      Sleep(sleep_time);
    }

    // Game Over Logic
    play_sound(SOUND_GAME_OVER);
    save_high_score(g_player_score);

    // Show Game Over Menu and ask to restart
    play_again = show_game_over_menu(g_player_score);
  }

  return 0;
}

// --- INITIALIZATION ---
void initialize_game() {
  g_player_score = 0;
  g_player_lives = 3;
  g_game_over = false;
  g_player_position = 0;
  g_difficulty_level = 1;

  // Initialize Obstacles
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    g_obstacles[i].active = false;
  }

  // Initialize Projectiles
  for (int i = 0; i < MAX_PROJECTILES; i++) {
    g_projectiles[i].active = false;
  }
}

// --- DRAWING ---
void draw_game_state() {
  // Move cursor to top-left to avoid flickering from cls if possible,
  // but standard cls is safer for cross-environment compatibility in this
  // context.
  system("cls");

  printf("SCORE: %d | LIVES: %d | LEVEL: %d | HIGH SCORE: %d\n", g_player_score,
         g_player_lives, g_difficulty_level, g_high_score);
  printf("----------------------------------\n");

  // We need to draw the game board line by line (0 to GAME_HEIGHT-1)
  for (int y = 0; y < GAME_HEIGHT; y++) {
    char left_lane_char = ' ';
    char right_lane_char = ' ';

    // Check for obstacles
    for (int i = 0; i < MAX_OBSTACLES; i++) {
      if (g_obstacles[i].active && g_obstacles[i].y == y) {
        if (g_obstacles[i].x == 0)
          left_lane_char = g_obstacles[i].symbol;
        else
          right_lane_char = g_obstacles[i].symbol;
      }
    }

    // Check for projectiles (override obstacles for visual clarity if they
    // overlap)
    for (int i = 0; i < MAX_PROJECTILES; i++) {
      if (g_projectiles[i].active && g_projectiles[i].y == y) {
        if (g_projectiles[i].x == 0)
          left_lane_char = '|';
        else
          right_lane_char = '|';
      }
    }

    // Check for Player (at bottom line)
    if (y == GAME_HEIGHT - 1) {
      if (g_player_position == 0)
        left_lane_char = 'P';
      else
        right_lane_char = 'P';
    }

    // Draw the line
    // Format:  [ L ]   |   [ R ]
    printf("   [%c]   |   [%c]   \n", left_lane_char, right_lane_char);
  }

  printf("----------------------------------\n");
  printf("Controls: 'A' (Left), 'D' (Right), 'SPACE' (Shoot)\n");
}

// --- INPUT ---
void handle_input() {
  if (kbhit()) {
    char ch = getch();
    if (ch == 'a' || ch == 'A')
      g_player_position = 0;
    if (ch == 'd' || ch == 'D')
      g_player_position = 1;
    if (ch == ' ')
      spawn_projectile();
  }
}

// --- GAME LOGIC ---
void update_game_logic() {
  // 1. Move Projectiles (Upwards)
  for (int i = 0; i < MAX_PROJECTILES; i++) {
    if (g_projectiles[i].active) {
      g_projectiles[i].y--;
      if (g_projectiles[i].y < 0) {
        g_projectiles[i].active = false;
      }
    }
  }

  // 2. Move Obstacles (Downwards)
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (g_obstacles[i].active) {
      g_obstacles[i].y++;
      if (g_obstacles[i].y >= GAME_HEIGHT) {
        // Obstacle passed player
        g_obstacles[i].active = false;
        g_player_score++;

        // Increase difficulty every 10 points
        if (g_player_score % 10 == 0) {
          g_difficulty_level++;
          play_sound(SOUND_LEVEL_UP);
        }
      }
    }
  }

  // 3. Spawn new obstacles
  // Chance to spawn depends on difficulty.
  // Base chance 10%, +2% per level. Cap at 30%.
  int spawn_chance = 10 + (g_difficulty_level * 2);
  if (spawn_chance > 30)
    spawn_chance = 30;

  if (rand() % 100 < spawn_chance) {
    spawn_obstacle();
  }
}

void spawn_obstacle() {
  // Find inactive obstacle slot
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!g_obstacles[i].active) {
      g_obstacles[i].active = true;
      g_obstacles[i].y = 0;
      g_obstacles[i].x = rand() % 2;
      g_obstacles[i].symbol = 'X'; // Could vary this later
      break;
    }
  }
}

void spawn_projectile() {
  play_sound(SOUND_SHOOT);
  // Find inactive projectile slot
  for (int i = 0; i < MAX_PROJECTILES; i++) {
    if (!g_projectiles[i].active) {
      g_projectiles[i].active = true;
      g_projectiles[i].y = GAME_HEIGHT - 2; // Start just above player
      g_projectiles[i].x = g_player_position;
      break;
    }
  }
}

// --- COLLISION ---
void check_collision() {
  // 1. Projectile vs Obstacle
  for (int p = 0; p < MAX_PROJECTILES; p++) {
    if (!g_projectiles[p].active)
      continue;

    for (int o = 0; o < MAX_OBSTACLES; o++) {
      if (!g_obstacles[o].active)
        continue;

      // Check if they are in same lane and same Y (or crossed each other)
      if (g_projectiles[p].x == g_obstacles[o].x &&
          abs(g_projectiles[p].y - g_obstacles[o].y) <= 1) {

        // Collision!
        g_projectiles[p].active = false;
        g_obstacles[o].active = false;
        g_player_score += 2;   // Bonus points for shooting
        play_sound(SOUND_HIT); // Or a specific explosion sound
      }
    }
  }

  // 2. Player vs Obstacle
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (g_obstacles[i].active) {
      // Player is at GAME_HEIGHT - 1
      if (g_obstacles[i].y == GAME_HEIGHT - 1 &&
          g_obstacles[i].x == g_player_position) {
        // Hit!
        g_player_lives--;
        g_obstacles[i].active = false; // Remove obstacle
        play_sound(SOUND_HIT);

        if (g_player_lives <= 0) {
          g_game_over = true;
        } else {
          // Brief pause
          printf("\a");
          Sleep(500);
        }
      }
    }
  }
}

// --- MENUS ---
// These could be in game_utils.c, but they use printf/scanf which is fine here
// too. Or we can move them to game_utils.c if we want to keep main clean. For
// now, implementing them here as per prototype in header but defined here?
// Wait, prototypes are in header, so I should implement them.
// If I implement them in main.c, I don't need to export them in header unless
// other files call them. But the header says "Menu", implying they are utility
// functions. Let's implement them in main.c for simplicity since they control
// flow.

void show_start_menu() {
  system("cls");
  printf("==================================\n");
  printf("       SUPER CONSOLE RACER        \n");
  printf("==================================\n");
  printf("\n");
  printf("1. Start Game\n");
  printf("2. Instructions\n");
  printf("3. Exit\n");
  printf("\n");
  printf("Select an option: ");

  char choice = getch();
  play_sound(SOUND_MENU_SELECT);

  if (choice == '2') {
    system("cls");
    printf("--- INSTRUCTIONS ---\n");
    printf("Avoid obstacles [X] by moving Left (A) or Right (D).\n");
    printf("Shoot obstacles with SPACEBAR for bonus points.\n");
    printf("Difficulty increases as you score higher.\n");
    printf("\nPress any key to return...");
    getch();
    show_start_menu(); // Recursive call to show menu again
  } else if (choice == '3') {
    exit(0);
  }
  // If '1' or anything else, start game
}

bool show_game_over_menu(int score) {
  system("cls");
  printf("\n\n--- GAME OVER ---\n");
  printf("Final Score: %d\n", score);
  printf("High Score: %d\n", g_high_score);
  printf("\n");
  printf("Press 'R' to Restart\n");
  printf("Press 'Q' to Quit\n");

  while (true) {
    char ch = getch();
    if (ch == 'r' || ch == 'R') {
      play_sound(SOUND_MENU_SELECT);
      return true;
    }
    if (ch == 'q' || ch == 'Q') {
      return false;
    }
  }
}
