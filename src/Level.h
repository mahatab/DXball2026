#ifndef LEVEL_H
#define LEVEL_H

#include "Brick.h"
#include <vector>
#include <string>

class Level {
private:
    std::vector<Brick> bricks;
    int levelNumber;
    std::string levelName;
    int totalBricks;
    int destructibleBricks;
    float gameWidth;
    float gameHeight;
    
public:
    Level();
    
    void SetGameDimensions(float width, float height);
    void LoadLevel(int number);
    void GenerateLevel(int number);
    void CreateDebugLevel(int powerUpType);
    void Clear();
    
    std::vector<Brick>& GetBricks() { return bricks; }
    int GetLevelNumber() const { return levelNumber; }
    std::string GetLevelName() const { return levelName; }
    int GetDestructibleBrickCount() const;
    
private:
    void CreatePattern1();  // Simple rows
    void CreatePattern2();  // Pyramid
    void CreatePattern3();  // Checkerboard
    void CreatePattern4();  // Diamond
    void CreatePattern5();  // Circles
    void CreatePattern6();  // Walls
    void CreatePattern7();  // Complex mixed
    void CreatePattern8();  // Spiral
    void CreatePattern9();  // Cross
    void CreatePattern10(); // Random chaos
};

#endif // LEVEL_H
