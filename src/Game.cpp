#include "Game.h"
#include <raylib.h>

Game::Game() : ball(200, 300) {
    score = 0;
    highScoreEasy = 0;
    highScoreMedium = 0;
    highScoreHard = 0;
    gameOver = false;
    pipePassedFlag = false;

    pipeSpeed = 4.0f;              // Initial pipe speed
    speedMultiplier = 1.0f;        // Default multiplier
    pipeSpacingMultiplier = 1.0f;  // Default spacing
    pipes.push_back(Pipe(600, pipeSpeed));
    
    // Load pipe texture (ball will be drawn as a simple circle)
    pipeTexture = LoadTexture("assets/pipe.png");
    Pipe::setTexture(pipeTexture);
    
    // Load custom font
    customFont = LoadFont("assets/MathSans.ttf");
    if (customFont.baseSize == 0) {
        // If font not found, use default font
        customFont = GetFontDefault();
    }
    
    // Initialize menu
    gameState = GameState::MENU;
    difficulty = Difficulty::MEDIUM;
    menuSelection = 1;  // Start on Medium
}

Game::~Game() {
    if (pipeTexture.id != 0) UnloadTexture(pipeTexture);
    if (customFont.baseSize != 0) UnloadFont(customFont);
}

void Game::reset() {
    ball = Ball(200, 300);

    pipes.clear();
    pipes.push_back(Pipe(600, pipeSpeed));

    score = 0;
    gameOver = false;
    pipePassedFlag = false;
    
    // Set initial speed based on difficulty
    switch (difficulty) {
        case Difficulty::EASY:
            pipeSpeed = 4.0f;
            break;
        case Difficulty::MEDIUM:
            pipeSpeed = 6.0f;
            break;
        case Difficulty::HARD:
            pipeSpeed = 8.0f;
            break;
    }
}

void Game::setDifficulty(Difficulty diff) {
    difficulty = diff;
    
    switch (difficulty) {
        case Difficulty::EASY:
            pipeSpacingMultiplier = 1.3f;  // Larger gaps
            break;
        case Difficulty::MEDIUM:
            pipeSpacingMultiplier = 1.0f;  // Normal gaps
            break;
        case Difficulty::HARD:
            pipeSpacingMultiplier = 0.8f;  // Smaller gaps
            break;
    }
}

void Game::update() {
    if (gameState == GameState::MENU) {
        // Menu navigation
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_UP)) {
            menuSelection = (menuSelection - 1 + 3) % 3;
        }
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_DOWN)) {
            menuSelection = (menuSelection + 1) % 3;
        }
        
        // Select difficulty and move to READY state
        if (IsKeyPressed(KEY_SPACE)) {
            difficulty = static_cast<Difficulty>(menuSelection);
            setDifficulty(difficulty);
            gameState = GameState::READY;
        }
    }
    else if (gameState == GameState::READY) {
        // Wait for Space to start the game
        if (IsKeyPressed(KEY_SPACE)) {
            gameState = GameState::PLAYING;
            reset();
        }
    }
    else if (gameState == GameState::PLAYING) {
        if (!gameOver) {

            // Ball flap
            if (IsKeyPressed(KEY_SPACE))
                ball.flap();

            ball.update();

            // GAME OVER: hit ground
            if (ball.getY() + ball.getRadius() >= GetScreenHeight()) {
                gameOver = true;
                gameState = GameState::GAME_OVER;
            }

            // PIPE HANDLING
            for (auto &p : pipes) {
                p.update();

                // Collision
                if (p.checkCollision(ball.getX(), ball.getY(), ball.getRadius())) {
                    gameOver = true;
                    gameState = GameState::GAME_OVER;
                }

                // SCORING (only once per pipe)
                if (!pipePassedFlag && (p.getX() + 60 < ball.getX())) {
                    score++;
                    pipePassedFlag = true;

                    // Speed increases every 5 pipes
                    if (score % 5 == 0) {
                        pipeSpeed += 0.5f;
                    }
                }
            }

            // Spawn a new pipe
            if (pipes.back().getX() < 300) {
                pipes.push_back(Pipe(800, pipeSpeed));
                pipePassedFlag = false;
            }

            // Remove off-screen pipes
            if (pipes.front().isOffScreen()) {
                pipes.erase(pipes.begin());
            }
        }
    }
    else if (gameState == GameState::GAME_OVER) {
        // RESTART to menu
        if (IsKeyPressed(KEY_SPACE)) {
            // Save high score for the current difficulty
            if (difficulty == Difficulty::EASY && score > highScoreEasy)
                highScoreEasy = score;
            else if (difficulty == Difficulty::MEDIUM && score > highScoreMedium)
                highScoreMedium = score;
            else if (difficulty == Difficulty::HARD && score > highScoreHard)
                highScoreHard = score;

            gameState = GameState::MENU;
            menuSelection = 1;  // Reset to Medium
        }
    }
}

void Game::draw() {
    if (gameState == GameState::MENU) {
        // Draw menu
        DrawTextEx(customFont, "FLAPPY BIRD", {227, 60}, 60, 1, BLACK);
        DrawTextEx(customFont, "Select Difficulty:", {280, 150}, 30, 1, DARKBLUE);
        
        // Easy button
        Color easyColor = (menuSelection == 0) ? YELLOW : LIGHTGRAY;
        DrawRectangle(100, 250, 150, 80, easyColor);
        DrawRectangleLines(100, 250, 150, 80, BLACK);
        DrawTextEx(customFont, "EASY", {147, 275}, 25, 1, BLACK);
        
        // Medium button
        Color mediumColor = (menuSelection == 1) ? YELLOW : LIGHTGRAY;
        DrawRectangle(325, 250, 150, 80, mediumColor);
        DrawRectangleLines(325, 250, 150, 80, BLACK);
        DrawTextEx(customFont, "MEDIUM", {358, 275}, 25, 1, BLACK);
        
        // Hard button
        Color hardColor = (menuSelection == 2) ? YELLOW : LIGHTGRAY;
        DrawRectangle(550, 250, 150, 80, hardColor);
        DrawRectangleLines(550, 250, 150, 80, BLACK);
        DrawTextEx(customFont, "HARD", {597, 275}, 25, 1, BLACK);
        
        // Instructions
        DrawTextEx(customFont, "Use LEFT/RIGHT or UP/DOWN to select", {195, 390}, 20, 1, DARKGRAY);
        DrawTextEx(customFont, "Press SPACE to start", {270, 440}, 20, 1, DARKGRAY);
    }
    else if (gameState == GameState::READY) {
        // Draw ready screen
        DrawTextEx(customFont, "FLAPPY BIRD", {227, 60}, 60, 1, BLACK);
        
        // Show selected difficulty
        const char* diffText = (difficulty == Difficulty::EASY) ? "EASY" :
                               (difficulty == Difficulty::MEDIUM) ? "MEDIUM" : "HARD";
        DrawTextEx(customFont, TextFormat("Difficulty: %s", diffText), {260, 180}, 40, 1, DARKBLUE);
        
        // Instructions to start
        DrawTextEx(customFont, "Press SPACE to Start", {260, 310}, 30, 1, BLACK);
        
        // Show high scores for all difficulties on a single line
        DrawTextEx(customFont, TextFormat("High Scores - Easy: %d | Medium: %d | Hard: %d", highScoreEasy, highScoreMedium, highScoreHard), {220, 410}, 18, 1, DARKGRAY);
    }
    else if (gameState == GameState::PLAYING) {
        ball.draw();

        for (auto &p : pipes)
            p.draw();

        // Score
        DrawTextEx(customFont, TextFormat("Score: %d", score), {20, 20}, 25, 1, BLACK);

        // High score for current difficulty
        int currentHighScore = (difficulty == Difficulty::EASY) ? highScoreEasy :
                               (difficulty == Difficulty::MEDIUM) ? highScoreMedium : highScoreHard;
        DrawTextEx(customFont, TextFormat("Top Score: %d", currentHighScore),
                 {(float)GetScreenWidth() - 200, 20}, 25, 1, DARKBLUE);

        // Show current speed
        DrawTextEx(customFont, TextFormat("Speed: %.1f", pipeSpeed), {20, 60}, 20, 1, DARKGRAY);
        
        // Show difficulty
        const char* diffText = (difficulty == Difficulty::EASY) ? "Easy" :
                               (difficulty == Difficulty::MEDIUM) ? "Medium" : "Hard";
        DrawTextEx(customFont, TextFormat("Difficulty: %s", diffText), {20, 90}, 20, 1, DARKGRAY);
    }
    else if (gameState == GameState::GAME_OVER) {
        ball.draw();

        for (auto &p : pipes)
            p.draw();

        // Score
        DrawTextEx(customFont, TextFormat("Score: %d", score), {20, 20}, 25, 1, BLACK);

        // High score for current difficulty
        int currentHighScore = (difficulty == Difficulty::EASY) ? highScoreEasy :
                               (difficulty == Difficulty::MEDIUM) ? highScoreMedium : highScoreHard;
        DrawTextEx(customFont, TextFormat("Top Score: %d", currentHighScore),
                 {(float)GetScreenWidth() - 200, 20}, 25, 1, DARKBLUE);

        DrawTextEx(customFont, "GAME OVER!", {300, 250}, 40, 1, RED);
        DrawTextEx(customFont, "Press SPACE to Return to Menu", {235, 330}, 22, 1, BLACK);
    }
}
