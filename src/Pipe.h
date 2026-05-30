#ifndef PIPE_H
#define PIPE_H

#include "raylib.h"   // Raylib library for graphics, textures, and utilities

// Pipe class represents an obstacle in the game
class Pipe {
private:
    float x;              // Horizontal position of the pipe
    float width;          // Width of the pipe
    float gapY;           // Vertical position where the gap starts
    float gapHeight;      // Height of the gap between top and bottom pipes
    float speed;          // Speed at which the pipe moves left
    static Texture2D sharedTexture; // Texture shared by all Pipe objects

public:
    // Constructor to initialize pipe position and movement speed
    Pipe(float startX, float speedValue);

    // Updates pipe position every frame
    void update();

    // Draws the pipe (textured or rectangle-based)
    void draw();

    // Checks whether the pipe has moved completely off the screen
    bool isOffScreen() const;

    // Checks collision between the ball and the pipe
    bool checkCollision(float birdX, float birdY, float birdRadius) const;

    // Returns the current x-position of the pipe
    float getX() const;

    // Sets the texture shared by all pipe objects
    static void setTexture(Texture2D tex);
};

#endif
