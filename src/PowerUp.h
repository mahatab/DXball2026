#ifndef POWERUP_H
#define POWERUP_H

#include "resource.h"

class PowerUp {
private:
    float x, y;
    float vy;
    float size;
    int type;
    bool active;
    float maxY;
    
public:
    PowerUp();
    
    void Initialize(float posX, float posY, int powerUpType, float maxHeight);
    void Update(float deltaTime);
    
    float GetX() const { return x; }
    float GetY() const { return y; }
    float GetSize() const { return size; }
    int GetType() const { return type; }
    bool IsActive() const { return active; }
    
    void SetActive(bool isActive) { active = isActive; }
};

#endif // POWERUP_H
