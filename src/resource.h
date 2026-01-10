#ifndef RESOURCE_H
#define RESOURCE_H

// Application Info
#define APP_NAME "DX-Ball 2026"
#define APP_VERSION "1.0.0"

// Window Settings
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define GAME_AREA_WIDTH 800
#define GAME_AREA_HEIGHT 600

// Game Constants
#define FPS 60
#define FRAME_TIME (1000 / FPS)

// Colors
#define GAME_COLOR_BACKGROUND RGB(10, 10, 30)
#define GAME_COLOR_PADDLE RGB(100, 150, 255)
#define GAME_COLOR_BALL RGB(255, 255, 255)
#define GAME_COLOR_TEXT RGB(255, 255, 255)

// Gameplay
#define MAX_LIVES 5
#define INITIAL_LIVES 3
#define BALL_SPEED 7.0f
#define PADDLE_SPEED 8.0f

// Levels
#define MAX_LEVELS 50

// Power-up Types (Based on DX-Ball 2 guide)
enum PowerUpType {
    POWERUP_NONE = 0,
    
    // General Effects
    POWERUP_KILL_PADDLE,      // Lose a life (-10% spawn)
    POWERUP_EXTRA_LIFE,       // Extra life (0.2% spawn)
    POWERUP_LEVEL_WARP,       // Skip to next level (0.2% spawn)
    POWERUP_DOUBLE_POINTS,    // 2x points for 10 seconds (2% spawn)
    
    // Ball Modifiers
    POWERUP_BRICK_THRU,       // Ball passes through all bricks (2% spawn)
    POWERUP_FIREBALL,         // Ball explodes bricks (2% spawn)
    POWERUP_FAST_BALL,        // Speed up ball (8% spawn)
    POWERUP_SLOW_BALL,        // Slow down ball (4% spawn)
    POWERUP_SHRINK_BALL,      // Shrink ball, +50% points (8% spawn)
    POWERUP_MEGA_BALL,        // Enlarge ball (4% spawn)
    POWERUP_SPLIT_BALL,       // Split into 2 balls (4% spawn)
    POWERUP_EIGHT_BALLS,      // Turn 1 ball into 8 (2% spawn)
    POWERUP_GRAVITY_BALL,     // Ball affected by gravity (3% spawn)
    
    // Paddle Modifiers
    POWERUP_GRAB_PADDLE,      // Catch and release balls (4% spawn)
    POWERUP_LASER_PADDLE,     // Fire lasers (2% spawn)
    POWERUP_EXPAND_PADDLE,    // Enlarge paddle (4% spawn)
    POWERUP_SHRINK_PADDLE,    // Shrink paddle (4% spawn)
    POWERUP_SUPER_SHRINK,     // Shrink to minimum (8% spawn)
    
    // Board Modifiers
    POWERUP_FALLING_BRICKS,   // Bricks fall down (8% spawn)
    POWERUP_ZAP_BRICKS,       // Remove invincible bricks (4% spawn)
    POWERUP_EXPAND_EXPLODING, // Grow explosive bricks (4% spawn)
    POWERUP_EXPLODE,          // Detonate all explosive bricks (4% spawn)
    POWERUP_LIGHTNING,        // Lightning strikes 1-3 bricks (2% spawn)
    
    POWERUP_MAX
};

// Brick Types
enum BrickType {
    BRICK_NONE = 0,
    BRICK_STANDARD,
    BRICK_DOUBLE,
    BRICK_TRIPLE,
    BRICK_INDESTRUCTIBLE,
    BRICK_EXPLOSIVE,
    BRICK_POWERUP
};

#endif // RESOURCE_H
