#include "Ball.h"
#include "resource.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Ball::Ball() 
    : x(0), y(0), vx(0), vy(0), radius(8), speed(BALL_SPEED), normalRadius(8),
      active(false), caught(false), catchOffsetX(0), maxX(800), maxY(600),
      brickThru(false), fireball(false), gravityBall(false),
      brickThruTimer(0), fireballTimer(0), gravityTimer(0) {
}

void Ball::Initialize(float startX, float startY, float r, float s, float gameWidth, float gameHeight) {
    x = startX;
    y = startY;
    radius = r;
    normalRadius = r;
    speed = s;
    vx = 0;
    vy = 0;
    active = true;
    caught = false;
    maxX = gameWidth;
    maxY = gameHeight;
    brickThru = false;
    fireball = false;
    gravityBall = false;
    brickThruTimer = 0;
    fireballTimer = 0;
    gravityTimer = 0;
}

void Ball::Update(float deltaTime) {
    if (!active || caught) return;
    
    // Update effect timers
    if (brickThruTimer > 0) {
        brickThruTimer -= deltaTime;
        if (brickThruTimer <= 0) {
            brickThru = false;
            brickThruTimer = 0;
        }
    }
    
    if (fireballTimer > 0) {
        fireballTimer -= deltaTime;
        if (fireballTimer <= 0) {
            fireball = false;
            fireballTimer = 0;
        }
    }
    
    if (gravityTimer > 0) {
        gravityTimer -= deltaTime;
        if (gravityTimer <= 0) {
            gravityBall = false;
            gravityTimer = 0;
        }
    }
    
    // Apply gravity if gravity ball is active
    if (gravityBall) {
        vy += 0.15f * deltaTime * 60.0f; // Gravity acceleration
    }
    
    x += vx * deltaTime * 60.0f;
    y += vy * deltaTime * 60.0f;
    
    // Enforce minimum horizontal velocity to prevent vertical bouncing (unless gravity ball)
    if (!gravityBall) {
        float minHorizontalSpeed = speed * 0.4f; // 40% minimum
        if (fabs(vx) < minHorizontalSpeed) {
            vx = (vx >= 0 ? minHorizontalSpeed : -minHorizontalSpeed);
            // Recalculate vy to maintain total speed
            float totalSpeed = sqrt(vx * vx + vy * vy);
            if (totalSpeed > 0) {
                float factor = speed / totalSpeed;
                vx *= factor;
                vy *= factor;
            }
        }
    }
    
    // Bounce off walls
    if (x - radius < 0) {
        x = radius;
        vx = fabs(vx); // Make it positive (bounce right)
    }
    if (x + radius > maxX) {
        x = maxX - radius;
        vx = -fabs(vx); // Make it negative (bounce left)
    }
    
    // Bounce off top
    if (y - radius < 0) {
        y = radius;
        vy = fabs(vy); // Make it positive (bounce down)
    }
    
    // Ball falls below screen (handled by game class)
    if (y - radius > maxY) {
        active = false;
    }
}

void Ball::Launch(float angle) {
    // Angle in degrees, convert to radians
    float radians = angle * (float)M_PI / 180.0f;
    vx = speed * sin(radians);
    vy = -speed * cos(radians);
    caught = false;
}

void Ball::SetVelocity(float velocityX, float velocityY) {
    vx = velocityX;
    vy = velocityY;
    
    // Normalize to maintain speed
    float magnitude = sqrt(vx * vx + vy * vy);
    if (magnitude > 0) {
        vx = (vx / magnitude) * speed;
        vy = (vy / magnitude) * speed;
    }
}

void Ball::Catch(float paddleX, float paddleWidth, float paddleY) {
    caught = true;
    float paddleCenter = paddleX + paddleWidth / 2.0f;
    catchOffsetX = x - paddleCenter;
    // Position ball on paddle
    x = paddleCenter + catchOffsetX;
    y = paddleY - radius;
    vx = 0;
    vy = 0;
}

void Ball::Release() {
    if (caught) {
        Launch(60); // Launch at 60 degrees (up and to the right)
        caught = false;
    }
}

void Ball::UpdateCaught(float paddleX, float paddleY) {
    if (caught) {
        x = paddleX + catchOffsetX;
        y = paddleY - radius;
    }
}

void Ball::EnableBrickThru(float duration) {
    brickThru = true;
    brickThruTimer = duration;
}

void Ball::EnableFireball(float duration) {
    fireball = true;
    fireballTimer = duration;
}

void Ball::EnableGravity(float duration) {
    gravityBall = true;
    gravityTimer = duration;
}

void Ball::DisableGravity() {
    gravityBall = false;
    gravityTimer = 0;
}

void Ball::ShrinkBall() {
    radius = normalRadius * 0.5f; // 50% of normal size
}

void Ball::EnlargeBall() {
    radius = normalRadius * 1.8f; // 180% of normal size
}

void Ball::ResetSize() {
    radius = normalRadius;
}
