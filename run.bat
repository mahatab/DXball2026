@echo off
REM Quick build and run script

call build.bat

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Starting game...
    build\DXBall2026.exe
)
