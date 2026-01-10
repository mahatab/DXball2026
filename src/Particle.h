#ifndef PARTICLE_H
#define PARTICLE_H

#include <windows.h>
#include <gdiplus.h>

using namespace Gdiplus;

class Particle {
private:
    float x, y;
    float vx, vy;
    float size;
    Color color;
    float life;
    float maxLife;
    bool active;
    
public:
    Particle();
    
    void Initialize(float posX, float posY, float velocityX, float velocityY, 
                   float particleSize, Color particleColor, float lifetime);
    void Update(float deltaTime);
    
    float GetX() const { return x; }
    float GetY() const { return y; }
    float GetSize() const { return size; }
    Color GetColor() const { return color; }
    float GetAlpha() const { return life / maxLife; }
    bool IsActive() const { return active; }
};

#endif // PARTICLE_H
