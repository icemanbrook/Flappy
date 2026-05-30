#include "Pipe.h"   // Pipe class definition

// Static texture shared by all Pipe objects
Texture2D Pipe::sharedTexture = { 0 };

// Constructor: initializes pipe position, size, gap, and speed
Pipe::Pipe(float startX, float speedValue) {
    x = startX;            // Initial x-position of the pipe
    width = 60;            // Width of the pipe
    gapHeight = 180;       // Vertical gap between top and bottom pipes

    // Generate a random vertical position for the gap
    gapY = GetRandomValue(100, GetScreenHeight() - 200);

    speed = speedValue;    // Pipe movement speed (received from Game)
}

// Updates pipe position every frame
void Pipe::update() {
    x -= speed;            // Move pipe towards the left
}

// Draws the pipe on the screen
void Pipe::draw() {
    // If texture is available, draw textured pipes
    if (sharedTexture.id != 0) {
        // Source rectangle from the texture
        Rectangle src = { 0.0f, 0.0f,
                          (float)sharedTexture.width,
                          (float)sharedTexture.height };

        // Destination rectangle for top pipe
        Rectangle destTop = { x, 0.0f, width, gapY };

        // Destination rectangle for bottom pipe
        Rectangle destBottom = {
            x,
            gapY + gapHeight,
            width,
            (float)GetScreenHeight() - (gapY + gapHeight)
        };

        Vector2 origin = { 0.0f, 0.0f };   // Rotation origin

        // Draw top and bottom pipes using the texture
        DrawTexturePro(sharedTexture, src, destTop, origin, 0.0f, WHITE);
        DrawTexturePro(sharedTexture, src, destBottom, origin, 0.0f, WHITE);
    }
    else {
        // Draw pipes as rectangles if texture is not loaded

        // Top pipe
        DrawRectangle(x, 0, width, gapY, GREEN);

        // Bottom pipe
        DrawRectangle(x, gapY + gapHeight, width,
                      GetScreenHeight() - (gapY + gapHeight), GREEN);
    }
}

// Checks if the pipe has completely moved off the screen
bool Pipe::isOffScreen() const {
    return x + width < 0;
}

// Checks collision between the ball and the pipe
bool Pipe::checkCollision(float birdX, float birdY, float birdRadius) const {
    // Check if ball is horizontally inside pipe region
    bool insidePipeX =
        birdX + birdRadius > x &&
        birdX - birdRadius < x + width;

    // Check if ball is outside the vertical gap
    bool outsideGapY =
        birdY - birdRadius < gapY ||
        birdY + birdRadius > gapY + gapHeight;

    // Collision occurs if both conditions are true
    return insidePipeX && outsideGapY;
}

// Returns the x-position of the pipe
float Pipe::getX() const {
    return x;
}

// Sets the texture shared by all Pipe objects
void Pipe::setTexture(Texture2D tex) {
    sharedTexture = tex;
}