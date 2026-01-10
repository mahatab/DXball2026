#ifndef PADDLE_H
#define PADDLE_H

#include <windows.h>

class Paddle {
private:
    float x, y;
    float width, height;
    float speed;
    float normalWidth;
    bool hasLaser;
    bool canCatch;
    float laserCooldown;
    float maxX; // Game area width boundary
    
public:
    Paddle();
    
    void Initialize(float startX, float startY, float w, float h, float gameWidth = 800);
    void Update(float deltaTime);
    void MoveLeft(float deltaTime);
    void MoveRight(float deltaTime);
    void MoveTo(float posX);
    void Expand();
    void Shrink();
    void SuperShrink();
    void EnableLaser();
    void EnableCatch();
    void ResetPowerUps();
    void FireLaser();
    
    float GetX() const { return x; }
    float GetY() const { return y; }
    float GetWidth() const { return width; }
    float GetHeight() const { return height; }
    bool HasLaser() const { return hasLaser; }
    bool CanCatch() const { return canCatch; }
    
    void SetX(float newX) { x = newX; }
};

#endif // PADDLE_H
