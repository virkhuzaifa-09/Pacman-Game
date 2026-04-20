// main.cpp
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "constants.h"
#include "maze.h"
#include "game.h"
#include "render.h"
#include "fileio.h"
#include <cstring>

using namespace sf;
using namespace std;

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    auto window = RenderWindow(VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "PAC-MAN");
    window.setFramerateLimit(120);

    Font font;
    bool fontLoaded = false;
    const string fontPaths[1] = {
    "C:/Users/huzaifavirk/OneDrive/Desktop/pacman 2.0/cmake-sfml-project/src/PixelifySans-Medium.ttf"
    };


    for (int i = 0; i < 4; i++) {
        if (font.openFromFile(fontPaths[i])) {
            fontLoaded = true;
            break;
        }
    }
    if (!fontLoaded) {
        cerr << "Warning: Could not load font from any path" << endl;
    }

    int gameState = STATE_MENU;
    int menuSelection = 0;
    int settingsSelection = 0;

    int volume = DEFAULT_VOLUME;
    int difficulty = DEFAULT_DIFFICULTY;
    loadSettings(volume, difficulty);

    SoundBuffer eatBuffer, deathBuffer;
    bool eatSoundLoaded = false;
    bool deathSoundLoaded = false;

    const string eatSoundPaths[] = {
        "C:/Users/huzaifavirk/OneDrive/Desktop/pacman 2.0/cmake-sfml-project/src/pacman_eatfruit.wav"
    };

    for (const auto& path : eatSoundPaths) {
        bool loaded = eatBuffer.loadFromFile(path);
        if (loaded) {
            eatSoundLoaded = true;
            cout << "Eat sound loaded from: " << path << endl;
            break;
        }
    }

    const string deathSoundPaths[] = {
       "C:/Users/huzaifavirk/OneDrive/Desktop/pacman 2.0/cmake-sfml-project/src/pacman_death.wav"
    };

    for (const auto& path : deathSoundPaths) {
        bool loaded = deathBuffer.loadFromFile(path);
        if (loaded) {
            deathSoundLoaded = true;
            cout << "Death sound loaded from: " << path << endl;
            break;
        }
    }

    if (!eatSoundLoaded) {
        cerr << "Warning: Failed to load eating sound" << endl;
    }
    if (!deathSoundLoaded) {
        cerr << "Warning: Failed to load death sound" << endl;
    }

    Sound eatSound(eatBuffer);
    Sound deathSound(deathBuffer);
    eatSound.setVolume(static_cast<float>(volume));
    deathSound.setVolume(static_cast<float>(volume));

    Music menuMusic;
    bool menuMusicLoaded = false;

    const string menuMusicPaths[] = {
        "C:/Users/huzaifavirk/OneDrive/Desktop/pacman 2.0/cmake-sfml-project/src/pacman_menu.wav"
    };

    for (const auto& path : menuMusicPaths) {
        bool loaded = menuMusic.openFromFile(path);
        if (loaded) {
            menuMusicLoaded = true;
            cout << "Menu music loaded from: " << path << endl;
            break;
        }
    }

    if (!menuMusicLoaded) {
        cerr << "Warning: Failed to load menu music" << endl;
    }
    else {
        menuMusic.setVolume(static_cast<float>(volume) * 0.6f);
        menuMusic.setLooping(true);
        menuMusic.play();
    }

    int highScores[MAX_HIGH_SCORES];
    char highScoreNames[MAX_HIGH_SCORES][MAX_NAME_LENGTH];
    loadHighScores(highScores, highScoreNames);

    int maze[GRID_HEIGHT][GRID_WIDTH];
    initializeMaze(maze);

    float pacmanX, pacmanY;
    float pacmanDirX, pacmanDirY;
    float pacmanNextDirX, pacmanNextDirY;
    float pacmanSpeed = 130.f;
    float mouthAngle = 0.f;
    bool mouthOpening = true;

    float ghostX[MAX_GHOSTS];
    float ghostY[MAX_GHOSTS];
    float ghostDirX[MAX_GHOSTS];
    float ghostDirY[MAX_GHOSTS];
    int ghostColors[MAX_GHOSTS][3];
    bool ghostActive[MAX_GHOSTS];
    float ghostReleaseTimers[MAX_GHOSTS];
    float ghostSpeed = DIFFICULTY_GHOST_SPEED[difficulty];

    int score = 0;
    int lives = DIFFICULTY_LIVES[difficulty];
    bool isGameOver = false;
    float gameTime = 0.0f;

    // NEW: Variables for name input
    string playerName = "";
    bool isWin = false;

    initPacman(pacmanX, pacmanY, pacmanDirX, pacmanDirY, pacmanNextDirX, pacmanNextDirY);
    initGhosts(ghostX, ghostY, ghostDirX, ghostDirY, ghostActive, ghostReleaseTimers);

    Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (const optional event = window.pollEvent()) {
            if (event->is<Event::Closed>()) {
                window.close();
            }

            if (event->is<Event::KeyPressed>()) {
                auto keyPress = event->getIf<sf::Event::KeyPressed>();

                if (gameState == STATE_MENU) {
                    if (keyPress->code == Keyboard::Key::Up) {
                        menuSelection = (menuSelection - 1 + 5) % 5;
                    }
                    else if (keyPress->code == Keyboard::Key::Down) {
                        menuSelection = (menuSelection + 1) % 5;
                    }
                    else if (keyPress->code == Keyboard::Key::Enter) {
                        if (menuSelection == 0) {
                            resetGame(maze, pacmanX, pacmanY, pacmanDirX, pacmanDirY,
                                pacmanNextDirX, pacmanNextDirY, score, lives, isGameOver,
                                ghostX, ghostY, ghostDirX, ghostDirY, ghostColors,
                                ghostActive, ghostReleaseTimers, gameTime, difficulty);
                            ghostSpeed = DIFFICULTY_GHOST_SPEED[difficulty];
                            if (menuMusicLoaded) {
                                menuMusic.stop();
                            }
                            gameState = STATE_PLAYING;
                        }
                        else if (menuSelection == 1) {
                            int loadResult = loadGame(maze, pacmanX, pacmanY, pacmanDirX, pacmanDirY,
                                score, lives, ghostX, ghostY, ghostDirX, ghostDirY);

                            if (loadResult == 1) {
                                // Successfully loaded
                                isGameOver = false;
                                initGhosts(ghostX, ghostY, ghostDirX, ghostDirY,
                                    ghostActive, ghostReleaseTimers);
                                gameTime = 0.0f;
                                ghostSpeed = DIFFICULTY_GHOST_SPEED[difficulty];
                                if (menuMusicLoaded) {
                                    menuMusic.stop();
                                }
                                gameState = STATE_PLAYING;
                            }
                            else {
                                // Failed to load (file missing or corrupted)
                                gameState = STATE_LOAD_ERROR;
                            }
                        }

                        else if (menuSelection == 2) {
                            gameState = STATE_HIGH_SCORES;
                        }
                        else if (menuSelection == 3) {
                            gameState = STATE_SETTINGS;
                        }
                        else if (menuSelection == 4) {
                            window.close();
                        }
                    }
                }
                else if (gameState == STATE_SETTINGS) {
                    if (keyPress->code == Keyboard::Key::Up) {
                        settingsSelection = (settingsSelection - 1 + 2) % 2;
                    }
                    else if (keyPress->code == Keyboard::Key::Down) {
                        settingsSelection = (settingsSelection + 1) % 2;
                    }
                    else if (keyPress->code == Keyboard::Key::Left) {
                        if (settingsSelection == 0) {
                            volume = (volume - 10 < 0) ? 0 : volume - 10;
                            if (eatSoundLoaded) eatSound.setVolume(static_cast<float>(volume));
                            if (deathSoundLoaded) deathSound.setVolume(static_cast<float>(volume));
                            if (menuMusicLoaded) menuMusic.setVolume(static_cast<float>(volume) * 0.6f);
                        }
                        else if (settingsSelection == 1) {
                            difficulty = (difficulty - 1 < 0) ? 2 : difficulty - 1;
                        }
                    }
                    else if (keyPress->code == Keyboard::Key::Right) {
                        if (settingsSelection == 0) {
                            volume = (volume + 10 > 100) ? 100 : volume + 10;
                            if (eatSoundLoaded) eatSound.setVolume(static_cast<float>(volume));
                            if (deathSoundLoaded) deathSound.setVolume(static_cast<float>(volume));
                            if (menuMusicLoaded) menuMusic.setVolume(static_cast<float>(volume) * 0.6f);
                        }
                        else if (settingsSelection == 1) {
                            difficulty = (difficulty + 1) % 3;
                        }
                    }
                    else if (keyPress->code == Keyboard::Key::Escape) {
                        saveSettings(volume, difficulty);
                        gameState = STATE_MENU;
                    }
                }
                else if (gameState == STATE_HIGH_SCORES) {
                    if (keyPress->code == Keyboard::Key::Escape) {
                        gameState = STATE_MENU;
                    }
                    else if (keyPress->code == Keyboard::Key::R) {
                        // Go to confirmation screen
                        gameState = STATE_CONFIRM_RESET;
                    }
                }
                // NEW: Confirmation dialog for reset
               // Replace lines 225-248 in your main.cpp with this corrected version:

                else if (gameState == STATE_CONFIRM_RESET) {
                    if (keyPress->code == Keyboard::Key::Y) {
                        // Reset all high scores
                        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
                            highScores[i] = 0;
                            strcpy(highScoreNames[i], "NONE");
                        }
                        saveHighScores(highScores, highScoreNames);
                        gameState = STATE_HIGH_SCORES;
                    }
                    else if (keyPress->code == Keyboard::Key::N || keyPress->code == Keyboard::Key::Escape) {
                        // Cancel
                        gameState = STATE_HIGH_SCORES;
                    }
                }               
                else if (gameState == STATE_LOAD_ERROR) {
                    if (keyPress->code == Keyboard::Key::Escape) {
                        gameState = STATE_MENU;
                    }
                }
                else if (gameState == STATE_PLAYING) {
                    if (keyPress->code == Keyboard::Key::P) {
                        gameState = STATE_PAUSED;
                    }
                    // ... rest of the code
                }
                else if (gameState == STATE_PLAYING) {
                    if (keyPress->code == Keyboard::Key::P) {
                        gameState = STATE_PAUSED;
                    }
                    else if (keyPress->code == Keyboard::Key::Escape) {
                        saveGame(maze, pacmanX, pacmanY, pacmanDirX, pacmanDirY,
                            score, lives, ghostX, ghostY, ghostDirX, ghostDirY);
                        if (menuMusicLoaded) {
                            menuMusic.play();
                        }
                        gameState = STATE_MENU;
                    }
                }
                else if (gameState == STATE_PAUSED) {
                    if (keyPress->code == Keyboard::Key::P) {
                        gameState = STATE_PLAYING;
                    }
                    else if (keyPress->code == Keyboard::Key::Escape) {
                        saveGame(maze, pacmanX, pacmanY, pacmanDirX, pacmanDirY,
                            score, lives, ghostX, ghostY, ghostDirX, ghostDirY);
                        if (menuMusicLoaded) {
                            menuMusic.play();
                        }
                        gameState = STATE_MENU;
                    }
                }
                // NEW: Name input state handling
                else if (gameState == STATE_NAME_INPUT) {
                    if (keyPress->code == Keyboard::Key::Enter) {
                        // Submit name
                        if (playerName.empty()) {
                            playerName = "PLAYER";
                        }
                        if (addHighScore(score, playerName.c_str(), highScores, highScoreNames)) {
                            saveHighScores(highScores, highScoreNames);
                        }

                        playerName = "";  // Reset for next time
                        gameState = STATE_GAME_OVER;
                    }
                    else if (keyPress->code == Keyboard::Key::Backspace) {
                        // Delete last character
                        if (!playerName.empty()) {
                            playerName.pop_back();
                        }
                    }
                }
                else if (gameState == STATE_GAME_OVER) {
                    if (keyPress->code == Keyboard::Key::R) {
                        resetGame(maze, pacmanX, pacmanY, pacmanDirX, pacmanDirY,
                            pacmanNextDirX, pacmanNextDirY, score, lives, isGameOver,
                            ghostX, ghostY, ghostDirX, ghostDirY, ghostColors,
                            ghostActive, ghostReleaseTimers, gameTime, difficulty);
                        ghostSpeed = DIFFICULTY_GHOST_SPEED[difficulty];
                        gameState = STATE_PLAYING;
                    }
                    else if (keyPress->code == Keyboard::Key::Escape) {
                        if (menuMusicLoaded) {
                            menuMusic.play();
                        }
                        gameState = STATE_MENU;
                    }
                }
            }

            // NEW: Handle text input for name
            if (event->is<Event::TextEntered>()) {
                if (gameState == STATE_NAME_INPUT) {
                    auto textEvent = event->getIf<Event::TextEntered>();
                    if (textEvent->unicode < 128 && textEvent->unicode >= 32) {
                        char inputChar = static_cast<char>(textEvent->unicode);
                        // Only add if name is not too long
                        if (playerName.length() < 15) {
                            playerName += inputChar;
                        }
                    }
                }
            }
        }

        if (gameState == STATE_PLAYING) {
            gameTime += dt;

            if (Keyboard::isKeyPressed(Keyboard::Key::Left) ||
                Keyboard::isKeyPressed(Keyboard::Key::A)) {
                pacmanNextDirX = -1;
                pacmanNextDirY = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::Key::Right) ||
                Keyboard::isKeyPressed(Keyboard::Key::D)) {
                pacmanNextDirX = 1;
                pacmanNextDirY = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::Key::Up) ||
                Keyboard::isKeyPressed(Keyboard::Key::W)) {
                pacmanNextDirX = 0;
                pacmanNextDirY = -1;
            }
            if (Keyboard::isKeyPressed(Keyboard::Key::Down) ||
                Keyboard::isKeyPressed(Keyboard::Key::S)) {
                pacmanNextDirX = 0;
                pacmanNextDirY = 1;
            }

            updatePacman(pacmanX, pacmanY, pacmanDirX, pacmanDirY,
                pacmanNextDirX, pacmanNextDirY, maze, pacmanSpeed, dt);

            int previousScore = score;
            eatDots(pacmanX, pacmanY, maze, score);
            if (score > previousScore && eatSoundLoaded) {
                eatSound.play();
            }

            animateMouth(mouthAngle, mouthOpening, dt);

            for (int i = 0; i < MAX_GHOSTS; i++) {
                updateGhost(ghostX[i], ghostY[i], ghostDirX[i], ghostDirY[i],
                    maze, ghostSpeed, dt, ghostActive[i], ghostReleaseTimers[i],
                    gameTime, ghostX, ghostY, i);
            }

            bool collisionOccurred = false;
            for (int i = 0; i < MAX_GHOSTS; i++) {
                if (ghostActive[i] && checkCollision(pacmanX, pacmanY, ghostX[i], ghostY[i])) {
                    if (deathSoundLoaded) {
                        deathSound.play();
                    }
                    handleGhostCollision(pacmanX, pacmanY, pacmanDirX, pacmanDirY,
                        pacmanNextDirX, pacmanNextDirY, lives, isGameOver,
                        ghostX, ghostY, ghostActive, ghostReleaseTimers,
                        ghostDirX, ghostDirY);
                    gameTime = 0.0f;
                    collisionOccurred = true;
                    if (isGameOver) {
                        // NEW: Go to name input screen instead of console
                        isWin = false;
                        playerName = "";
                        gameState = STATE_NAME_INPUT;
                    }
                    break;
                }
            }

            int remainingDots = countRemainingDots(maze);
            if (remainingDots == 0) {
                // NEW: Go to name input screen instead of console
                isWin = true;
                playerName = "";
                isGameOver = false;
                gameState = STATE_NAME_INPUT;
            }
        }

        // Rendering
        window.clear(Color::Black);

        if (gameState == STATE_MENU) {
            if (fontLoaded) {
                drawMenu(window, font, menuSelection);
            }
        }
        else if (gameState == STATE_SETTINGS) {
            if (fontLoaded) {
                drawSettings(window, font, volume, difficulty, settingsSelection);
            }
        }
        else if (gameState == STATE_HIGH_SCORES) {
            if (fontLoaded) {
                drawHighScores(window, font, highScores, highScoreNames);
            }
        }
        // NEW: Confirmation dialog rendering
        else if (gameState == STATE_CONFIRM_RESET) {
            // Draw high scores in background
            if (fontLoaded) {
                drawHighScores(window, font, highScores, highScoreNames);
                drawResetConfirmation(window, font);
            }
        }
        else if (gameState == STATE_LOAD_ERROR) {
            if (fontLoaded) {
                drawLoadErrorScreen(window, font);
            }
        }
        // NEW: Name input screen rendering
        else if (gameState == STATE_NAME_INPUT) {
            // Draw the game in the background
            drawMaze(window, maze);
            drawPacman(window, pacmanX, pacmanY, pacmanDirX, pacmanDirY, mouthAngle);
            drawGhosts(window, ghostX, ghostY);

            if (fontLoaded)
            {
                drawNameInputScreen(window, font, score, playerName, isWin);
            }
        }
        else if (gameState == STATE_PLAYING || gameState == STATE_PAUSED) {
            drawMaze(window, maze);
            drawPacman(window, pacmanX, pacmanY, pacmanDirX, pacmanDirY, mouthAngle);
            drawGhosts(window, ghostX, ghostY);

            if (fontLoaded) {
                drawHUD(window, font, score, lives);
                if (gameState == STATE_PAUSED) {
                    drawPauseScreen(window, font);
                }
            }
        }
        else if (gameState == STATE_GAME_OVER) {
            //ghostcolours here
            drawMaze(window, maze);
            drawPacman(window, pacmanX, pacmanY, pacmanDirX, pacmanDirY, mouthAngle);
            drawGhosts(window, ghostX, ghostY);

            if (fontLoaded) {
                drawGameOver(window, font, score, highScores[0], isGameOver);
            }
        }

        window.display();
    }

    return 0;
}
