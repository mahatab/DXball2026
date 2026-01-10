# DX-Ball 2026 - Complete Clone

A full-featured clone of DX-Ball 2 brick breaker game built with Win32 API and GDI+.

## Features

- **50+ Unique Levels** - Progressive difficulty with varied brick patterns
- **Multiple Power-ups** - Expand paddle, multi-ball, laser, slow ball, catch ball, extra life, and more
- **Smooth Graphics** - GDI+ rendering with double buffering and animations
- **Sound Effects** - Audio feedback for all actions
- **High Score System** - Track your best performances
- **Full Menu System** - Main menu, level select, pause, game over
- **Multiple Brick Types** - Standard, multi-hit, indestructible, explosive, power-up containers
- **Mouse and Keyboard Controls** - Flexible input options

## Controls

- **Mouse** - Move paddle (primary control)
- **Arrow Keys** - Move paddle left/right
- **Space** - Launch ball / Activate laser
- **P** - Pause game
- **ESC** - Return to menu
- **Enter** - Confirm selections

## Building

### Requirements
- Windows 10/11
- Visual Studio 2019+ or MinGW-w64
- Windows SDK

### Visual Studio
1. Open `DXBall2026.sln`
2. Build Solution (Ctrl+Shift+B)
3. Run (F5)

### MinGW (Command Line)
```bash
g++ -o DXBall2026.exe src/*.cpp -lgdiplus -lwinmm -lmsimg32 -mwindows -std=c++17 -O2
```

## Project Structure

```
DXball2026/
├── src/
│   ├── main.cpp              # Entry point, window creation
│   ├── Game.cpp/h            # Core game engine
│   ├── Graphics.cpp/h        # GDI+ rendering engine
│   ├── Input.cpp/h           # Input handling
│   ├── Audio.cpp/h           # Sound system
│   ├── Paddle.cpp/h          # Player paddle
│   ├── Ball.cpp/h            # Ball physics
│   ├── Brick.cpp/h           # Brick objects
│   ├── PowerUp.cpp/h         # Power-up system
│   ├── Level.cpp/h           # Level management
│   ├── Menu.cpp/h            # Menu system
│   ├── Particle.cpp/h        # Visual effects
│   └── resource.h            # Resource definitions
├── assets/
│   ├── levels/               # Level definitions
│   ├── sprites/              # Graphics (to be added)
│   └── sounds/               # Audio files (to be added)
├── README.md
└── Makefile
```

## Gameplay

Break all bricks to complete each level. Catch power-ups to enhance your paddle and abilities. Don't let the ball fall below the paddle or you lose a life. Complete all 50 levels to win!

## License

MIT License - Free to use and modify

## Credits

Inspired by the classic DX-Ball 2 by Longbow Digital Arts
Built in 2026 as a tribute to the original
