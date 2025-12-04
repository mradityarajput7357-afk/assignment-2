#include "game_utils.h"
#include <stdio.h>
#include <windows.h> // For Beep()

// Define the global variable declared in the header
int g_high_score = 0;
const char *HIGH_SCORE_FILE = "highscores.txt"; // Define file name constant

void load_high_score() {
  FILE *file = fopen(HIGH_SCORE_FILE, "r");

  if (file == NULL) {
    // File does not exist (first run), high score is 0
    g_high_score = 0;
    return;
  }

  // Read the integer score from the file
  if (fscanf(file, "%d", &g_high_score) != 1) {
    // Handle read error or empty file
    g_high_score = 0;
  }

  fclose(file);
}

/*
 * Saves the current score if it is a new high score.
 */
void save_high_score(int current_score) {
  if (current_score > g_high_score) {
    g_high_score = current_score;

    // Open the file in 'w' (write) mode to overwrite the old score
    FILE *file = fopen(HIGH_SCORE_FILE, "w");

    if (file == NULL) {
      printf("\nError: Could not save high score file.\n");
      return;
    }

    // Write the new high score followed by a newline
    fprintf(file, "%d\n", g_high_score);
    fclose(file);
  }
}

/*
 * Plays a sound effect based on the type.
 * Uses Windows API Beep(frequency, duration).
 */
void play_sound(SoundType type) {
  switch (type) {
  case SOUND_SHOOT:
    Beep(1000, 50); // High pitch, short
    break;
  case SOUND_HIT:
    Beep(200, 300); // Low pitch, longer
    break;
  case SOUND_GAME_OVER:
    // Descending tone
    Beep(500, 200);
    Beep(400, 200);
    Beep(300, 400);
    break;
  case SOUND_LEVEL_UP:
    // Ascending tone
    Beep(600, 100);
    Beep(800, 100);
    Beep(1000, 100);
    break;
  case SOUND_MENU_SELECT:
    Beep(700, 50);
    break;
  }
}
