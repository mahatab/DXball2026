#include "Graphics.h"
#include "resource.h"
#include <algorithm>
#include <cmath>

#pragma comment(lib, "gdiplus.lib")

Graphics_Engine::Graphics_Engine() 
    : hwnd(nullptr), hdcMem(nullptr), hbmMem(nullptr), hbmOld(nullptr), 
      graphics(nullptr), gdiplusToken(0), width(0), height(0), animationTime(0.0f), extraLifeImage(nullptr), eightBallsImage(nullptr) {
}

Graphics_Engine::~Graphics_Engine() {
    Shutdown();
}

bool Graphics_Engine::Initialize(HWND hwnd, int width, int height) {
    this->hwnd = hwnd;
    this->width = width;
    this->height = height;
    
    // Initialize GDI+
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);
    
    // Create memory DC for double buffering
    HDC hdc = GetDC(hwnd);
    hdcMem = CreateCompatibleDC(hdc);
    hbmMem = CreateCompatibleBitmap(hdc, width, height);
    hbmOld = (HBITMAP)SelectObject(hdcMem, hbmMem);
    ReleaseDC(hwnd, hdc);
    
    // Create GDI+ graphics object
    graphics = new Gdiplus::Graphics(hdcMem);
    graphics->SetSmoothingMode(SmoothingModeAntiAlias);
    graphics->SetTextRenderingHint(TextRenderingHintAntiAlias);
    
    // Load extra life image - get path relative to executable
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    std::wstring exeDir(exePath);
    size_t lastSlash = exeDir.find_last_of(L"\\/");
    if (lastSlash != std::wstring::npos) {
        exeDir = exeDir.substr(0, lastSlash);
    }
    
    // Try loading from ../resources (since exe is in build folder)
    std::wstring imagePath = exeDir + L"\\..\\resources\\extra_life.png";
    extraLifeImage = Gdiplus::Image::FromFile(imagePath.c_str());
    if (!extraLifeImage || extraLifeImage->GetLastStatus() != Ok) {
        // Try loading from current directory
        if (extraLifeImage) {
            delete extraLifeImage;
            extraLifeImage = nullptr;
        }
        extraLifeImage = Gdiplus::Image::FromFile(L"resources\\extra_life.png");
        if (!extraLifeImage || extraLifeImage->GetLastStatus() != Ok) {
            // Image failed to load, continue without it
            if (extraLifeImage) {
                delete extraLifeImage;
                extraLifeImage = nullptr;
            }
        }
    }
    
    // Load eight balls image
    imagePath = exeDir + L"\\..\\resources\\eight_balls.png";
    eightBallsImage = Gdiplus::Image::FromFile(imagePath.c_str());
    if (!eightBallsImage || eightBallsImage->GetLastStatus() != Ok) {
        // Try loading from current directory
        if (eightBallsImage) {
            delete eightBallsImage;
            eightBallsImage = nullptr;
        }
        eightBallsImage = Gdiplus::Image::FromFile(L"resources\\eight_balls.png");
        if (!eightBallsImage || eightBallsImage->GetLastStatus() != Ok) {
            if (eightBallsImage) {
                delete eightBallsImage;
                eightBallsImage = nullptr;
            }
        }
    }
    
    return true;
}

void Graphics_Engine::Shutdown() {
    if (eightBallsImage) {
        delete eightBallsImage;
        eightBallsImage = nullptr;
    }
    if (extraLifeImage) {
        delete extraLifeImage;
        extraLifeImage = nullptr;
    }
    if (graphics) {
        delete graphics;
        graphics = nullptr;
    }
    
    if (hdcMem) {
        SelectObject(hdcMem, hbmOld);
        DeleteObject(hbmMem);
        DeleteDC(hdcMem);
    }
    
    if (gdiplusToken) {
        GdiplusShutdown(gdiplusToken);
        gdiplusToken = 0;
    }
}

void Graphics_Engine::BeginDraw() {
    // Clear is called separately
}

void Graphics_Engine::EndDraw(HDC hdc) {
    // Copy memory DC to screen
    BitBlt(hdc, 0, 0, width, height, hdcMem, 0, 0, SRCCOPY);
}

void Graphics_Engine::Clear(Color color) {
    SolidBrush brush(color);
    graphics->FillRectangle(&brush, 0, 0, width, height);
}

void Graphics_Engine::Update(float deltaTime) {
    animationTime += deltaTime;
    if (animationTime > 100.0f) {
        animationTime = 0.0f;
    }
}

void Graphics_Engine::DrawRectangle(float x, float y, float w, float h, Color color, bool filled) {
    if (filled) {
        SolidBrush brush(color);
        graphics->FillRectangle(&brush, x, y, w, h);
    } else {
        Pen pen(color, 2.0f);
        graphics->DrawRectangle(&pen, x, y, w, h);
    }
}

void Graphics_Engine::DrawCircle(float x, float y, float radius, Color color, bool filled) {
    if (filled) {
        SolidBrush brush(color);
        graphics->FillEllipse(&brush, x - radius, y - radius, radius * 2, radius * 2);
    } else {
        Pen pen(color, 2.0f);
        graphics->DrawEllipse(&pen, x - radius, y - radius, radius * 2, radius * 2);
    }
}

void Graphics_Engine::DrawText(const std::wstring& text, float x, float y, int size, Color color) {
    FontFamily fontFamily(L"Arial");
    Gdiplus::Font font(&fontFamily, (REAL)size, FontStyleBold, UnitPixel);
    SolidBrush brush(color);
    graphics->DrawString(text.c_str(), -1, &font, PointF(x, y), &brush);
}

void Graphics_Engine::DrawLine(float x1, float y1, float x2, float y2, Color color, float w) {
    Pen pen(color, w);
    graphics->DrawLine(&pen, x1, y1, x2, y2);
}

void Graphics_Engine::DrawGradientRect(float x, float y, float w, float h, Color color1, Color color2) {
    LinearGradientBrush brush(
        PointF(x, y), 
        PointF(x, y + h), 
        color1, 
        color2
    );
    graphics->FillRectangle(&brush, x, y, w, h);
}

void Graphics_Engine::DrawBrick(float x, float y, float w, float h, int type, int hits, int powerUpType) {
    Color colors[] = {
        Color(0, 0, 0),              // NONE
        Color(255, 80, 120, 255),    // STANDARD (blue)
        Color(255, 255, 180, 80),    // DOUBLE (orange)
        Color(255, 255, 80, 80),     // TRIPLE (red)
        Color(255, 100, 100, 100),   // INDESTRUCTIBLE (gray)
        Color(255, 255, 140, 0),     // EXPLOSIVE (orange glow)
        Color(255, 80, 255, 80)      // POWERUP (green) - default
    };
    
    // Power-up specific colors (27 unique colors)
    Color powerUpColors[] = {
        Color(255, 200, 200, 200),   // 0: NONE
        Color(255, 150, 0, 0),       // 1: KILL_PADDLE (dark red)
        Color(255, 0, 255, 100),     // 2: EXTRA_LIFE (cyan)
        Color(255, 255, 0, 255),     // 3: LEVEL_WARP (magenta)
        Color(255, 255, 215, 0),     // 4: DOUBLE_POINTS (gold)
        Color(255, 100, 255, 255),   // 5: BRICK_THRU (light blue)
        Color(255, 255, 69, 0),      // 6: FIREBALL (orange-red)
        Color(255, 255, 100, 100),   // 7: FAST_BALL (light red)
        Color(255, 100, 100, 255),   // 8: SLOW_BALL (light blue)
        Color(255, 200, 150, 255),   // 9: SHRINK_BALL (lavender)
        Color(255, 0, 255, 0),       // 10: MEGA_BALL (lime)
        Color(255, 255, 255, 100),   // 11: SPLIT_BALL (light yellow)
        Color(255, 255, 200, 0),     // 12: EIGHT_BALLS (orange)
        Color(255, 128, 0, 128),     // 13: GRAVITY_BALL (purple)
        Color(255, 0, 200, 100),     // 14: GRAB_PADDLE (teal)
        Color(255, 255, 0, 0),       // 15: LASER_PADDLE (red)
        Color(255, 50, 255, 50),     // 16: EXPAND_PADDLE (bright green)
        Color(255, 255, 150, 150),   // 17: SHRINK_PADDLE (pink)
        Color(255, 150, 100, 100),   // 18: SUPER_SHRINK (dull red)
        Color(255, 100, 50, 150),    // 19: FALLING_BRICKS (purple-brown)
        Color(255, 255, 255, 255),   // 20: ZAP_BRICKS (white)
        Color(255, 200, 100, 255),   // 21: EXPAND_EXPLODING (violet)
        Color(255, 255, 50, 50),     // 22: EXPLODE (bright red)
        Color(255, 200, 200, 255)    // 23: LIGHTNING (light purple)
    };
    
    // Power-up names
    const wchar_t* powerUpNames[] = {
        L"None",
        L"Kill",
        L"Life",
        L"Warp",
        L"x2",
        L"Thru",
        L"Fire",
        L"Fast",
        L"Slow",
        L"Shrink",
        L"Mega",
        L"Split",
        L"x8",
        L"Grav",
        L"Grab",
        L"Laser",
        L"Big",
        L"Small",
        L"Tiny",
        L"Fall",
        L"Zap",
        L"Boom+",
        L"BOOM",
        L"Zap"
    };
    
    if (type < 0 || type >= 7) type = 1;
    
    Color mainColor = colors[type];
    
    // Use power-up specific color for BRICK_POWERUP type
    if (type == BRICK_POWERUP && powerUpType > 0 && powerUpType < 24) {
        mainColor = powerUpColors[powerUpType];
    }
    
    // Draw animated glow effect for explosive bricks
    if (type == BRICK_EXPLOSIVE) {
        // Pulsing animation using sine wave
        float pulseIntensity = (sin(animationTime * 5.0f) + 1.0f) / 2.0f;
        
        for (int i = 3; i > 0; i--) {
            float glowExpand = i * (3.0f + pulseIntensity * 2.0f);
            int baseAlpha = 40 / i;
            int alpha = (int)(baseAlpha * (0.7f + pulseIntensity * 0.3f));
            Color glowColor = Color(alpha, 255, (int)(140 + pulseIntensity * 60), 0);
            SolidBrush glowBrush(glowColor);
            graphics->FillRectangle(&glowBrush, x - glowExpand, y - glowExpand, 
                                   w + glowExpand * 2, h + glowExpand * 2);
        }
        
        // Make the brick itself pulse
        int pulseBoost = (int)(pulseIntensity * 40);
        mainColor = Color(255, 
            (std::min)(255, (int)mainColor.GetR() + pulseBoost),
            (std::min)(255, (int)mainColor.GetG() + pulseBoost),
            (int)mainColor.GetB());
    }
    
    Color darkColor = Color(255, 
        (std::max)(0, (int)mainColor.GetR() - 40),
        (std::max)(0, (int)mainColor.GetG() - 40),
        (std::max)(0, (int)mainColor.GetB() - 40)
    );
    
    // Draw gradient
    DrawGradientRect(x, y, w, h, mainColor, darkColor);
    
    // Draw border
    Pen borderPen(Color(255, 0, 0, 0), 2.0f);
    graphics->DrawRectangle(&borderPen, x, y, w, h);
    
    // Draw highlight
    Pen highlightPen(Color(150, 255, 255, 255), 2.0f);
    graphics->DrawLine(&highlightPen, x + 2, y + 2, x + w - 2, y + 2);
    graphics->DrawLine(&highlightPen, x + 2, y + 2, x + 2, y + h - 2);
    
    // Draw power-up name on brick (only for power-up bricks)
    if (type == BRICK_POWERUP && powerUpType > 0 && powerUpType < 24) {
        FontFamily fontFamily(L"Arial");
        Gdiplus::Font font(&fontFamily, 9, FontStyleBold, UnitPixel);
        
        // Shadow
        SolidBrush shadowBrush(Color(150, 0, 0, 0));
        RectF shadowRect(x + 1, y + h/2 - 5 + 1, w, 12);
        StringFormat format;
        format.SetAlignment(StringAlignmentCenter);
        format.SetLineAlignment(StringAlignmentCenter);
        graphics->DrawString(powerUpNames[powerUpType], -1, &font, shadowRect, &format, &shadowBrush);
        
        // Text
        SolidBrush textBrush(Color(255, 255, 255, 255));
        RectF textRect(x, y + h/2 - 5, w, 12);
        graphics->DrawString(powerUpNames[powerUpType], -1, &font, textRect, &format, &textBrush);
    }
    
    // Draw hits indicator for multi-hit bricks
    if (type == 2 || type == 3) {
        std::wstring hitsText = std::to_wstring(hits);
        FontFamily fontFamily(L"Arial");
        Gdiplus::Font font(&fontFamily, 16, FontStyleBold, UnitPixel);
        SolidBrush textBrush(Color(255, 255, 255, 255));
        
        RectF layoutRect(x, y, w, h);
        StringFormat format;
        format.SetAlignment(StringAlignmentCenter);
        format.SetLineAlignment(StringAlignmentCenter);
        graphics->DrawString(hitsText.c_str(), -1, &font, layoutRect, &format, &textBrush);
    }
}

void Graphics_Engine::DrawPaddle(float x, float y, float w, float h, bool hasLaser) {
    Color paddleColor = hasLaser ? Color(255, 255, 100, 100) : Color(255, 100, 150, 255);
    Color darkColor = Color(255, 50, 75, 150);
    
    DrawGradientRect(x, y, w, h, paddleColor, darkColor);
    
    // Border
    Pen borderPen(Color(255, 255, 255, 255), 2.0f);
    graphics->DrawRectangle(&borderPen, x, y, w, h);
    
    // Laser indicators
    if (hasLaser) {
        SolidBrush laserBrush(Color(255, 255, 255, 0));
        graphics->FillEllipse(&laserBrush, (REAL)(x + 5), (REAL)(y + 2), (REAL)6, (REAL)(h - 4));
        graphics->FillEllipse(&laserBrush, (REAL)(x + w - 11), (REAL)(y + 2), (REAL)6, (REAL)(h - 4));
    }
}

void Graphics_Engine::DrawBall(float x, float y, float radius, bool isFireball, bool isBrickThru, bool isGravity) {
    Color ballColor = Color(255, 255, 255, 255); // Default white
    
    // Change ball color based on power-up
    if (isFireball) {
        ballColor = Color(255, 255, 100, 0); // Orange fire
    } else if (isBrickThru) {
        ballColor = Color(255, 100, 200, 255); // Cyan
    } else if (isGravity) {
        ballColor = Color(255, 200, 100, 255); // Purple
    }
    
    // Draw glow effect for special balls
    if (isFireball || isBrickThru || isGravity) {
        for (int i = 2; i > 0; i--) {
            float glowRadius = radius * (1.0f + i * 0.3f);
            int alpha = 60 / i;
            Color glowColor = Color(alpha, ballColor.GetR(), ballColor.GetG(), ballColor.GetB());
            SolidBrush glowBrush(glowColor);
            graphics->FillEllipse(&glowBrush, x - glowRadius, y - glowRadius, glowRadius * 2.0f, glowRadius * 2.0f);
        }
    }
    
    // Gradient ball
    GraphicsPath path;
    path.AddEllipse(x - radius, y - radius, radius * 2.0f, radius * 2.0f);
    
    PathGradientBrush brush(&path);
    Color colors[] = {ballColor};
    int count = 1;
    brush.SetCenterColor(ballColor);
    brush.SetSurroundColors(colors, &count);
    
    graphics->FillEllipse(&brush, x - radius, y - radius, radius * 2.0f, radius * 2.0f);
    
    // Shine effect
    Color shineColor = isFireball ? Color(180, 255, 200, 100) : Color(180, 255, 255, 255);
    SolidBrush shineBrush(shineColor);
    graphics->FillEllipse(&shineBrush, x - radius * 0.5f, y - radius * 0.5f, radius * 0.8f, radius * 0.8f);
}

void Graphics_Engine::DrawPowerUp(float x, float y, float size, int type) {
    // Power-up colors matching the brick colors
    Color powerUpColors[] = {
        Color(255, 200, 200, 200),   // 0: NONE
        Color(255, 150, 0, 0),       // 1: KILL_PADDLE (dark red)
        Color(255, 0, 255, 100),     // 2: EXTRA_LIFE (cyan)
        Color(255, 255, 0, 255),     // 3: LEVEL_WARP (magenta)
        Color(255, 255, 215, 0),     // 4: DOUBLE_POINTS (gold)
        Color(255, 100, 255, 255),   // 5: BRICK_THRU (light blue)
        Color(255, 255, 69, 0),      // 6: FIREBALL (orange-red)
        Color(255, 255, 100, 100),   // 7: FAST_BALL (light red)
        Color(255, 100, 100, 255),   // 8: SLOW_BALL (light blue)
        Color(255, 200, 150, 255),   // 9: SHRINK_BALL (lavender)
        Color(255, 0, 255, 0),       // 10: MEGA_BALL (lime)
        Color(255, 255, 255, 100),   // 11: SPLIT_BALL (light yellow)
        Color(255, 255, 200, 0),     // 12: EIGHT_BALLS (orange)
        Color(255, 128, 0, 128),     // 13: GRAVITY_BALL (purple)
        Color(255, 0, 200, 100),     // 14: GRAB_PADDLE (teal)
        Color(255, 255, 0, 0),       // 15: LASER_PADDLE (red)
        Color(255, 50, 255, 50),     // 16: EXPAND_PADDLE (bright green)
        Color(255, 255, 150, 150),   // 17: SHRINK_PADDLE (pink)
        Color(255, 150, 100, 100),   // 18: SUPER_SHRINK (dull red)
        Color(255, 100, 50, 150),    // 19: FALLING_BRICKS (purple-brown)
        Color(255, 255, 255, 255),   // 20: ZAP_BRICKS (white)
        Color(255, 200, 100, 255),   // 21: EXPAND_EXPLODING (violet)
        Color(255, 255, 50, 50),     // 22: EXPLODE (bright red)
        Color(255, 200, 200, 255)    // 23: LIGHTNING (light purple)
    };
    
    // Power-up names
    const wchar_t* powerUpNames[] = {
        L"None",
        L"Kill Paddle",
        L"Extra Life",
        L"Level Warp",
        L"Double Points",
        L"Brick Thru",
        L"Fireball",
        L"Fast Ball",
        L"Slow Ball",
        L"Shrink Ball",
        L"Mega Ball",
        L"Split Ball",
        L"Eight Balls",
        L"Gravity Ball",
        L"Grab Paddle",
        L"Laser Paddle",
        L"Expand Paddle",
        L"Shrink Paddle",
        L"Super Shrink",
        L"Falling Bricks",
        L"Zap Bricks",
        L"Expand Exploding",
        L"Explode",
        L"Lightning"
    };
    
    if (type < 0 || type >= 24) type = 0;
    
    Color color = powerUpColors[type];
    
    // Special rendering for Extra Life power-up with image
    if (type == 2 && extraLifeImage) { // POWERUP_EXTRA_LIFE
        // Draw glow effect
        for (int i = 3; i > 0; i--) {
            float glowSize = size * (1.0f + i * 0.3f);
            int alpha = 60 / i;
            Color glowColor = Color(alpha, 0, 255, 255); // Cyan glow
            SolidBrush glowBrush(glowColor);
            graphics->FillEllipse(&glowBrush, x - glowSize/2, y - glowSize/2, glowSize, glowSize);
        }
        
        // Draw image
        float imgSize = size * 1.2f; // Slightly larger than the circle
        graphics->DrawImage(extraLifeImage, x - imgSize/2, y - imgSize/2, imgSize, imgSize);
    } else if (type == 12 && eightBallsImage) { // POWERUP_EIGHT_BALLS
        // Draw glow effect
        for (int i = 3; i > 0; i--) {
            float glowSize = size * (1.0f + i * 0.3f);
            int alpha = 60 / i;
            Color glowColor = Color(alpha, 255, 200, 0); // Orange glow
            SolidBrush glowBrush(glowColor);
            graphics->FillEllipse(&glowBrush, x - glowSize/2, y - glowSize/2, glowSize, glowSize);
        }
        
        // Draw image
        float imgSize = size * 1.2f; // Slightly larger than the circle
        graphics->DrawImage(eightBallsImage, x - imgSize/2, y - imgSize/2, imgSize, imgSize);
    } else {
        // Draw glow effect (3 layers)
        for (int i = 3; i > 0; i--) {
            float glowSize = size * (1.0f + i * 0.3f);
            int alpha = 60 / i; // Fade out as glow gets bigger
            Color glowColor = Color(alpha, color.GetR(), color.GetG(), color.GetB());
            SolidBrush glowBrush(glowColor);
            graphics->FillEllipse(&glowBrush, x - glowSize/2, y - glowSize/2, glowSize, glowSize);
        }
        
        // Draw main power-up circle
        SolidBrush brush(color);
        graphics->FillEllipse(&brush, x - size/2, y - size/2, size, size);
        
        // Draw border
        Pen borderPen(Color(255, 255, 255, 255), 2.0f);
        graphics->DrawEllipse(&borderPen, x - size/2, y - size/2, size, size);
    }
    
    // Draw power-up name below the circle
    FontFamily fontFamily(L"Arial");
    Gdiplus::Font font(&fontFamily, 10, FontStyleBold, UnitPixel);
    
    // Draw shadow for text
    SolidBrush shadowBrush(Color(150, 0, 0, 0));
    RectF shadowRect(x - 40, y + size/2 + 3, 80, 15);
    StringFormat format;
    format.SetAlignment(StringAlignmentCenter);
    format.SetLineAlignment(StringAlignmentNear);
    graphics->DrawString(powerUpNames[type], -1, &font, shadowRect, &format, &shadowBrush);
    
    // Draw text
    SolidBrush textBrush(Color(255, 255, 255, 255));
    RectF textRect(x - 40, y + size/2 + 2, 80, 15);
    graphics->DrawString(powerUpNames[type], -1, &font, textRect, &format, &textBrush);
}

void Graphics_Engine::DrawParticle(float x, float y, float size, Color color, float alpha) {
    Color particleColor = Color((BYTE)(alpha * 255), color.GetR(), color.GetG(), color.GetB());
    SolidBrush brush(particleColor);
    graphics->FillEllipse(&brush, x - size/2, y - size/2, size, size);
}
