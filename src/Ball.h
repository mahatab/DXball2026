#ifndef BALL_H
#define BALL_H

#include <windows.h>

class Ball {
private:
    float x, y;
    float vx, vy;
    float radius;
    float speed;
    float normalRadius;
    bool active;
    bool caught;
    float catchOffsetX;
    float maxX, maxY; // Game area boundaries
    
    // Ball effect modifiers
    bool brickThru;
    bool fireball;
    bool gravityBall;
    float brickThruTimer;
    float fireballTimer;
    float gravityTimer;
    
public:
    Ball();
    
    void Initialize(float startX, float startY, float r, float s, float gameWidth = 800, float gameHeight = 600);
    void Update(float deltaTime);
    void Launch(float angle);
    void SetVelocity(float velocityX, float velocityY);
    void ReverseX() { vx = -vx; }
    void ReverseY() { vy = -vy; }
    void SetSpeed(float newSpeed) { speed = newSpeed; }
    void Catch(float paddleX, float paddleWidth, float paddleY);
    void Release();
    
    // Ball modifiers
    void EnableBrickThru(float duration = 15.0f);
    void EnableFireball(float duration = 15.0f);
    void EnableGravity(float duration = 15.0f);
    void DisableGravity();
    void ShrinkBall();
    void EnlargeBall();
    void ResetSize();
    
    float GetX() const { return x; }
    float GetY() const { return y; }
    float GetVX() const { return vx; }
    float GetVY() const { return vy; }
    float GetRadius() const { return radius; }
    float GetSpeed() const { return speed; }
    bool IsActive() const { return active; }
    bool IsCaught() const { return caught; }
    bool IsBrickThru() const { return brickThru; }
    bool IsFireball() const { return fireball; }
    bool IsGravityBall() const { return gravityBall; }
    
    void SetX(float newX) { x = newX; }
    void SetY(float newY) { y = newY; }
    void SetActive(bool isActive) { active = isActive; }
    void UpdateCaught(float paddleX, float paddleY);
};

#endif // BALL_H
