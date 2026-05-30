#include "raylib.h"   // Raylib library
#include "Game.h"     // Game class that controls game logic and rendering

int main() {
    InitWindow(800, 600, "Flappy Bird (OOP)");

    SetTargetFPS(60);

    // Create the main Game object
    Game game;

    // Main game loop (runs until the window is closed)
    while (!WindowShouldClose()) {

        // Start drawing for the current frame
        BeginDrawing();

        // Clear the screen with a white background
        ClearBackground(RAYWHITE);

        // Update game logic and handle user input
        game.update();

        // Draw all game objects and UI elements
        game.draw();

        // End drawing for the current frame
        EndDrawing();
    }

    // Close the game window and free resources
    CloseWindow();

    return 0;   // End of program
}
