#ifndef BALL_H
#define BALL_H

#include "raylib.h"   // Raylib library for graphics and Vector2

// Ball class represents the player-controlled object
class Ball {
private:
    Vector2 position;   // Stores the (x, y) position of the ball
    float radius;       // Radius of the ball
    float velocity;     // Vertical velocity of the ball
    float gravity;      // Gravity force applied to the ball

public:
    // Constructor to initialize ball position
    Ball(float x, float y);

    // Gives an upward push to the ball when player presses a key
    void flap();

    // Updates ball position and applies gravity
    void update();

    // Draws the ball on the screen
    void draw();

    // Returns the x-coordinate of the ball
    float getX() const;

    // Returns the y-coordinate of the ball
    float getY() const;

    // Returns the radius of the ball
    float getRadius() const;
};

#endif