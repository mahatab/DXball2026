#include "Level.h"
#include "resource.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

Level::Level() : levelNumber(0), totalBricks(0), destructibleBricks(0) {
    srand((unsigned)time(nullptr));
}

void Level::LoadLevel(int number) {
    Clear();
    levelNumber = number;
    levelName = "Level " + std::to_string(number);
    GenerateLevel(number);
}

void Level::GenerateLevel(int number) {
    // Use different patterns based on level number
    int pattern = ((number - 1) % 10) + 1;
    
    switch (pattern) {
        case 1: CreatePattern1(); break;
        case 2: CreatePattern2(); break;
        case 3: CreatePattern3(); break;
        case 4: CreatePattern4(); break;
        case 5: CreatePattern5(); break;
        case 6: CreatePattern6(); break;
        case 7: CreatePattern7(); break;
        case 8: CreatePattern8(); break;
        case 9: CreatePattern9(); break;
        case 10: CreatePattern10(); break;
    }
    
    // Add difficulty based on level ranges
    if (number > 10) {
        // Add some double-hit bricks
        for (size_t i = 0; i < bricks.size() && i < 5; i++) {
            if (bricks[i].GetType() == BRICK_STANDARD) {
                bricks[i].Initialize(bricks[i].GetX(), bricks[i].GetY(), 
                                    bricks[i].GetWidth(), bricks[i].GetHeight(), 
                                    BRICK_DOUBLE);
            }
        }
    }
    
    if (number > 20) {
        // Add some triple-hit bricks
        for (size_t i = 0; i < bricks.size() && i < 3; i++) {
            if (bricks[i].GetType() == BRICK_DOUBLE) {
                bricks[i].Initialize(bricks[i].GetX(), bricks[i].GetY(), 
                                    bricks[i].GetWidth(), bricks[i].GetHeight(), 
                                    BRICK_TRIPLE);
            }
        }
    }
    
    if (number > 30) {
        // Add indestructible bricks
        for (size_t i = 0; i < bricks.size() && i < 2; i += 10) {
            bricks[i].Initialize(bricks[i].GetX(), bricks[i].GetY(), 
                               bricks[i].GetWidth(), bricks[i].GetHeight(), 
                               BRICK_INDESTRUCTIBLE);
        }
    }
    
    // Add power-up bricks randomly with proper spawn probabilities
    int powerUpCount = 3 + (number / 10);
    for (int i = 0; i < powerUpCount && i < (int)bricks.size(); i++) {
        int idx = rand() % bricks.size();
        if (bricks[idx].GetType() == BRICK_STANDARD) {
            // Weighted random selection based on DX-Ball spawn rates
            int roll = rand() % 100;
            int powerUpType = POWERUP_NONE;
            
            // Cumulative probability distribution
            if (roll < 10) powerUpType = POWERUP_KILL_PADDLE;          // 10%
            else if (roll < 18) powerUpType = POWERUP_FAST_BALL;       // 8%
            else if (roll < 26) powerUpType = POWERUP_SHRINK_BALL;     // 8%
            else if (roll < 34) powerUpType = POWERUP_SUPER_SHRINK;    // 8%
            else if (roll < 42) powerUpType = POWERUP_FALLING_BRICKS;  // 8%
            else if (roll < 46) powerUpType = POWERUP_SLOW_BALL;       // 4%
            else if (roll < 50) powerUpType = POWERUP_MEGA_BALL;       // 4%
            else if (roll < 54) powerUpType = POWERUP_SPLIT_BALL;      // 4%
            else if (roll < 58) powerUpType = POWERUP_GRAB_PADDLE;     // 4%
            else if (roll < 62) powerUpType = POWERUP_EXPAND_PADDLE;   // 4%
            else if (roll < 66) powerUpType = POWERUP_SHRINK_PADDLE;   // 4%
            else if (roll < 70) powerUpType = POWERUP_ZAP_BRICKS;      // 4%
            else if (roll < 74) powerUpType = POWERUP_EXPAND_EXPLODING;// 4%
            else if (roll < 78) powerUpType = POWERUP_EXPLODE;         // 4%
            else if (roll < 81) powerUpType = POWERUP_GRAVITY_BALL;    // 3%
            else if (roll < 83) powerUpType = POWERUP_DOUBLE_POINTS;   // 2%
            else if (roll < 85) powerUpType = POWERUP_BRICK_THRU;      // 2%
            else if (roll < 87) powerUpType = POWERUP_FIREBALL;        // 2%
            else if (roll < 89) powerUpType = POWERUP_EIGHT_BALLS;     // 2%
            else if (roll < 91) powerUpType = POWERUP_LASER_PADDLE;    // 2%
            else if (roll < 93) powerUpType = POWERUP_LIGHTNING;       // 2%
            else if (roll < 93.2f) powerUpType = POWERUP_EXTRA_LIFE;   // 0.2%
            else if (roll < 93.4f) powerUpType = POWERUP_LEVEL_WARP;   // 0.2%
            else powerUpType = POWERUP_EXPAND_PADDLE;                  // Remaining
            
            bricks[idx].Initialize(bricks[idx].GetX(), bricks[idx].GetY(), 
                                 bricks[idx].GetWidth(), bricks[idx].GetHeight(), 
                                 BRICK_POWERUP, powerUpType);
        }
    }
}

void Level::Clear() {
    bricks.clear();
    totalBricks = 0;
    destructibleBricks = 0;
}

int Level::GetDestructibleBrickCount() const {
    int count = 0;
    for (const auto& brick : bricks) {
        if (!brick.IsDestroyed() && !brick.IsIndestructible()) {
            count++;
        }
    }
    return count;
}

// Pattern 1: Simple rows
void Level::CreatePattern1() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    int rows = 6;
    int cols = 12;
    
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            Brick brick;
            float x = 40 + col * (brickWidth + spacing);
            float y = 50 + row * (brickHeight + spacing);
            brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
            bricks.push_back(brick);
        }
    }
}

// Pattern 2: Pyramid
void Level::CreatePattern2() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    int maxRows = 10;
    
    for (int row = 0; row < maxRows; row++) {
        int cols = 12 - row;
        for (int col = 0; col < cols; col++) {
            Brick brick;
            float x = 40 + (row * (brickWidth + spacing) / 2) + col * (brickWidth + spacing);
            float y = 50 + row * (brickHeight + spacing);
            brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
            bricks.push_back(brick);
        }
    }
}

// Pattern 3: Checkerboard
void Level::CreatePattern3() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    int rows = 8;
    int cols = 12;
    
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if ((row + col) % 2 == 0) {
                Brick brick;
                float x = 40 + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 4: Diamond
void Level::CreatePattern4() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    int centerRow = 5;
    int centerCol = 6;
    int size = 6;
    
    for (int row = 0; row < 11; row++) {
        for (int col = 0; col < 12; col++) {
            int dr = abs(row - centerRow);
            int dc = abs(col - centerCol);
            if (dr + dc <= size) {
                Brick brick;
                float x = 40 + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 5: Circles
void Level::CreatePattern5() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    float centerX = 400;
    float centerY = 150;
    float radius1 = 100;
    float radius2 = 180;
    
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 12; col++) {
            float x = 40 + col * (brickWidth + spacing);
            float y = 50 + row * (brickHeight + spacing);
            float bx = x + brickWidth / 2;
            float by = y + brickHeight / 2;
            float dist = sqrt((bx - centerX) * (bx - centerX) + (by - centerY) * (by - centerY));
            
            if ((dist >= radius1 && dist <= radius2) || dist <= 50) {
                Brick brick;
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 6: Walls
void Level::CreatePattern6() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    
    // Left wall
    for (int row = 0; row < 12; row++) {
        Brick brick;
        float x = 40;
        float y = 50 + row * (brickHeight + spacing);
        brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
        bricks.push_back(brick);
    }
    
    // Right wall
    for (int row = 0; row < 12; row++) {
        Brick brick;
        float x = 700;
        float y = 50 + row * (brickHeight + spacing);
        brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
        bricks.push_back(brick);
    }
    
    // Center blocks
    for (int row = 2; row < 10; row++) {
        for (int col = 3; col < 9; col++) {
            if (row % 2 == 0 || col % 2 == 1) {
                Brick brick;
                float x = 40 + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 7: Complex mixed
void Level::CreatePattern7() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    
    // Create multiple small formations
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 12; col++) {
            bool create = false;
            
            // Cross pattern
            if (col == 6 || row == 5) create = true;
            
            // Corners
            if ((row < 2 && col < 2) || (row < 2 && col > 9) ||
                (row > 7 && col < 2) || (row > 7 && col > 9)) {
                create = true;
            }
            
            if (create) {
                Brick brick;
                float x = 40 + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 8: Spiral
void Level::CreatePattern8() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    
    int pattern[10][12] = {
        {1,1,1,1,1,1,1,1,1,1,1,1},
        {0,0,0,0,0,0,0,0,0,0,0,1},
        {0,1,1,1,1,1,1,1,1,1,0,1},
        {0,1,0,0,0,0,0,0,0,1,0,1},
        {0,1,0,1,1,1,1,1,0,1,0,1},
        {0,1,0,1,0,0,0,1,0,1,0,1},
        {0,1,0,1,1,1,0,1,0,1,0,1},
        {0,1,0,0,0,0,0,1,0,1,0,1},
        {0,1,1,1,1,1,1,1,0,1,0,1},
        {0,0,0,0,0,0,0,0,0,1,1,1}
    };
    
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 12; col++) {
            if (pattern[row][col] == 1) {
                Brick brick;
                float x = 40 + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 9: Cross
void Level::CreatePattern9() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 12; col++) {
            // Vertical line
            if (col == 3 || col == 8) {
                Brick brick;
                float x = 40 + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
            // Horizontal line
            if (row == 3 || row == 6) {
                Brick brick;
                float x = 40 + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 10: Random chaos
void Level::CreatePattern10() {
    float brickWidth = 60;
    float brickHeight = 20;
    float spacing = 2;
    
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 12; col++) {
            if (rand() % 100 < 60) { // 60% chance
                Brick brick;
                float x = 40 + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}
