#ifndef GAME_H
#define GAME_H

#include "Graphics.h"
#include "Input.h"
#include "Audio.h"
#include "Paddle.h"
#include "Ball.h"
#include "Brick.h"
#include "PowerUp.h"
#include "Level.h"
#include "Menu.h"
#include "Particle.h"
#include <vector>
#include <windows.h>

enum GameState {
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_LEVEL_COMPLETE,
    STATE_GAME_OVER,
    STATE_WIN
};

class Game {
private:
    Graphics_Engine* graphics;
    Input* input;
    Audio* audio;
    
    GameState state;
    Menu menu;
    
    Paddle paddle;
    std::vector<Ball> balls;
    Level level;
    std::vector<PowerUp> powerUps;
    std::vector<Particle> particles;
    
    int currentLevel;
    int lives;
    int score;
    int highScore;
    int resolutionIndex;
    int gameWidth;
    int gameHeight;
    
    float ballLaunchDelay;
    bool ballLaunched;
    float levelCompleteTimer;
    float gameOverTimer;
    
    // Power-up effects
    float doublePointsTimer;
    bool fallingBricksActive;
    
    HWND hwnd;
    
public:
    Game();
    ~Game();
    
    bool Initialize(HWND hwnd, Graphics_Engine* gfx, Input* inp, Audio* aud);
    void Shutdown();
    
    void Update(float deltaTime);
    void Render();
    
    void StartGame();
    void StartLevel(int levelNum);
    void NextLevel();
    void LoseLife();
    void GameOver();
    void PauseGame();
    void ResumeGame();
    void ReturnToMenu();
    
    GameState GetState() const { return state; }
    
private:
    void UpdateMenu(float deltaTime);
    void UpdatePlaying(float deltaTime);
    void UpdatePaused(float deltaTime);
    void UpdateLevelComplete(float deltaTime);
    void UpdateGameOver(float deltaTime);
    
    void RenderMenu();
    void RenderPlaying();
    void RenderPaused();
    void RenderLevelComplete();
    void RenderGameOver();
    void RenderUI();
    
    void HandleInput(float deltaTime);
    void CheckCollisions();
    bool CheckBallPaddleCollision(Ball& ball);
    bool CheckBallBrickCollision(Ball& ball, Brick& brick);
    void CheckPowerUpCollection();
    void ApplyPowerUp(int type);
    void CreateExplosion(float x, float y, Color color);
    void SpawnPowerUp(float x, float y, int type);
    void AddBall(float x, float y, float angle);
    
    void LoadHighScore();
    void SaveHighScore();
    void SaveSettings();
    void LoadSettings();
    int GetResolutionIndex() const { return resolutionIndex; }
    void GetResolution(int& width, int& height) const;
};

#endif // GAME_H
