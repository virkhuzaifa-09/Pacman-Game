// fileio.h
#ifndef FILEIO_H
#define FILEIO_H

#include <fstream>
#include <string>
#include "constants.h"

using namespace sf;
using namespace std;

// Save game state
void saveGame(int maze[GRID_HEIGHT][GRID_WIDTH], float pacmanX, float pacmanY,
    float pacmanDirX, float pacmanDirY, int score, int lives,
    float ghostX[MAX_GHOSTS], float ghostY[MAX_GHOSTS],
    float ghostDirX[MAX_GHOSTS], float ghostDirY[MAX_GHOSTS]) {
    std::ofstream file(SAVE_FILE);
    if (file.is_open()) {
        // Save Pac-Man data
        file << pacmanX << " " << pacmanY << " " << pacmanDirX << " " << pacmanDirY << "\n";
        file << score << " " << lives << "\n";

        // Save ghost data
        for (int i = 0; i < MAX_GHOSTS; i++) {
            file << ghostX[i] << " " << ghostY[i] << " " << ghostDirX[i] << " " << ghostDirY[i] << "\n";
        }

        // Save maze state
        for (int y = 0; y < GRID_HEIGHT; y++) {
            for (int x = 0; x < GRID_WIDTH; x++) {
                file << maze[y][x] << " ";
            }
            file << "\n";
        }
        file.close();
    }
}

// Load game state
int loadGame(int maze[GRID_HEIGHT][GRID_WIDTH], float& pacmanX, float& pacmanY,
    float& pacmanDirX, float& pacmanDirY, int& score, int& lives,
    float ghostX[MAX_GHOSTS], float ghostY[MAX_GHOSTS],
    float ghostDirX[MAX_GHOSTS], float ghostDirY[MAX_GHOSTS]) {
    std::ifstream file(SAVE_FILE);
    if (!file.is_open()) {
        return 0; // File doesn't exist
    }
    // Load Pac-Man data
    file >> pacmanX >> pacmanY >> pacmanDirX >> pacmanDirY;
    file >> score >> lives;

    // Check if file is corrupted/empty
    if (file.fail()) {
        file.close();
        return -1; // File corrupted/empty
    }
    // Load ghost data
    for (int i = 0; i < MAX_GHOSTS; i++) {
        file >> ghostX[i] >> ghostY[i] >> ghostDirX[i] >> ghostDirY[i];
        if (file.fail()) {
            file.close();
            return -1; // File corrupted
        }
    }
    // Load maze state
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            file >> maze[y][x];
            if (file.fail()) {
                file.close();
                return -1; // File corrupted
            }
        }
    }
    file.close();
    return 1; // Success
}

// Save high scores
void saveHighScores(int scores[MAX_HIGH_SCORES], char names[MAX_HIGH_SCORES][MAX_NAME_LENGTH]) {
    ofstream file(HIGHSCORE_FILE);
    if (file.is_open()) {
        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
            file << scores[i] << " " << names[i] << "\n";
        }
        file.close();
    }
}

// Load high scores
void loadHighScores(int scores[MAX_HIGH_SCORES], char names[MAX_HIGH_SCORES][MAX_NAME_LENGTH]) {
    ifstream file(HIGHSCORE_FILE);
    bool fileValid = false;

    if (file.is_open()) {
        fileValid = true;

        // Try to load all high scores
        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
            file >> scores[i];

            // Check if reading failed (file empty or corrupted)
            if (file.fail()) {
                fileValid = false;
                break;
            }

            file.ignore(); // Ignore space
            file.getline(names[i], MAX_NAME_LENGTH);

            // Check if name is empty
            if (names[i][0] == '\0') {
                fileValid = false;
                break;
            }
        }
        file.close();
    }

    // If file doesn't exist, is empty, or corrupted, initialize with defaults
    if (!fileValid) {
        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
            scores[i] = 0;
            for (int j = 0; j < MAX_NAME_LENGTH; j++) {
                names[i][j] = '\0';
            }
            names[i][0] = 'N';
            names[i][1] = 'O';
            names[i][2] = 'N';
            names[i][3] = 'E';
            names[i][4] = '\0';
        }

        // Save the default values to file
        saveHighScores(scores, names);
    }
}


// Add new high score
bool addHighScore(int newScore, const char* playerName, int scores[MAX_HIGH_SCORES],
    char names[MAX_HIGH_SCORES][MAX_NAME_LENGTH]) {
    // Check if score qualifies
    if (newScore <= scores[MAX_HIGH_SCORES - 1]) {
        return false;
    }

    // Find insertion position
    int position = MAX_HIGH_SCORES - 1;
    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
        if (newScore > scores[i]) {
            position = i;
            break;
        }
    }

    // Shift scores down
    for (int i = MAX_HIGH_SCORES - 1; i > position; i--) {
        scores[i] = scores[i - 1];
        for (int j = 0; j < MAX_NAME_LENGTH; j++) {
            names[i][j] = names[i - 1][j];
        }
    }

    // Insert new score
    scores[position] = newScore;
    for (int i = 0; i < MAX_NAME_LENGTH; i++) {
        names[position][i] = playerName[i];
        if (playerName[i] == '\0') break;
    }

    return true;
}

// Save settings
void saveSettings(int volume, int difficulty) {
    ofstream file(SETTINGS_FILE);
    if (file.is_open()) {
        file << volume << " " << difficulty << "\n";
        file.close();
    }
}

// Load settings
void loadSettings(int& volume, int& difficulty) {
    ifstream file(SETTINGS_FILE);
    bool fileValid = false;

    if (file.is_open()) {
        file >> volume >> difficulty;

        // Check if reading was successful and values are valid
        if (!file.fail() && volume >= 0 && volume <= 100 && difficulty >= 0 && difficulty <= 2) {
            fileValid = true;
        }
        file.close();
    }

    // If file doesn't exist, is empty, or contains invalid values
    if (!fileValid) {
        volume = DEFAULT_VOLUME;
        difficulty = DEFAULT_DIFFICULTY;

        // Save the default values to file
        saveSettings(volume, difficulty);
    }
}




#endif
