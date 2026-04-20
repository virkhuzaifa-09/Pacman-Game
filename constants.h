// constants.h
#ifndef CONSTANTS_H
#define CONSTANTS_H

// Game dimensions
const int TILE_SIZE = 30;//30 pixels
const int GRID_WIDTH = 28;
const int GRID_HEIGHT = 31;
const int SCREEN_WIDTH = GRID_WIDTH * TILE_SIZE;//840 pixels
const int SCREEN_HEIGHT = GRID_HEIGHT * TILE_SIZE;//930 pixels

// Game states
const int STATE_MENU = 0;
const int STATE_PLAYING = 1;
const int STATE_PAUSED = 2;
const int STATE_GAME_OVER = 3;
const int STATE_SETTINGS = 4;
const int STATE_HIGH_SCORES = 5;
const int STATE_NAME_INPUT = 6;
const int STATE_CONFIRM_RESET = 7;  // Confirmation dialog for reset
const int STATE_LOAD_ERROR = 8;     // Load game error message


// Maximum values
const int MAX_GHOSTS = 4;
const int MAX_HIGH_SCORES = 10;
const int MAX_NAME_LENGTH = 20;

// File names
const char SAVE_FILE[] = "pacman_save.txt";
const char HIGHSCORE_FILE[] = "highscores.txt";
const char SETTINGS_FILE[] = "settings.txt";

// Default settings
const int DEFAULT_VOLUME = 50;
const int DEFAULT_DIFFICULTY = 1; // 0=Easy, 1=Medium, 2=Hard

// Ghost release timing (in seconds)
const float GHOST_RELEASE_DELAY = 1.0f; // 1 second between each ghost

// Difficulty settings arrays
const int DIFFICULTY_LIVES[3] = { 5, 4, 3 };        // Easy, Medium, Hard
const float DIFFICULTY_GHOST_SPEED[3] = { 100.0f, 200.0f, 300.0f }; // Easy, Medium, Hard

#endif
