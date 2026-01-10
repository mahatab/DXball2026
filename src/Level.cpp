#include "Level.h"
#include "resource.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <vector>

Level::Level() : levelNumber(0), totalBricks(0), destructibleBricks(0), gameWidth(800), gameHeight(600) {
    srand((unsigned)time(nullptr));
}

void Level::SetGameDimensions(float width, float height) {
    gameWidth = width;
    gameHeight = height;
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
    
    // Randomly distribute power-ups across the game board
    int allPowerUps[] = {
        POWERUP_KILL_PADDLE, POWERUP_EXTRA_LIFE, POWERUP_LEVEL_WARP, POWERUP_DOUBLE_POINTS,
        POWERUP_BRICK_THRU, POWERUP_FIREBALL, POWERUP_FAST_BALL, POWERUP_SLOW_BALL,
        POWERUP_SHRINK_BALL, POWERUP_MEGA_BALL, POWERUP_SPLIT_BALL, POWERUP_EIGHT_BALLS,
        POWERUP_GRAVITY_BALL, POWERUP_GRAB_PADDLE, POWERUP_LASER_PADDLE, POWERUP_EXPAND_PADDLE,
        POWERUP_SHRINK_PADDLE, POWERUP_SUPER_SHRINK, POWERUP_FALLING_BRICKS, POWERUP_ZAP_BRICKS,
        POWERUP_EXPAND_EXPLODING, POWERUP_EXPLODE, POWERUP_LIGHTNING
    };
    
    int totalPowerUpTypes = 23;
    
    // Add explosive (dynamite) bricks - 10-15% of bricks
    if (bricks.size() > 0) {
        int explosiveCount = (int)(bricks.size() * 0.12f); // 12% explosive
        if (explosiveCount < 2) explosiveCount = 2; // Minimum 2
        
        std::vector<int> availableForExplosive;
        for (size_t i = 0; i < bricks.size(); i++) {
            if (bricks[i].GetType() == BRICK_STANDARD) {
                availableForExplosive.push_back(i);
            }
        }
        
        for (int i = 0; i < explosiveCount && !availableForExplosive.empty(); i++) {
            int randomIndex = rand() % availableForExplosive.size();
            int brickIndex = availableForExplosive[randomIndex];
            availableForExplosive.erase(availableForExplosive.begin() + randomIndex);
            
            bricks[brickIndex].Initialize(bricks[brickIndex].GetX(), bricks[brickIndex].GetY(), 
                                        bricks[brickIndex].GetWidth(), bricks[brickIndex].GetHeight(), 
                                        BRICK_EXPLOSIVE);
        }
    }
    
    // Randomly distribute power-ups - 20-30% of bricks should have power-ups
    if (bricks.size() > 0) {
        int powerUpCount = (int)(bricks.size() * 0.25f); // 25% of bricks have power-ups
        if (powerUpCount < 5) powerUpCount = 5; // Minimum 5 power-ups
        if (powerUpCount > (int)bricks.size()) powerUpCount = (int)bricks.size();
        
        // Create a list of available brick indices
        std::vector<int> availableBricks;
        for (size_t i = 0; i < bricks.size(); i++) {
            if (bricks[i].GetType() == BRICK_STANDARD) {
                availableBricks.push_back(i);
            }
        }
        
        // Randomly assign power-ups to bricks
        for (int i = 0; i < powerUpCount && !availableBricks.empty(); i++) {
            int randomIndex = rand() % availableBricks.size();
            int brickIndex = availableBricks[randomIndex];
            
            // Remove this brick from available list
            availableBricks.erase(availableBricks.begin() + randomIndex);
            
            // Assign a random power-up type
            int powerUpType = allPowerUps[rand() % totalPowerUpTypes];
            
            bricks[brickIndex].Initialize(bricks[brickIndex].GetX(), bricks[brickIndex].GetY(), 
                                        bricks[brickIndex].GetWidth(), bricks[brickIndex].GetHeight(), 
                                        BRICK_POWERUP, powerUpType);
        }
    }
}

void Level::Clear() {
    bricks.clear();
    totalBricks = 0;
    destructibleBricks = 0;
}

void Level::CreateDebugLevel(int powerUpType) {
    Clear();
    levelNumber = 0;
    levelName = "Debug Level - Power-up Test";
    
    // Create a simple grid of bricks, all with the selected power-up
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    int rows = 8;
    
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            Brick brick;
            float x = margin + col * (brickWidth + spacing);
            float y = 50 + row * (brickHeight + spacing);
            // All bricks are power-up bricks with the specified power-up type
            brick.Initialize(x, y, brickWidth, brickHeight, BRICK_POWERUP, powerUpType);
            bricks.push_back(brick);
            totalBricks++;
            destructibleBricks++;
        }
    }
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
    // Calculate brick dimensions based on game area
    int cols = 13; // Target number of columns
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    int rows = 6;
    
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            Brick brick;
            float x = margin + col * (brickWidth + spacing);
            float y = 50 + row * (brickHeight + spacing);
            brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
            bricks.push_back(brick);
        }
    }
}

// Pattern 2: Pyramid
void Level::CreatePattern2() {
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    int maxRows = 10;
    
    for (int row = 0; row < maxRows; row++) {
        int rowCols = cols - row;
        for (int col = 0; col < rowCols; col++) {
            Brick brick;
            float x = margin + (row * (brickWidth + spacing) / 2) + col * (brickWidth + spacing);
            float y = 50 + row * (brickHeight + spacing);
            brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
            bricks.push_back(brick);
        }
    }
}

// Pattern 3: Checkerboard
void Level::CreatePattern3() {
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    int rows = 8;
    
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if ((row + col) % 2 == 0) {
                Brick brick;
                float x = margin + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 4: Diamond
void Level::CreatePattern4() {
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    int centerRow = 5;
    int centerCol = cols / 2;
    int size = 6;
    
    for (int row = 0; row < 11; row++) {
        for (int col = 0; col < cols; col++) {
            int dr = abs(row - centerRow);
            int dc = abs(col - centerCol);
            if (dr + dc <= size) {
                Brick brick;
                float x = margin + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 5: Circles
void Level::CreatePattern5() {
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    float centerX = gameWidth / 2;
    float centerY = 150;
    float radius1 = 100;
    float radius2 = 180;
    
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < cols; col++) {
            float x = margin + col * (brickWidth + spacing);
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
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    
    // Left wall
    for (int row = 0; row < 12; row++) {
        Brick brick;
        float x = margin;
        float y = 50 + row * (brickHeight + spacing);
        brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
        bricks.push_back(brick);
    }
    
    // Right wall
    for (int row = 0; row < 12; row++) {
        Brick brick;
        float x = margin + (cols - 1) * (brickWidth + spacing);
        float y = 50 + row * (brickHeight + spacing);
        brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
        bricks.push_back(brick);
    }
    
    // Center blocks
    for (int row = 2; row < 10; row++) {
        for (int col = cols/4; col < cols*3/4; col++) {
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
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    
    // Create multiple small formations
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < cols; col++) {
            bool create = false;
            
            // Cross pattern
            if (col == cols/2 || row == 5) create = true;
            
            // Corners
            if ((row < 2 && col < 2) || (row < 2 && col > cols-3) ||
                (row > 7 && col < 2) || (row > 7 && col > cols-3)) {
                create = true;
            }
            
            if (create) {
                Brick brick;
                float x = margin + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 8: Spiral
void Level::CreatePattern8() {
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    
    // Create a simple rectangular spiral
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < cols; col++) {
            bool create = false;
            
            // Outer border
            if (row == 0 || row == 9 || col == 0 || col == cols-1) create = true;
            // Inner rectangles
            if (row >= 2 && row <= 7 && (col == 2 || col == cols-3)) create = true;
            if ((row == 2 || row == 7) && col >= 2 && col <= cols-3) create = true;
            // Innermost
            if (row >= 4 && row <= 5 && col >= 4 && col <= cols-5) create = true;
            
            if (create) {
                Brick brick;
                float x = margin + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 9: Cross
void Level::CreatePattern9() {
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < cols; col++) {
            // Vertical lines
            if (col == cols/4 || col == cols*3/4) {
                Brick brick;
                float x = margin + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
            // Horizontal lines
            if (row == 3 || row == 6) {
                Brick brick;
                float x = margin + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}

// Pattern 10: Random chaos
void Level::CreatePattern10() {
    int cols = 13;
    float margin = 40;
    float spacing = 2;
    float brickWidth = (gameWidth - 2 * margin - (cols - 1) * spacing) / cols;
    float brickHeight = 20;
    
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < cols; col++) {
            if (rand() % 100 < 60) { // 60% chance
                Brick brick;
                float x = margin + col * (brickWidth + spacing);
                float y = 50 + row * (brickHeight + spacing);
                brick.Initialize(x, y, brickWidth, brickHeight, BRICK_STANDARD);
                bricks.push_back(brick);
            }
        }
    }
}
