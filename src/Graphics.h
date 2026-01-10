#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <windows.h>
#include <gdiplus.h>
#include <string>
#include <vector>

using namespace Gdiplus;

class Graphics_Engine {
private:
    HWND hwnd;
    HDC hdcMem;
    HBITMAP hbmMem;
    HBITMAP hbmOld;
    Gdiplus::Graphics* graphics;
    GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    int width, height;
    float animationTime;
    Gdiplus::Image* extraLifeImage;
    Gdiplus::Image* eightBallsImage;

public:
    Graphics_Engine();
    ~Graphics_Engine();
    
    bool Initialize(HWND hwnd, int width, int height);
    void Shutdown();
    void BeginDraw();
    void EndDraw(HDC hdc);
    void Clear(Color color);
    void Update(float deltaTime);
    
    // Drawing functions
    void DrawRectangle(float x, float y, float width, float height, Color color, bool filled = true);
    void DrawCircle(float x, float y, float radius, Color color, bool filled = true);
    void DrawText(const std::wstring& text, float x, float y, int size, Color color);
    void DrawLine(float x1, float y1, float x2, float y2, Color color, float width = 1.0f);
    void DrawGradientRect(float x, float y, float width, float height, Color color1, Color color2);
    void DrawBrick(float x, float y, float width, float height, int type, int hits, int powerUpType = 0);
    void DrawPaddle(float x, float y, float width, float height, bool hasLaser);
    void DrawBall(float x, float y, float radius, bool isFireball = false, bool isBrickThru = false, bool isGravity = false);
    void DrawPowerUp(float x, float y, float size, int type);
    void DrawParticle(float x, float y, float size, Color color, float alpha);
    
    Gdiplus::Graphics* GetGraphics() { return graphics; }
};

#endif // GRAPHICS_H
