#include "Brick.h"

Brick::Brick() 
    : x(0), y(0), width(60), height(20), type(BRICK_STANDARD), 
      hits(1), destroyed(false), powerUpType(POWERUP_NONE) {
}

void Brick::Initialize(float posX, float posY, float w, float h, int brickType, int powerUp) {
    x = posX;
    y = posY;
    width = w;
    height = h;
    type = brickType;
    powerUpType = powerUp;
    destroyed = false;
    
    // Set hits based on type
    switch (type) {
        case BRICK_STANDARD:
            hits = 1;
            break;
        case BRICK_DOUBLE:
            hits = 2;
            break;
        case BRICK_TRIPLE:
            hits = 3;
            break;
        case BRICK_INDESTRUCTIBLE:
            hits = -1; // Indestructible
            break;
        case BRICK_EXPLOSIVE:
            hits = 1;
            break;
        case BRICK_POWERUP:
            hits = 1;
            break;
        default:
            hits = 1;
            break;
    }
}

bool Brick::Hit() {
    if (destroyed || type == BRICK_INDESTRUCTIBLE) {
        return false;
    }
    
    hits--;
    if (hits <= 0) {
        destroyed = true;
        return true; // Brick was destroyed
    }
    
    return false; // Brick still has hits remaining
}
