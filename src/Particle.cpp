#include "Particle.h"

Particle::Particle() 
    : x(0), y(0), vx(0), vy(0), size(5), color(Color(255, 255, 255, 255)), 
      life(1.0f), maxLife(1.0f), active(false) {
}

void Particle::Initialize(float posX, float posY, float velocityX, float velocityY, 
                         float particleSize, Color particleColor, float lifetime) {
    x = posX;
    y = posY;
    vx = velocityX;
    vy = velocityY;
    size = particleSize;
    color = particleColor;
    life = lifetime;
    maxLife = lifetime;
    active = true;
}

void Particle::Update(float deltaTime) {
    if (!active) return;
    
    x += vx * deltaTime * 60.0f;
    y += vy * deltaTime * 60.0f;
    
    life -= deltaTime;
    if (life <= 0) {
        active = false;
    }
}
