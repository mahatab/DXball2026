#include "PowerUp.h"
#include "resource.h"

PowerUp::PowerUp() 
    : x(0), y(0), vy(2.0f), size(30), type(POWERUP_NONE), active(false) {
}

void PowerUp::Initialize(float posX, float posY, int powerUpType) {
    x = posX;
    y = posY;
    type = powerUpType;
    active = true;
    size = 30;
    vy = 2.0f;
}

void PowerUp::Update(float deltaTime) {
    if (!active) return;
    
    y += vy * deltaTime * 60.0f;
    
    // Deactivate if falls off screen
    if (y > GAME_AREA_HEIGHT) {
        active = false;
    }
}
