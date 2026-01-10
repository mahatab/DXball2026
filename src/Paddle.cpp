#include "Paddle.h"
#include "resource.h"
#include <algorithm>

Paddle::Paddle() 
    : x(0), y(0), width(100), height(15), speed(PADDLE_SPEED), 
      normalWidth(100), hasLaser(false), canCatch(false), laserCooldown(0) {
}

void Paddle::Initialize(float startX, float startY, float w, float h) {
    x = startX;
    y = startY;
    width = w;
    height = h;
    normalWidth = w;
    hasLaser = false;
    canCatch = false;
    laserCooldown = 0;
}

void Paddle::Update(float deltaTime) {
    if (laserCooldown > 0) {
        laserCooldown -= deltaTime;
    }
    
    // Keep paddle in bounds
    if (x < 0) x = 0;
    if (x + width > GAME_AREA_WIDTH) x = GAME_AREA_WIDTH - width;
}

void Paddle::MoveLeft(float deltaTime) {
    x -= speed * deltaTime * 60.0f; // Normalize to 60 FPS
    if (x < 0) x = 0;
}

void Paddle::MoveRight(float deltaTime) {
    x += speed * deltaTime * 60.0f;
    if (x + width > GAME_AREA_WIDTH) x = GAME_AREA_WIDTH - width;
}

void Paddle::MoveTo(float posX) {
    x = posX - width / 2.0f;
    if (x < 0) x = 0;
    if (x + width > GAME_AREA_WIDTH) x = GAME_AREA_WIDTH - width;
}

void Paddle::Expand() {
    // Can expand up to 3 times from normal size
    width = (std::min)(width * 1.25f, normalWidth * 2.0f);
    if (width > 200.0f) width = 200.0f;
}

void Paddle::Shrink() {
    // Minimum size is 70% of normal
    width = (std::max)(width * 0.8f, normalWidth * 0.7f);
    if (width < 50.0f) width = 50.0f;
}

void Paddle::SuperShrink() {
    // Instantly shrink to minimum size
    width = (std::max)(normalWidth * 0.7f, 50.0f);
}

void Paddle::EnableLaser() {
    hasLaser = true;
}

void Paddle::EnableCatch() {
    canCatch = true;
}

void Paddle::ResetPowerUps() {
    width = normalWidth;
    hasLaser = false;
    canCatch = false;
}

void Paddle::FireLaser() {
    if (hasLaser && laserCooldown <= 0) {
        laserCooldown = 0.3f; // 300ms cooldown
        // Laser firing is handled by Game class
    }
}
