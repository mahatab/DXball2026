#ifndef BRICK_H
#define BRICK_H

#include "resource.h"

class Brick {
private:
    float x, y;
    float width, height;
    int type;
    int hits;
    bool destroyed;
    int powerUpType;
    
public:
    Brick();
    
    void Initialize(float posX, float posY, float w, float h, int brickType, int powerUp = POWERUP_NONE);
    bool Hit();
    void Destroy() { destroyed = true; }
    void SetType(int newType) { type = newType; }
    
    float GetX() const { return x; }
    float GetY() const { return y; }
    float GetWidth() const { return width; }
    float GetHeight() const { return height; }
    int GetType() const { return type; }
    int GetHits() const { return hits; }
    bool IsDestroyed() const { return destroyed; }
    int GetPowerUpType() const { return powerUpType; }
    bool IsIndestructible() const { return type == BRICK_INDESTRUCTIBLE; }
};

#endif // BRICK_H
