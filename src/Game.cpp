#include "Game.h"
#include "resource.h"
#include <cmath>
#include <algorithm>
#include <fstream>

Game::Game() 
    : graphics(nullptr), input(nullptr), audio(nullptr), hwnd(nullptr),
      state(STATE_MENU), currentLevel(1), lives(INITIAL_LIVES), score(0), highScore(0), resolutionIndex(0),
      gameWidth(800), gameHeight(600),
      ballLaunchDelay(0), ballLaunched(false), levelCompleteTimer(0), gameOverTimer(0),
      doublePointsTimer(0), fallingBricksActive(false) {
}

Game::~Game() {
    Shutdown();
}

bool Game::Initialize(HWND hwnd, Graphics_Engine* gfx, Input* inp, Audio* aud) {
    this->hwnd = hwnd;
    this->graphics = gfx;
    this->input = inp;
    this->audio = aud;
    
    // Get window size for dynamic scaling
    RECT rect;
    GetClientRect(hwnd, &rect);
    gameWidth = rect.right - rect.left;
    gameHeight = rect.bottom - rect.top;
    
    menu.Initialize();
    LoadHighScore();
    LoadSettings();
    
    return true;
}

void Game::Shutdown() {
    SaveHighScore();
}

void Game::Update(float deltaTime) {
    switch (state) {
        case STATE_MENU:
            UpdateMenu(deltaTime);
            break;
        case STATE_PLAYING:
            UpdatePlaying(deltaTime);
            break;
        case STATE_PAUSED:
            UpdatePaused(deltaTime);
            break;
        case STATE_LEVEL_COMPLETE:
            UpdateLevelComplete(deltaTime);
            break;
        case STATE_GAME_OVER:
            UpdateGameOver(deltaTime);
            break;
        case STATE_WIN:
            UpdateGameOver(deltaTime);
            break;
    }
}

void Game::Render() {
    graphics->BeginDraw();
    graphics->Clear(Color(10, 10, 30));
    
    switch (state) {
        case STATE_MENU:
            RenderMenu();
            break;
        case STATE_PLAYING:
            RenderPlaying();
            break;
        case STATE_PAUSED:
            RenderPlaying();
            RenderPaused();
            break;
        case STATE_LEVEL_COMPLETE:
            RenderPlaying();
            RenderLevelComplete();
            break;
        case STATE_GAME_OVER:
        case STATE_WIN:
            RenderGameOver();
            break;
    }
}

void Game::UpdateMenu(float deltaTime) {
    if (input->IsKeyPressed(VK_UP) || input->IsKeyPressed('W')) {
        menu.NavigateUp();
    }
    if (input->IsKeyPressed(VK_DOWN) || input->IsKeyPressed('S')) {
        menu.NavigateDown();
    }
    if (input->IsKeyPressed(VK_LEFT) || input->IsKeyPressed('A')) {
        menu.NavigateLeft();
    }
    if (input->IsKeyPressed(VK_RIGHT) || input->IsKeyPressed('D')) {
        menu.NavigateRight();
    }
    if (input->IsKeyPressed(VK_RETURN) || input->IsKeyPressed(VK_SPACE)) {
        int selected = menu.GetSelectedOption();
        
        if (menu.GetCurrentMenu() == MENU_MAIN) {
            switch (selected) {
                case 0: // Start Game
                    StartGame();
                    break;
                case 1: // Level Select
                    menu.SetMenu(MENU_LEVEL_SELECT);
                    break;
                case 2: // High Scores
                    menu.SetMenu(MENU_HIGH_SCORES);
                    break;
                case 3: // Options
                    menu.SetMenu(MENU_OPTIONS);
                    break;
                case 4: // Exit
                    PostMessage(hwnd, WM_CLOSE, 0, 0);
                    break;
            }
        } else if (menu.GetCurrentMenu() == MENU_LEVEL_SELECT) {
            if (selected == MAX_LEVELS) { // Back option (index 50 for 50 levels)
                menu.Back();
            } else {
                // Start at the selected level
                lives = INITIAL_LIVES;
                score = 0;
                state = STATE_PLAYING;
                StartLevel(selected + 1);
            }
        } else if (menu.GetCurrentMenu() == MENU_OPTIONS) {
            if (selected >= 0 && selected <= 3) { // Resolution options
                resolutionIndex = selected;
                SaveSettings();
                MessageBox(hwnd, L"Resolution saved! Please restart the game for changes to take effect.", L"Resolution Changed", MB_OK | MB_ICONINFORMATION);
            } else if (selected == 4) { // Back option
                menu.Back();
            }
        }
    }
    
    if (input->IsKeyPressed(VK_ESCAPE)) {
        menu.Back();
    }
}

void Game::UpdatePlaying(float deltaTime) {
    HandleInput(deltaTime);
    
    if (input->IsKeyPressed('P')) {
        PauseGame();
        return;
    }
    
    if (input->IsKeyPressed(VK_ESCAPE)) {
        ReturnToMenu();
        return;
    }
    
    // Update double points timer
    if (doublePointsTimer > 0) {
        doublePointsTimer -= deltaTime;
        if (doublePointsTimer < 0) doublePointsTimer = 0;
    }
    
    // Update paddle
    paddle.Update(deltaTime);
    
    // Update balls
    for (auto& ball : balls) {
        if (ball.IsActive()) {
            if (ball.IsCaught()) {
                ball.UpdateCaught(paddle.GetX() + paddle.GetWidth() / 2.0f, paddle.GetY());
            } else {
                ball.Update(deltaTime);
            }
        }
    }
    
    // Check collisions
    CheckCollisions();
    
    // Update power-ups
    for (auto& powerUp : powerUps) {
        if (powerUp.IsActive()) {
            powerUp.Update(deltaTime);
        }
    }
    CheckPowerUpCollection();
    
    // Update particles
    for (auto& particle : particles) {
        if (particle.IsActive()) {
            particle.Update(deltaTime);
        }
    }
    
    // Check if all balls are lost
    bool anyActiveBall = false;
    for (const auto& ball : balls) {
        if (ball.IsActive()) {
            anyActiveBall = true;
            break;
        }
    }
    
    if (!anyActiveBall && ballLaunched) {
        LoseLife();
    }
    
    // Check level complete
    if (level.GetDestructibleBrickCount() == 0 && state == STATE_PLAYING) {
        state = STATE_LEVEL_COMPLETE;
        levelCompleteTimer = 2.0f;
        audio->PlayLevelComplete();
    }
}

void Game::UpdatePaused(float deltaTime) {
    if (input->IsKeyPressed('P') || input->IsKeyPressed(VK_RETURN)) {
        ResumeGame();
    }
    if (input->IsKeyPressed(VK_ESCAPE)) {
        ReturnToMenu();
    }
}

void Game::UpdateLevelComplete(float deltaTime) {
    levelCompleteTimer -= deltaTime;
    if (levelCompleteTimer <= 0) {
        NextLevel();
    }
}

void Game::UpdateGameOver(float deltaTime) {
    gameOverTimer -= deltaTime;
    if (input->IsKeyPressed(VK_RETURN) || input->IsKeyPressed(VK_SPACE) || gameOverTimer <= 0) {
        ReturnToMenu();
    }
}

void Game::RenderMenu() {
    // Draw title
    graphics->DrawText(L"DX-BALL 2026", 250, 100, 48, Color(255, 100, 200, 255));
    
    int selected = menu.GetSelectedOption();
    
    // Special rendering for level select menu
    if (menu.GetCurrentMenu() == MENU_LEVEL_SELECT) {
        // Draw "Level Select" subtitle
        graphics->DrawText(L"Level Select", 300, 180, 32, Color(255, 150, 200, 255));
        
        if (selected == menu.GetMaxLevels()) {
            // "Back" option selected
            graphics->DrawRectangle(250, 280, 300, 80, Color(150, 100, 150, 255));
            graphics->DrawText(L"< Back >", 330, 300, 36, Color(255, 255, 255, 255));
        } else {
            // Level selected - show with left/right arrows
            std::wstring levelText = L"Level " + std::to_wstring(selected + 1);
            
            // Draw large level number box
            graphics->DrawRectangle(250, 250, 300, 120, Color(150, 100, 150, 255));
            graphics->DrawText(levelText, 290, 280, 48, Color(255, 255, 255, 255));
            
            // Draw navigation arrows
            graphics->DrawText(L"<", 200, 280, 48, Color(255, 255, 255, 200));
            graphics->DrawText(L">", 580, 280, 48, Color(255, 255, 255, 200));
        }
        
        // Draw controls hint
        graphics->DrawText(L"Use Arrow Keys or W/S to Navigate", 200, 420, 18, Color(255, 150, 150, 150));
        graphics->DrawText(L"Press ENTER or SPACE to Select", 210, 445, 18, Color(255, 150, 150, 150));
        graphics->DrawText(L"Press ESC to go Back", 260, 470, 18, Color(255, 150, 150, 150));
    } else {
        // Normal menu rendering for main/options menus
        const auto& options = menu.GetCurrentOptions();
        
        for (size_t i = 0; i < options.size(); i++) {
            Color color = (i == selected) ? Color(255, 255, 255, 255) : Color(255, 180, 180, 180);
            std::wstring wtext(options[i].begin(), options[i].end());
            
            float y = 250 + i * 40;
            if (i == selected) {
                // Highlight selected option
                graphics->DrawRectangle(200, y - 5, 400, 35, Color(150, 100, 150, 255));
                // Draw selector arrow
                graphics->DrawText(L">", 180, y, 24, Color(255, 255, 255, 100));
            }
            graphics->DrawText(wtext, 220, y, 24, color);
        }
        
        // Draw controls hint
        graphics->DrawText(L"Use Arrow Keys or W/S to Navigate", 200, 450, 18, Color(255, 150, 150, 150));
        graphics->DrawText(L"Press ENTER or SPACE to Select", 210, 475, 18, Color(255, 150, 150, 150));
    }
    
    // Draw high score
    std::wstring hsText = L"High Score: " + std::to_wstring(highScore);
    graphics->DrawText(hsText, 300, 520, 20, Color(255, 255, 215, 0));
}

void Game::RenderPlaying() {
    // Draw bricks
    for (const auto& brick : level.GetBricks()) {
        if (!brick.IsDestroyed()) {
            graphics->DrawBrick(brick.GetX(), brick.GetY(), brick.GetWidth(), brick.GetHeight(),
                              brick.GetType(), brick.GetHits(), brick.GetPowerUpType());
        }
    }
    
    // Draw paddle
    graphics->DrawPaddle(paddle.GetX(), paddle.GetY(), paddle.GetWidth(), paddle.GetHeight(),
                        paddle.HasLaser());
    
    // Draw balls
    for (const auto& ball : balls) {
        if (ball.IsActive()) {
            graphics->DrawBall(ball.GetX(), ball.GetY(), ball.GetRadius());
        }
    }
    
    // Draw power-ups
    for (const auto& powerUp : powerUps) {
        if (powerUp.IsActive()) {
            graphics->DrawPowerUp(powerUp.GetX(), powerUp.GetY(), powerUp.GetSize(), powerUp.GetType());
        }
    }
    
    // Draw particles
    for (const auto& particle : particles) {
        if (particle.IsActive()) {
            graphics->DrawParticle(particle.GetX(), particle.GetY(), particle.GetSize(),
                                 particle.GetColor(), particle.GetAlpha());
        }
    }
    
    // Draw UI
    RenderUI();
}

void Game::RenderPaused() {
    // Semi-transparent overlay
    graphics->DrawRectangle(0, 0, GAME_AREA_WIDTH, GAME_AREA_HEIGHT, Color(150, 0, 0, 0));
    
    graphics->DrawText(L"PAUSED", 300, 250, 48, Color(255, 255, 255, 255));
    graphics->DrawText(L"Press P to Resume", 250, 320, 24, Color(255, 200, 200, 200));
    graphics->DrawText(L"Press ESC for Menu", 240, 360, 24, Color(255, 200, 200, 200));
}

void Game::RenderLevelComplete() {
    graphics->DrawText(L"LEVEL COMPLETE!", 220, 250, 48, Color(255, 100, 255, 100));
    
    std::wstring bonusText = L"Score: " + std::to_wstring(score);
    graphics->DrawText(bonusText, 300, 320, 28, Color(255, 255, 255, 255));
}

void Game::RenderGameOver() {
    if (state == STATE_WIN) {
        graphics->DrawText(L"YOU WIN!", 270, 200, 56, Color(255, 255, 215, 0));
        graphics->DrawText(L"All Levels Complete!", 230, 280, 32, Color(255, 100, 255, 100));
    } else {
        graphics->DrawText(L"GAME OVER", 250, 200, 56, Color(255, 255, 50, 50));
    }
    
    std::wstring scoreText = L"Final Score: " + std::to_wstring(score);
    graphics->DrawText(scoreText, 270, 350, 28, Color(255, 255, 255, 255));
    
    std::wstring hsText = L"High Score: " + std::to_wstring(highScore);
    graphics->DrawText(hsText, 280, 390, 24, Color(255, 255, 215, 0));
    
    graphics->DrawText(L"Press ENTER to Continue", 220, 450, 20, Color(255, 180, 180, 180));
}

void Game::RenderUI() {
    // Lives
    std::wstring livesText = L"Lives: " + std::to_wstring(lives);
    graphics->DrawText(livesText, 20, 20, 20, Color(255, 255, 255, 255));
    
    // Score
    std::wstring scoreText = L"Score: " + std::to_wstring(score);
    graphics->DrawText(scoreText, 350, 20, 20, Color(255, 255, 255, 255));
    
    // Level
    std::wstring levelText = L"Level: " + std::to_wstring(currentLevel);
    graphics->DrawText(levelText, 680, 20, 20, Color(255, 255, 255, 255));
}

void Game::HandleInput(float deltaTime) {
    // Mouse control
    int mouseX = input->GetMouseX();
    paddle.MoveTo((float)mouseX);
    
    // Keyboard control
    if (input->IsKeyDown(VK_LEFT) || input->IsKeyDown('A')) {
        paddle.MoveLeft(deltaTime);
    }
    if (input->IsKeyDown(VK_RIGHT) || input->IsKeyDown('D')) {
        paddle.MoveRight(deltaTime);
    }
    
    // Launch ball
    if (input->IsKeyPressed(VK_SPACE) || input->IsMouseButtonPressed(0)) {
        for (auto& ball : balls) {
            if (ball.IsActive() && ball.IsCaught()) {
                ball.Release();
                ballLaunched = true;
            }
        }
        
        // Fire laser
        if (paddle.HasLaser()) {
            paddle.FireLaser();
            audio->PlayLaserFire();
        }
    }
}

void Game::CheckCollisions() {
    for (auto& ball : balls) {
        if (!ball.IsActive() || ball.IsCaught()) continue;
        
        // Paddle collision
        if (CheckBallPaddleCollision(ball)) {
            audio->PlayPaddleHit();
            
            if (paddle.CanCatch()) {
                ball.Catch(paddle.GetX(), paddle.GetWidth(), paddle.GetY());
            }
        }
        
        // Brick collision
        for (auto& brick : level.GetBricks()) {
            if (!brick.IsDestroyed() && CheckBallBrickCollision(ball, brick)) {
                audio->PlayBrickHit();
                
                if (brick.Hit()) {
                    // Brick destroyed
                    score += 10 * (brick.GetType() == BRICK_DOUBLE ? 2 : brick.GetType() == BRICK_TRIPLE ? 3 : 1);
                    
                    CreateExplosion(brick.GetX() + brick.GetWidth() / 2, 
                                  brick.GetY() + brick.GetHeight() / 2,
                                  Color(255, 255, 150, 100));
                    
                    // Spawn power-up
                    if (brick.GetPowerUpType() != POWERUP_NONE) {
                        SpawnPowerUp(brick.GetX() + brick.GetWidth() / 2,
                                   brick.GetY() + brick.GetHeight() / 2,
                                   brick.GetPowerUpType());
                    }
                    
                    // Explosive brick
                    if (brick.GetType() == BRICK_EXPLOSIVE) {
                        // Destroy nearby bricks
                        float ex = brick.GetX() + brick.GetWidth() / 2;
                        float ey = brick.GetY() + brick.GetHeight() / 2;
                        
                        for (auto& nearby : level.GetBricks()) {
                            if (!nearby.IsDestroyed() && !nearby.IsIndestructible()) {
                                float nx = nearby.GetX() + nearby.GetWidth() / 2;
                                float ny = nearby.GetY() + nearby.GetHeight() / 2;
                                float dist = sqrt((nx - ex) * (nx - ex) + (ny - ey) * (ny - ey));
                                
                                if (dist < 100) {
                                    nearby.Destroy();
                                    score += 5;
                                }
                            }
                        }
                    }
                }
                
                break; // Only one brick per frame
            }
        }
    }
}

bool Game::CheckBallPaddleCollision(Ball& ball) {
    float bx = ball.GetX();
    float by = ball.GetY();
    float br = ball.GetRadius();
    
    float px = paddle.GetX();
    float py = paddle.GetY();
    float pw = paddle.GetWidth();
    float ph = paddle.GetHeight();
    
    // Check if ball is moving downward and intersects paddle top surface only
    if (ball.GetVY() > 0 && by >= py - br && by <= py + ph / 2 &&
        bx + br >= px && bx - br <= px + pw) {
        
        // Natural physics-based reflection
        // Calculate offset from center (-1 to +1)
        float hitPos = (bx - (px + pw / 2.0f)) / (pw / 2.0f);
        
        // Add horizontal velocity based on hit position and paddle
        float bounceVX = ball.GetVX() + hitPos * paddle.GetWidth() * 0.05f;
        float bounceVY = -fabs(ball.GetVY()); // Reverse vertical, keep upward
        
        // Normalize to maintain speed
        float magnitude = sqrt(bounceVX * bounceVX + bounceVY * bounceVY);
        if (magnitude > 0) {
            bounceVX = (bounceVX / magnitude) * ball.GetSpeed();
            bounceVY = (bounceVY / magnitude) * ball.GetSpeed();
        }
        
        ball.SetVelocity(bounceVX, bounceVY);
        
        // Position ball just above paddle to prevent multiple bounces
        ball.SetY(py - br - 2);
        
        return true;
    }
    
    return false;
}

bool Game::CheckBallBrickCollision(Ball& ball, Brick& brick) {
    float bx = ball.GetX();
    float by = ball.GetY();
    float br = ball.GetRadius();
    
    float bkx = brick.GetX();
    float bky = brick.GetY();
    float bkw = brick.GetWidth();
    float bkh = brick.GetHeight();
    
    // Simple AABB collision
    if (bx + br >= bkx && bx - br <= bkx + bkw &&
        by + br >= bky && by - br <= bky + bkh) {
        
        // Determine which side was hit based on penetration depth
        float overlapLeft = (bx + br) - bkx;
        float overlapRight = (bkx + bkw) - (bx - br);
        float overlapTop = (by + br) - bky;
        float overlapBottom = (bkh + bky) - (by - br);
        
        float minOverlap = overlapLeft;
        if (overlapRight < minOverlap) minOverlap = overlapRight;
        if (overlapTop < minOverlap) minOverlap = overlapTop;
        if (overlapBottom < minOverlap) minOverlap = overlapBottom;
        
        // Bounce based on which side hit
        if (minOverlap == overlapLeft || minOverlap == overlapRight) {
            ball.ReverseX();
            // Add small random variation to prevent repeating patterns
            float newVX = ball.GetVX();
            float newVY = ball.GetVY() * (0.95f + (rand() % 10) * 0.01f);
            ball.SetVelocity(newVX, newVY);
        } else {
            ball.ReverseY();
            // Add small random variation
            float newVX = ball.GetVX() * (0.95f + (rand() % 10) * 0.01f);
            float newVY = ball.GetVY();
            ball.SetVelocity(newVX, newVY);
        }
        
        return true;
    }
    
    return false;
}

void Game::CheckPowerUpCollection() {
    float px = paddle.GetX();
    float py = paddle.GetY();
    float pw = paddle.GetWidth();
    float ph = paddle.GetHeight();
    
    for (auto& powerUp : powerUps) {
        if (!powerUp.IsActive()) continue;
        
        float pux = powerUp.GetX();
        float puy = powerUp.GetY();
        float pus = powerUp.GetSize();
        
        // Check collision with paddle
        if (pux >= px && pux <= px + pw &&
            puy + pus / 2 >= py && puy - pus / 2 <= py + ph) {
            
            ApplyPowerUp(powerUp.GetType());
            powerUp.SetActive(false);
            audio->PlayPowerUp();
        }
    }
}

void Game::ApplyPowerUp(int type) {
    switch (type) {
        // General Effects
        case POWERUP_KILL_PADDLE:
            LoseLife();
            break;
            
        case POWERUP_EXTRA_LIFE:
            lives = (std::min)(lives + 1, MAX_LIVES);
            paddle.ResetPowerUps(); // Remove laser/catch
            break;
            
        case POWERUP_LEVEL_WARP:
            NextLevel();
            break;
            
        case POWERUP_DOUBLE_POINTS:
            doublePointsTimer = 10.0f;
            break;
        
        // Ball Modifiers
        case POWERUP_BRICK_THRU:
            for (auto& ball : balls) {
                if (ball.IsActive()) {
                    ball.EnableBrickThru(15.0f);
                    if (ball.IsCaught()) ball.Release();
                }
            }
            break;
            
        case POWERUP_FIREBALL:
            for (auto& ball : balls) {
                if (ball.IsActive()) {
                    ball.EnableFireball(15.0f);
                    if (ball.IsCaught()) ball.Release();
                }
            }
            break;
            
        case POWERUP_FAST_BALL:
            for (auto& ball : balls) {
                if (ball.IsActive()) {
                    ball.SetSpeed(BALL_SPEED * 1.8f); // Speed value of 23
                    ball.DisableGravity();
                    if (ball.IsCaught()) ball.Release();
                }
            }
            break;
            
        case POWERUP_SLOW_BALL:
            for (auto& ball : balls) {
                if (ball.IsActive()) {
                    ball.SetSpeed(BALL_SPEED * 0.6f); // Minimum speed
                    ball.EnableBrickThru(0); // Cancel brick-thru
                    ball.EnableFireball(0);  // Cancel fireball
                    ball.DisableGravity();   // Cancel gravity
                    if (ball.IsCaught()) ball.Release();
                }
            }
            break;
            
        case POWERUP_SHRINK_BALL:
            for (auto& ball : balls) {
                if (ball.IsActive()) {
                    ball.ShrinkBall();
                    ball.DisableGravity();
                    if (ball.IsCaught()) ball.Release();
                }
            }
            break;
            
        case POWERUP_MEGA_BALL:
            for (auto& ball : balls) {
                if (ball.IsActive()) {
                    ball.EnlargeBall();
                    ball.DisableGravity();
                    if (ball.IsCaught()) ball.Release();
                }
            }
            break;
            
        case POWERUP_SPLIT_BALL:
            {
                std::vector<Ball> newBalls;
                for (auto& ball : balls) {
                    if (ball.IsActive()) {
                        // Split each active ball
                        AddBall(ball.GetX(), ball.GetY(), 30);
                        AddBall(ball.GetX(), ball.GetY(), -30);
                        if (ball.IsCaught()) ball.Release();
                    }
                }
            }
            break;
            
        case POWERUP_EIGHT_BALLS:
            if (!balls.empty()) {
                Ball& sourceBall = balls[0];
                float startX = sourceBall.GetX();
                float startY = sourceBall.GetY();
                
                // Release if caught
                if (sourceBall.IsCaught()) sourceBall.Release();
                
                // Create 8 balls in a circle pattern
                for (int i = 0; i < 8; i++) {
                    float angle = i * 45.0f; // 360/8 = 45 degrees
                    AddBall(startX, startY, angle);
                    // Set super speed temporarily
                    if (!balls.empty()) {
                        balls.back().SetSpeed(BALL_SPEED * 2.0f);
                    }
                }
            }
            break;
            
        case POWERUP_GRAVITY_BALL:
            for (auto& ball : balls) {
                if (ball.IsActive()) {
                    ball.EnableGravity(15.0f);
                }
            }
            break;
        
        // Paddle Modifiers
        case POWERUP_GRAB_PADDLE:
            paddle.EnableCatch();
            break;
            
        case POWERUP_LASER_PADDLE:
            paddle.EnableLaser();
            // Release caught balls
            for (auto& ball : balls) {
                if (ball.IsCaught()) ball.Release();
            }
            break;
            
        case POWERUP_EXPAND_PADDLE:
            paddle.Expand();
            // Release caught balls
            for (auto& ball : balls) {
                if (ball.IsCaught()) ball.Release();
            }
            break;
            
        case POWERUP_SHRINK_PADDLE:
            paddle.Shrink();
            // Release caught balls
            for (auto& ball : balls) {
                if (ball.IsCaught()) ball.Release();
            }
            break;
            
        case POWERUP_SUPER_SHRINK:
            paddle.SuperShrink();
            // Release caught balls
            for (auto& ball : balls) {
                if (ball.IsCaught()) ball.Release();
            }
            break;
        
        // Board Modifiers
        case POWERUP_FALLING_BRICKS:
            fallingBricksActive = true;
            break;
            
        case POWERUP_ZAP_BRICKS:
            // Convert invincible bricks to breakable
            for (auto& brick : level.GetBricks()) {
                if (brick.GetType() == BRICK_INDESTRUCTIBLE) {
                    brick.SetType(BRICK_STANDARD);
                }
                // Set multi-hit bricks to last stage (handled in Brick class)
            }
            break;
            
        case POWERUP_EXPAND_EXPLODING:
            // Expand explosive bricks by one in each direction
            {
                std::vector<Brick>& bricks = level.GetBricks();
                std::vector<int> explosiveIndices;
                
                // Find all explosive bricks
                for (size_t i = 0; i < bricks.size(); i++) {
                    if (bricks[i].GetType() == BRICK_EXPLOSIVE && !bricks[i].IsDestroyed()) {
                        explosiveIndices.push_back((int)i);
                    }
                }
                
                // Expand adjacent bricks
                // (This would require grid-based level system - simplified here)
            }
            break;
            
        case POWERUP_EXPLODE:
            // Detonate all explosive bricks
            for (auto& brick : level.GetBricks()) {
                if (brick.GetType() == BRICK_EXPLOSIVE && !brick.IsDestroyed()) {
                    brick.Hit();
                    CreateExplosion(brick.GetX() + brick.GetWidth() / 2,
                                  brick.GetY() + brick.GetHeight() / 2,
                                  Color(255, 255, 100, 50));
                }
            }
            break;
            
        case POWERUP_LIGHTNING:
            // Strike 1-3 random bricks
            {
                std::vector<Brick*> breakableBricks;
                for (auto& brick : level.GetBricks()) {
                    if (!brick.IsDestroyed() && brick.GetType() != BRICK_INDESTRUCTIBLE) {
                        breakableBricks.push_back(&brick);
                    }
                }
                
                if (!breakableBricks.empty()) {
                    int strikes = 1 + (rand() % 3); // 1 to 3 strikes
                    for (int i = 0; i < strikes && !breakableBricks.empty(); i++) {
                        int idx = rand() % breakableBricks.size();
                        breakableBricks[idx]->Hit();
                        CreateExplosion(breakableBricks[idx]->GetX() + breakableBricks[idx]->GetWidth() / 2,
                                      breakableBricks[idx]->GetY() + breakableBricks[idx]->GetHeight() / 2,
                                      Color(255, 255, 255, 100));
                        score += 8; // Lightning gives 8 points
                    }
                }
            }
            break;
    }
}

void Game::CreateExplosion(float x, float y, Color color) {
    for (int i = 0; i < 20; i++) {
        float angle = (float)(rand() % 360);
        float speed = 1.0f + (float)(rand() % 100) / 50.0f;
        float vx = speed * cos(angle * 3.14159f / 180.0f);
        float vy = speed * sin(angle * 3.14159f / 180.0f);
        
        Particle particle;
        particle.Initialize(x, y, vx, vy, 3.0f + (rand() % 5), color, 0.5f + (rand() % 100) / 200.0f);
        particles.push_back(particle);
    }
}

void Game::SpawnPowerUp(float x, float y, int type) {
    PowerUp powerUp;
    powerUp.Initialize(x, y, type);
    powerUps.push_back(powerUp);
}

void Game::AddBall(float x, float y, float angle) {
    Ball ball;
    ball.Initialize(x, y, 8, BALL_SPEED, gameWidth, gameHeight);
    ball.Launch(angle);
    balls.push_back(ball);
}

void Game::StartGame() {
    state = STATE_PLAYING;
    currentLevel = 1;
    lives = INITIAL_LIVES;
    score = 0;
    StartLevel(currentLevel);
}

void Game::StartLevel(int levelNum) {
    currentLevel = levelNum;
    level.SetGameDimensions(gameWidth, gameHeight);
    level.LoadLevel(levelNum);
    
    // Reset paddle
    paddle.Initialize(gameWidth / 2 - 50, gameHeight - 50, 100, 15, gameWidth);
    paddle.ResetPowerUps();
    
    // Reset balls
    balls.clear();
    Ball ball;
    ball.Initialize(gameWidth / 2, gameHeight - 70, 8, BALL_SPEED, gameWidth, gameHeight);
    ball.Catch(paddle.GetX(), paddle.GetWidth(), paddle.GetY());
    balls.push_back(ball);
    
    ballLaunched = false;
    ballLaunchDelay = 1.0f;
    
    // Clear power-ups and particles
    powerUps.clear();
    particles.clear();
    
    state = STATE_PLAYING;
}

void Game::NextLevel() {
    currentLevel++;
    if (currentLevel > MAX_LEVELS) {
        state = STATE_WIN;
        gameOverTimer = 5.0f;
        
        if (score > highScore) {
            highScore = score;
            SaveHighScore();
        }
    } else {
        StartLevel(currentLevel);
    }
}

void Game::LoseLife() {
    lives--;
    
    if (lives <= 0) {
        GameOver();
    } else {
        // Reset paddle to center
        float paddleCenterX = (gameWidth - paddle.GetWidth()) / 2.0f;
        paddle.SetX(paddleCenterX);
        
        // Reset ball
        balls.clear();
        Ball ball;
        ball.Initialize(gameWidth / 2, gameHeight - 70, 8, BALL_SPEED, gameWidth, gameHeight);
        ball.Catch(paddle.GetX(), paddle.GetWidth(), paddle.GetY());
        balls.push_back(ball);
        
        ballLaunched = false;
        paddle.ResetPowerUps();
    }
}

void Game::GameOver() {
    state = STATE_GAME_OVER;
    gameOverTimer = 5.0f;
    audio->PlayGameOver();
    
    if (score > highScore) {
        highScore = score;
        SaveHighScore();
    }
}

void Game::PauseGame() {
    if (state == STATE_PLAYING) {
        state = STATE_PAUSED;
    }
}

void Game::ResumeGame() {
    if (state == STATE_PAUSED) {
        state = STATE_PLAYING;
    }
}

void Game::ReturnToMenu() {
    state = STATE_MENU;
    menu.Reset();
}

void Game::LoadHighScore() {
    std::ifstream file("highscore.dat");
    if (file.is_open()) {
        file >> highScore;
        file.close();
    }
}

void Game::SaveHighScore() {
    std::ofstream file("highscore.dat");
    if (file.is_open()) {
        file << highScore;
        file.close();
    }
}

void Game::SaveSettings() {
    std::ofstream file("settings.dat");
    if (file.is_open()) {
        file << resolutionIndex;
        file.close();
    }
}

void Game::LoadSettings() {
    std::ifstream file("settings.dat");
    if (file.is_open()) {
        file >> resolutionIndex;
        file.close();
        if (resolutionIndex < 0 || resolutionIndex > 3) {
            resolutionIndex = 0;
        }
    } else {
        resolutionIndex = 0;
    }
}

void Game::GetResolution(int& width, int& height) const {
    switch (resolutionIndex) {
        case 0: width = 800; height = 600; break;
        case 1: width = 1280; height = 800; break;
        case 2: width = 1600; height = 900; break;
        case 3: width = 1920; height = 1080; break;
        default: width = 800; height = 600; break;
    }
}
