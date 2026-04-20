// render.h
#ifndef RENDER_H
#define RENDER_H

#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>
#include "constants.h"

using namespace sf;
using namespace std;

// Draw maze with thicker walls
void drawMaze(RenderWindow& window, int maze[GRID_HEIGHT][GRID_WIDTH])
{
    for (int y = 0; y < GRID_HEIGHT; y++)
    {
        for (int x = 0; x < GRID_WIDTH; x++)
        {

            if (maze[y][x] == 0)
            {
                // Draw wall with slight padding to show clear boundaries
                float wallSize = TILE_SIZE * 0.85f;
                float wallOffset = (TILE_SIZE - wallSize) / 2.0f;

                RectangleShape wall({ wallSize, wallSize });
                wall.setPosition({ static_cast<float>(x * TILE_SIZE + wallOffset),
                                  static_cast<float>(y * TILE_SIZE + wallOffset) });
                wall.setFillColor(Color::Blue);

                // Add border for clarity
                RectangleShape border({ TILE_SIZE + 2, TILE_SIZE + 2 });
                border.setPosition({ static_cast<float>(x * TILE_SIZE - 1),
                                    static_cast<float>(y * TILE_SIZE - 1) });
                border.setFillColor(sf::Color::Transparent);
                border.setOutlineColor(sf::Color(50, 50, 255));
                border.setOutlineThickness(1);
                window.draw(border);
            }
            else if (maze[y][x] == 1) {
                sf::CircleShape dot(2);
                dot.setPosition({ static_cast<float>(x * TILE_SIZE + TILE_SIZE / 2 - 2),
                                 static_cast<float>(y * TILE_SIZE + TILE_SIZE / 2 - 2) });
                dot.setFillColor(Color::White);
                window.draw(dot);
            }
            else if (maze[y][x] == 2) {
                sf::CircleShape pellet(5);
                pellet.setPosition({ static_cast<float>(x * TILE_SIZE + TILE_SIZE / 2 - 5),
                                    static_cast<float>(y * TILE_SIZE + TILE_SIZE / 2 - 5) });
                pellet.setFillColor(Color::White);
                window.draw(pellet);
            }
        }
    }
}

// Draw Pac-Man with animated mouth
void drawPacman(RenderWindow& window, float x, float y, float dirX, float dirY, float mouthAngle) {
    // Create Pac-Man shape
    // 
   // We use TILE_SIZE in setOrigin because Pac - Man’s radius is defined using TILE_SIZE.
//To place and rotate him properly, the origin must match his radius(his center).
// 
    //tilesize/2.5f is radius of pacman
    CircleShape pacman(TILE_SIZE / 2.5f);
    //uused to smooth the shape
    pacman.setPointCount(30);
    pacman.setFillColor(Color::Yellow);


    // .setorgin used to modify default referencepoint of shape circle from topleft to centre by help of radius,radius
    pacman.setOrigin({ TILE_SIZE / 2.5f, TILE_SIZE / 2.5f });

    //to place pacman centre/anchor at pacman x and y cordinate
    //.setposition decides where to put the anchor/refernece point of the shape on screen
    pacman.setPosition({ x, y });

    // Rotation based on direction
    float rotation = 0;
    if (dirX > 0) rotation = 0;
    else if (dirX < 0) rotation = 180;
    else if (dirY < 0) rotation = 270;
    else if (dirY > 0) rotation = 90;
    pacman.setRotation(degrees(rotation));


    //You draw Pac-Man BEFORE the mouth because Pac-Man is the base layer,
 //   and the mouth is drawn on top of it.
      //  Otherwise the circle would cover the mouth and we wouldn’t see it becoz sfml works in layers.
    window.draw(pacman);

    // Draw mouth (two triangles to create the eating effect)
    if (mouthAngle > 5.f)
    { // Only show mouth when it's open enough
        ConvexShape mouth;
        mouth.setPointCount(3);
        mouth.setFillColor(Color::Black);

        float mouthSize = TILE_SIZE / 2.5f;
        float angleRad = mouthAngle * 3.14159f / 180.0f;

        // Top triangle

        //up triangle has heght/y going north 
        //and in sfml coming down from north is actually increasing
        //so the top triangle gets -y{even tho we going north} becoz we going against SFML coordinate system
        // at north in sfl, y=0 and when we go DOWN y increases

        //sfml doesnt know how to draw polygons like triangle so we need to tell exact position of the vertices
        //vector is like a structure to store coordinates of the triangle simunatewnously

        mouth.setPoint(0, Vector2f(0, 0));
        mouth.setPoint(1, Vector2f(mouthSize, -mouthSize * tan(angleRad / 2)));
        mouth.setPoint(2, Vector2f(mouthSize, 0));
        mouth.setOrigin({ 0, 0
            });
        mouth.setPosition({ x, y });
        mouth.setRotation(degrees(rotation));
        window.draw(mouth);

        // Bottom triangle

        mouth.setPoint(0, Vector2f(0, 0));
        mouth.setPoint(1, Vector2f(mouthSize, 0));
        mouth.setPoint(2, Vector2f(mouthSize, mouthSize * tan(angleRad / 2)));
        mouth.setPosition({ x, y });
        //to rotate both mouth and pacman body
        mouth.setRotation(degrees(rotation));
        window.draw(mouth);
    }


}

// Draw ghosts (slightly smaller for consistency) line 134 till 162
//ghosts[x] stores x cordinates of all ghosts
void drawGhosts(RenderWindow& window, float x[MAX_GHOSTS], float y[MAX_GHOSTS])

{
    Color ghostColors[MAX_GHOSTS] = { Color::Red, Color::Cyan, Color::Magenta, Color::Green };

    for (int i = 0; i < MAX_GHOSTS; i++)
    {
        CircleShape ghostShape(TILE_SIZE / 2.5f); // Slightly smaller
        ghostShape.setFillColor(ghostColors[i]);
        ghostShape.setOrigin({ TILE_SIZE / 2.5f, TILE_SIZE / 2.5f });
        ghostShape.setPosition({ x[i] , y[i] });
        window.draw(ghostShape);

        // Eyes
        //eye(3) means radius of circle
        CircleShape eye(3);
        eye.setFillColor(Color::White);
        eye.setOrigin({ 3,3 });
        //now we r settinf position from centre 

        //left,right eye shud not be positioned directly at x, y position of ghost coz we dont want them at circle/ghost centre nor do we want them to overlap 
        eye.setPosition({ x[i] - 5 , y[i] - 4 });//eye 1
        window.draw(eye);
        eye.setPosition({ x[i] + 5 , y[i] - 4 });//eye 2
        window.draw(eye);
    }
}

// Draw game HUD
// Heads up Display shows on screen the text that user sees on window while game is being played
void drawHUD(RenderWindow& window, Font& font, int score, int lives)
{
    Text scoreText(font);
    scoreText.setString("SCORE: " + to_string(score));
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition({ 10.f, 5.f });
    window.draw(scoreText);

    Text livesText(font);
    livesText.setString("LIVES: " + to_string(lives));
    livesText.setCharacterSize(24);
    livesText.setFillColor(Color::Red);
    livesText.setPosition({ SCREEN_WIDTH - 150.f, 5.f });
    window.draw(livesText);
}

// Draw pause screen
void drawPauseScreen(RenderWindow& window, Font& font)
{
    //for PAUSED
    Text pauseText(font);
    pauseText.setString("PAUSED");
    pauseText.setCharacterSize(48);
    pauseText.setFillColor(Color::Yellow);
    pauseText.setPosition({ SCREEN_WIDTH / 2.0f - 80.f, SCREEN_HEIGHT / 2.0f - 60.f });
    window.draw(pauseText);

    Text resumeText(font);
    resumeText.setString("Press P to Resume");
    resumeText.setCharacterSize(20);
    resumeText.setFillColor(Color::White);
    resumeText.setPosition({ SCREEN_WIDTH / 2.0f - 100.f, SCREEN_HEIGHT / 2.0f });
    window.draw(resumeText);

    Text menuText(font);
    menuText.setString("Press ESC for Menu");
    menuText.setCharacterSize(20);
    menuText.setFillColor(Color::White);
    // -110 f means towards left thora, and +30f means towards niche thora
    menuText.setPosition({ SCREEN_WIDTH / 2.0f - 110.f, SCREEN_HEIGHT / 2.0f + 30.f });
    window.draw(menuText);
}


// Draw game over screen
void drawGameOver(RenderWindow& window, Font& font, int score, int highScore, bool isGameOver)
{
    if (isGameOver)
    {
        // Player lost (ran out of lives)
        Text gameOverText(font);
        gameOverText.setString("GAME OVER");
        gameOverText.setCharacterSize(64);
        gameOverText.setFillColor(Color::Red);
        gameOverText.setPosition({ SCREEN_WIDTH / 2.0f - 180.f, SCREEN_HEIGHT / 2.0f - 80.f });
        window.draw(gameOverText);
    }
    else {
        // Player won (ate all dots)
        Text winText(font);
        winText.setString("YOU WON!");
        winText.setCharacterSize(64);
        winText.setFillColor(Color::Green);
        winText.setPosition({ SCREEN_WIDTH / 2.0f - 150.f, SCREEN_HEIGHT / 2.0f - 120.f });
        window.draw(winText);

        Text congratsText(font);
        congratsText.setString("CONGRATULATIONS!");
        congratsText.setCharacterSize(48);
        congratsText.setFillColor(Color::Yellow);
        congratsText.setPosition({ SCREEN_WIDTH / 2.0f - 200.f, SCREEN_HEIGHT / 2.0f - 50.f });
        window.draw(congratsText);

    }

    Text finalScoreText(font);
    finalScoreText.setString("Final Score: " + to_string(score));
    finalScoreText.setCharacterSize(32);
    finalScoreText.setFillColor(Color::White);
    finalScoreText.setPosition({ SCREEN_WIDTH / 2.0f - 120.f, SCREEN_HEIGHT / 2.0f + 20.f });
    window.draw(finalScoreText);

    Text playAgainText(font);
    playAgainText.setString("Press R to Restart or ESC for Menu");
    playAgainText.setCharacterSize(20);
    playAgainText.setFillColor(Color::Green);
    playAgainText.setPosition({ SCREEN_WIDTH / 2.0f - 180.f, SCREEN_HEIGHT / 2.0f + 80.f });
    window.draw(playAgainText);
}

// Draw menu
void drawMenu(RenderWindow& window, Font& font, int selectedOption)
{

    string backgroundImagePath = "C:/Users/huzaifavirk/OneDrive/Desktop/pacman 2.0/cmake-sfml-project/src/pacman_image.png";
    Texture backgroundTexture;
    if (backgroundTexture.loadFromFile(backgroundImagePath)) {
        Sprite backgroundSprite(backgroundTexture);
        FloatRect spriteBounds = backgroundSprite.getGlobalBounds();
		float posX = (SCREEN_WIDTH - spriteBounds.size.x) / 2.0f; //horizontally centered
        float posY = 0.0f;  // Top of the screen
        backgroundSprite.setPosition(Vector2f(posX, posY));
        window.draw(backgroundSprite);
    }

    string options[5] = { "New Game", "Load Game", "High Scores", "Settings", "Exit" };
    for (int i = 0; i < 5; i++)
    {
        Text optionText(font);
        optionText.setString(options[i]);
        optionText.setCharacterSize(42);
        // ternary operator matlab if index is equivalent to selectedoption parameter? Then choose Yellow Otherwise White
        optionText.setFillColor(i == selectedOption ? Color::Yellow : Color::White);
        // i*60f isliye likha so that it autmatically leaves space for next element in array 
        // like height of NewGame text would be 150+60f, then  of loadGame would be of 250+120
        optionText.setPosition({ SCREEN_WIDTH / 2.0f - 100.f, 250.f + i * 60.f });
        window.draw(optionText);
    }



    Text controlsText(font);
    controlsText.setString("Use Arrow Keys to Navigate, Enter to Select");
    controlsText.setCharacterSize(25);
    controlsText.setFillColor(Color::White);
    controlsText.setPosition({ SCREEN_WIDTH / 2.0f - 220.f, SCREEN_HEIGHT - 100.f });
    window.draw(controlsText);
}
void drawNameInputScreen(RenderWindow& window, Font& font, int score, const string& playerName, bool isWin) {
    RectangleShape overlay({ static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT) });
    overlay.setFillColor(Color(0, 0, 0, 200));
    window.draw(overlay);

    Text titleText(font);
    if (isWin) {
        titleText.setString("YOU WON!");
        titleText.setFillColor(Color::Green);
    }
    else {
        titleText.setString("GAME OVER");
        titleText.setFillColor(Color::Red);
    }
    titleText.setCharacterSize(64);
    titleText.setPosition({ SCREEN_WIDTH / 2.0f - 150.f, 150.f });
    window.draw(titleText);

    Text scoreText(font);
    scoreText.setString("Final Score: " + to_string(score));
    scoreText.setCharacterSize(36);
    scoreText.setFillColor(Color::Yellow);
    scoreText.setPosition({ SCREEN_WIDTH / 2.0f - 150.f, 250.f });
    window.draw(scoreText);

    Text promptText(font);
    promptText.setString("Enter Your Name:");
    promptText.setCharacterSize(32);
    promptText.setFillColor(Color::White);
    promptText.setPosition({ SCREEN_WIDTH / 2.0f - 150.f, 350.f });
    window.draw(promptText);

    RectangleShape inputBox({ 400.f, 60.f });
    inputBox.setPosition({ SCREEN_WIDTH / 2.0f - 200.f, 420.f });
    inputBox.setFillColor(Color(50, 50, 50));
    inputBox.setOutlineColor(Color::Yellow);
    inputBox.setOutlineThickness(3);
    window.draw(inputBox);

    Text nameText(font);
    nameText.setString(playerName.empty() ? "_" : playerName);
    nameText.setCharacterSize(32);
    nameText.setFillColor(Color::White);
    nameText.setPosition({ SCREEN_WIDTH / 2.0f - 190.f, 435.f });
    window.draw(nameText);

    Text instructText(font);
    instructText.setString("Press ENTER to submit");
    instructText.setCharacterSize(20);
    instructText.setFillColor(Color(150, 150, 150));
    instructText.setPosition({ SCREEN_WIDTH / 2.0f - 120.f, 520.f });
    window.draw(instructText);
}
void drawResetConfirmation(RenderWindow& window, Font& font) {
    RectangleShape overlay({ static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT) });
    overlay.setFillColor(Color(0, 0, 0, 200));
    window.draw(overlay);

    RectangleShape confirmBox({ 500.f, 250.f });
    confirmBox.setPosition({ SCREEN_WIDTH / 2.0f - 250.f, SCREEN_HEIGHT / 2.0f - 125.f });
    confirmBox.setFillColor(Color(30, 30, 30));
    confirmBox.setOutlineColor(Color::Red);
    confirmBox.setOutlineThickness(3);
    window.draw(confirmBox);

    Text warningText(font);
    warningText.setString("WARNING!");
    warningText.setCharacterSize(40);
    warningText.setFillColor(Color::Red);
    warningText.setPosition({ SCREEN_WIDTH / 2.0f - 100.f, SCREEN_HEIGHT / 2.0f - 100.f });
    window.draw(warningText);

    Text messageText(font);
    messageText.setString("Reset all high scores?");
    messageText.setCharacterSize(28);
    messageText.setFillColor(Color::White);
    messageText.setPosition({ SCREEN_WIDTH / 2.0f - 150.f, SCREEN_HEIGHT / 2.0f - 40.f });
    window.draw(messageText);

    Text message2Text(font);
    message2Text.setString("This cannot be undone!");
    message2Text.setCharacterSize(24);
    message2Text.setFillColor(Color::Yellow);
    message2Text.setPosition({ SCREEN_WIDTH / 2.0f - 130.f, SCREEN_HEIGHT / 2.0f });
    window.draw(message2Text);

    Text yesText(font);
    yesText.setString("Press Y to Confirm");
    yesText.setCharacterSize(22);
    yesText.setFillColor(Color::Green);
    yesText.setPosition({ SCREEN_WIDTH / 2.0f - 120.f, SCREEN_HEIGHT / 2.0f + 50.f });
    window.draw(yesText);

    Text noText(font);
    noText.setString("Press N to Cancel");
    noText.setCharacterSize(22);
    noText.setFillColor(Color::Red);
    noText.setPosition({ SCREEN_WIDTH / 2.0f - 110.f, SCREEN_HEIGHT / 2.0f + 85.f });
    window.draw(noText);
}


// Draw high scores
void drawHighScores(RenderWindow& window, Font& font, int scores[MAX_HIGH_SCORES], char names[MAX_HIGH_SCORES][MAX_NAME_LENGTH])
{
    Text titleText(font);
    titleText.setString("HIGH SCORES");
    titleText.setCharacterSize(48);
    titleText.setFillColor(Color::Yellow);
    titleText.setPosition({ SCREEN_WIDTH / 2.0f - 150.f, 50.f });
    window.draw(titleText);

    for (int i = 0; i < MAX_HIGH_SCORES; i++)
    {
        //this for numbering
        Text rankText(font);
        rankText.setString(to_string(i + 1) + ".");
        rankText.setCharacterSize(24);
        rankText.setFillColor(Color::White);
        //150f same x rakh rahe coz ek ke niche ek ana 
        rankText.setPosition({ 150.f, 150.f + i * 40.f });
        window.draw(rankText);

        //har jagah player likha araha
        Text nameText(font);
        nameText.setString(names[i]);
        nameText.setCharacterSize(24);
        nameText.setFillColor(Color::White);
        nameText.setPosition({ 200.f, 150.f + i * 40.f });
        window.draw(nameText);




        Text scoreText(font);
        scoreText.setString(to_string(scores[i]));
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(Color::Yellow);
        scoreText.setPosition({ 500.f, 150.f + i * 40.f });
        window.draw(scoreText);
    }

    Text backText(font);
    backText.setString("Press ESC to return");
    backText.setCharacterSize(20);
    backText.setFillColor(Color(150, 150, 150));
    backText.setPosition({ SCREEN_WIDTH / 2.0f - 110.f, SCREEN_HEIGHT - 50.f });
    window.draw(backText);
}

// Draw settings screen
void drawSettings(RenderWindow& window, Font& font, int volume, int difficulty, int selected)
{
    Text titleText(font);
    titleText.setString("SETTINGS");
    titleText.setCharacterSize(48);
    titleText.setFillColor(Color::Yellow);
    titleText.setPosition({ SCREEN_WIDTH / 2.0f - 120.f, 100.f });
    window.draw(titleText);

    //selectedoption 0: volume se and 1 ka matlab difficulty se related
    // 
        // Volume setting
    Text volumeLabel(font);
    volumeLabel.setString("Volume:");
    volumeLabel.setCharacterSize(32);
    volumeLabel.setFillColor(selected == 0 ? Color::Yellow : Color::White);
    volumeLabel.setPosition({ 200.f, 250.f });
    window.draw(volumeLabel);

    //to display 50%
    Text volumeValue(font);
    volumeValue.setString(to_string(volume) + "%");
    volumeValue.setCharacterSize(32);
    volumeValue.setFillColor(selected == 0 ? Color::Yellow : Color::White);
    volumeValue.setPosition({ 450.f, 250.f });
    window.draw(volumeValue);

    // Difficulty setting
    Text diffLabel(font);
    diffLabel.setString("Difficulty:");
    diffLabel.setCharacterSize(32);
    diffLabel.setFillColor(selected == 1 ? Color::Yellow : Color::White);
    diffLabel.setPosition({ 200.f, 320.f });
    window.draw(diffLabel);


    const string diffNames[3] = { "Easy", "Medium", "Hard" };
    Text diffValue(font);
    //difficulty given in parameter

    diffValue.setString(diffNames[difficulty]);
    diffValue.setCharacterSize(32);
    diffValue.setFillColor(selected == 1 ? Color::Yellow : Color::White);
    diffValue.setPosition({ 450.f, 320.f });
    window.draw(diffValue);

    Text backText(font);
    backText.setString("Press ESC to Save and Return");
    backText.setCharacterSize(20);
    backText.setFillColor(Color(150, 150, 150));
    backText.setPosition({ SCREEN_WIDTH / 2.0f - 160.f, SCREEN_HEIGHT - 50.f });
    window.draw(backText);
}
//Draw load error screen
void drawLoadErrorScreen(RenderWindow& window, Font& font) {
    RectangleShape overlay({ static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT) });
    overlay.setFillColor(Color(0, 0, 0, 230));
    window.draw(overlay);

    RectangleShape errorBox({ 600.f, 300.f });
    errorBox.setPosition({ SCREEN_WIDTH / 2.0f - 300.f, SCREEN_HEIGHT / 2.0f - 150.f });
    errorBox.setFillColor(Color(40, 0, 0));
    errorBox.setOutlineColor(Color::Red);
    errorBox.setOutlineThickness(4);
    window.draw(errorBox);

    Text errorTitle(font);
    errorTitle.setString("ERROR!");
    errorTitle.setCharacterSize(56);
    errorTitle.setFillColor(Color::Red);
    errorTitle.setPosition({ SCREEN_WIDTH / 2.0f - 90.f, SCREEN_HEIGHT / 2.0f - 120.f });
    window.draw(errorTitle);

    Text errorMessage(font);
    errorMessage.setString("There is nothing to load");
    errorMessage.setCharacterSize(32);
    errorMessage.setFillColor(Color::White);
    errorMessage.setPosition({ SCREEN_WIDTH / 2.0f - 180.f, SCREEN_HEIGHT / 2.0f - 40.f });
    window.draw(errorMessage);

    Text errorMessage2(font);
    errorMessage2.setString("Save file is missing or empty!");
    errorMessage2.setCharacterSize(26);
    errorMessage2.setFillColor(Color(255, 200, 200));
    errorMessage2.setPosition({ SCREEN_WIDTH / 2.0f - 180.f, SCREEN_HEIGHT / 2.0f + 10.f });
    window.draw(errorMessage2);

    Text instructText(font);
    instructText.setString("Press ESC to return to menu");
    instructText.setCharacterSize(24);
    instructText.setFillColor(Color::Yellow);
    instructText.setPosition({ SCREEN_WIDTH / 2.0f - 180.f, SCREEN_HEIGHT / 2.0f + 80.f });
    window.draw(instructText);
}

#endif
