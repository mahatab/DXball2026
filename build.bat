@echo off
REM Build script for DX-Ball 2026 using MSVC (cl.exe)
REM Run this from Visual Studio Developer Command Prompt or after running vcvarsall.bat

echo Building DX-Ball 2026...

REM Create build directory
if not exist "build" mkdir build

REM Compile all source files
cl.exe /EHsc /std:c++17 /O2 /Fe:build\DXBall2026.exe ^
    src\main.cpp ^
    src\Game.cpp ^
    src\Graphics.cpp ^
    src\Input.cpp ^
    src\Audio.cpp ^
    src\Paddle.cpp ^
    src\Ball.cpp ^
    src\Brick.cpp ^
    src\PowerUp.cpp ^
    src\Level.cpp ^
    src\Menu.cpp ^
    src\Particle.cpp ^
    /link gdiplus.lib winmm.lib user32.lib gdi32.lib

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! Executable: build\DXBall2026.exe
    echo.
    echo Run the game with: build\DXBall2026.exe
) else (
    echo.
    echo Build failed with error code %ERRORLEVEL%
)

REM Clean up temporary files
del *.obj >nul 2>&1

pause
