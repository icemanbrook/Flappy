#include "Ball.h"      // Includes the Ball class declaration

// Constructor: initializes the ball at given x and y position
Ball::Ball(float x, float y) {
    position = { x, y };   // Set initial position of the ball
    radius = 20;           // Set radius of the ball
    velocity = 0;          // Initial vertical velocity (stationary)
    gravity = 0.4f;        // Gravity force pulling the ball down
}

// Makes the ball move upward (flap action)
void Ball::flap() {
    velocity = -6.5f;      // Negative velocity pushes the ball upward
}

// Updates ball position every frame
void Ball::update() {
    velocity += gravity;   // Apply gravity to velocity
    position.y += velocity; // Move ball vertically based on velocity

    // Prevent the ball from going below the screen
    if (position.y + radius > GetScreenHeight()) {
        position.y = GetScreenHeight() - radius; // Place ball on ground
        velocity = 0;                            // Stop vertical movement
    }
}

// Draws the ball on the screen
void Ball::draw() {
    DrawCircleV(position, radius, YELLOW); // Draw filled yellow circle
}

// Returns the x-coordinate of the ball
float Ball::getX() const { 
    return position.x; 
}

// Returns the y-coordinate of the ball
float Ball::getY() const { 
    return position.y; 
}

// Returns the radius of the ball
float Ball::getRadius() const { 
    return radius; 
}
