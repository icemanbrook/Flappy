#ifndef GAME_H
#define GAME_H

#include "Ball.h"      // Ball (player) class
#include "Pipe.h"      // Pipe (obstacle) class
#include "raylib.h"    // Raylib graphics and input functions
#include <vector>      // STL vector container

// Enum to represent different states of the game
enum class GameState {
    MENU,        // Difficulty selection screen
    READY,       // Ready screen before game starts
    PLAYING,     // Game is running
    GAME_OVER    // Game over screen
};

// Enum to represent difficulty levels
enum class Difficulty {
    EASY,        // Easy mode
    MEDIUM,      // Medium mode
    HARD         // Hard mode
};

// Game class controls overall game logic and flow
class Game {
private:
    Ball ball;                     // Player-controlled ball object
    std::vector<Pipe> pipes;       // Dynamic list of pipe obstacles

    int score;                     // Current score
    int highScoreEasy;             // High score for Easy mode
    int highScoreMedium;           // High score for Medium mode
    int highScoreHard;             // High score for Hard mode

    bool gameOver;                 // Indicates game over condition
    bool pipePassedFlag;           // Ensures scoring only once per pipe

    float pipeSpeed;               // Speed of pipes (increases every 5 pipes)
    float speedMultiplier;         // Speed modifier based on difficulty
    float pipeSpacingMultiplier;   // Gap size modifier based on difficulty

    Texture2D pipeTexture;         // Texture used to draw pipes
    Font customFont;               // Custom font for rendering text

    GameState gameState;           // Current state of the game
    Difficulty difficulty;         // Selected difficulty level
    int menuSelection;             // Menu index (0 = Easy, 1 = Medium, 2 = Hard)

public:
    Game();                        // Constructor to initialize game
    ~Game();                       // Destructor to free resources

    void update();                 // Handles input and game logic
    void draw();                   // Renders game objects and UI
    void reset();                  // Resets game variables for a new run
    void setDifficulty(Difficulty diff); // Sets parameters based on difficulty
};

#endif