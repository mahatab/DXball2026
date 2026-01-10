#include <windows.h>
#include <fstream>
#include "Game.h"
#include "Graphics.h"
#include "Input.h"
#include "Audio.h"
#include "resource.h"

// Global variables
HINSTANCE g_hInstance;
HWND g_hwnd;
Graphics_Engine* g_graphics = nullptr;
Input* g_input = nullptr;
Audio* g_audio = nullptr;
Game* g_game = nullptr;

bool g_running = true;
LARGE_INTEGER g_frequency;
LARGE_INTEGER g_lastTime;
int g_windowWidth = WINDOW_WIDTH;
int g_windowHeight = WINDOW_HEIGHT;

// Forward declarations
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
bool InitializeWindow(HINSTANCE hInstance, int nCmdShow);
void GameLoop();
void Cleanup();
void LoadResolutionSettings();

// Windows entry point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    g_hInstance = hInstance;
    
    // Load resolution settings
    LoadResolutionSettings();
    
    // Initialize window
    if (!InitializeWindow(hInstance, nCmdShow)) {
        MessageBox(nullptr, L"Failed to create window!", L"Error", MB_ICONERROR);
        return 1;
    }
    
    // Initialize graphics
    g_graphics = new Graphics_Engine();
    if (!g_graphics->Initialize(g_hwnd, g_windowWidth, g_windowHeight)) {
        MessageBox(nullptr, L"Failed to initialize graphics!", L"Error", MB_ICONERROR);
        Cleanup();
        return 1;
    }
    
    // Initialize input
    g_input = new Input();
    
    // Initialize audio
    g_audio = new Audio();
    g_audio->Initialize();
    
    // Initialize game
    g_game = new Game();
    if (!g_game->Initialize(g_hwnd, g_graphics, g_input, g_audio)) {
        MessageBox(nullptr, L"Failed to initialize game!", L"Error", MB_ICONERROR);
        Cleanup();
        return 1;
    }
    
    // Initialize timer
    QueryPerformanceFrequency(&g_frequency);
    QueryPerformanceCounter(&g_lastTime);
    
    // Show window and set keyboard focus
    ShowWindow(g_hwnd, nCmdShow);
    UpdateWindow(g_hwnd);
    SetForegroundWindow(g_hwnd);
    SetFocus(g_hwnd);
    
    // Main game loop
    GameLoop();
    
    // Cleanup
    Cleanup();
    
    return 0;
}

bool InitializeWindow(HINSTANCE hInstance, int nCmdShow) {
    // Register window class
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszClassName = L"DXBall2026Class";
    
    if (!RegisterClassEx(&wc)) {
        return false;
    }
    
    // Calculate window size including borders
    RECT rect = { 0, 0, g_windowWidth, g_windowHeight };
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    
    int windowWidth = rect.right - rect.left;
    int windowHeight = rect.bottom - rect.top;
    
    // Center window on screen
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int posX = (screenWidth - windowWidth) / 2;
    int posY = (screenHeight - windowHeight) / 2;
    
    // Create window
    g_hwnd = CreateWindowEx(
        0,
        L"DXBall2026Class",
        L"DX-Ball 2026",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        posX, posY,
        windowWidth, windowHeight,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );
    
    if (!g_hwnd) {
        return false;
    }
    
    return true;
}

void GameLoop() {
    MSG msg = {};
    DWORD lastFrameTime = GetTickCount();
    const DWORD frameDelay = 1000 / 60; // 60 FPS
    
    while (g_running) {
        // Process all pending messages (this updates keys[] array via OnKeyDown/OnKeyUp)
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_running = false;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        
        if (!g_running) break;
        
        // Calculate delta time
        LARGE_INTEGER currentTime;
        QueryPerformanceCounter(&currentTime);
        float deltaTime = (float)(currentTime.QuadPart - g_lastTime.QuadPart) / (float)g_frequency.QuadPart;
        g_lastTime = currentTime;
        
        // Cap delta time to prevent large jumps
        if (deltaTime > 0.1f) deltaTime = 0.1f;
        if (deltaTime < 0.001f) deltaTime = 0.016f; // Minimum 16ms
        
        // Update game logic (reads current key states)
        g_game->Update(deltaTime);
        
        // Render frame
        HDC hdc = GetDC(g_hwnd);
        if (hdc) {
            g_game->Render();
            g_graphics->EndDraw(hdc);
            ReleaseDC(g_hwnd, hdc);
        }
        
        // Update input AFTER game update (copy keys[] to prevKeys[] for next frame)
        g_input->Update();
        
        // Frame rate limiting
        DWORD currentFrameTime = GetTickCount();
        DWORD elapsed = currentFrameTime - lastFrameTime;
        if (elapsed < frameDelay) {
            Sleep(frameDelay - elapsed);
        }
        lastFrameTime = GetTickCount();
    }
}

void Cleanup() {
    if (g_game) {
        g_game->Shutdown();
        delete g_game;
        g_game = nullptr;
    }
    
    if (g_audio) {
        g_audio->Shutdown();
        delete g_audio;
        g_audio = nullptr;
    }
    
    if (g_input) {
        delete g_input;
        g_input = nullptr;
    }
    
    if (g_graphics) {
        g_graphics->Shutdown();
        delete g_graphics;
        g_graphics = nullptr;
    }
    
    if (g_hwnd) {
        DestroyWindow(g_hwnd);
        g_hwnd = nullptr;
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_DESTROY:
            g_running = false;
            PostQuitMessage(0);
            return 0;
            
        case WM_CLOSE:
            g_running = false;
            return 0;
            
        case WM_ACTIVATE:
            if (LOWORD(wParam) != WA_INACTIVE) {
                SetFocus(hwnd);
            }
            return 0;
            
        case WM_SETFOCUS:
            // Window gained focus
            return 0;
            
        case WM_KEYDOWN:
            if (g_input) {
                g_input->OnKeyDown(wParam);
            }
            return 0;
            
        case WM_KEYUP:
            if (g_input) {
                g_input->OnKeyUp(wParam);
            }
            return 0;
            
        case WM_MOUSEMOVE:
            if (g_input) {
                int x = LOWORD(lParam);
                int y = HIWORD(lParam);
                g_input->OnMouseMove(x, y);
            }
            return 0;
            
        case WM_LBUTTONDOWN:
            if (g_input) {
                g_input->OnMouseDown(0);
            }
            return 0;
            
        case WM_LBUTTONUP:
            if (g_input) {
                g_input->OnMouseUp(0);
            }
            return 0;
            
        case WM_RBUTTONDOWN:
            if (g_input) {
                g_input->OnMouseDown(1);
            }
            return 0;
            
        case WM_RBUTTONUP:
            if (g_input) {
                g_input->OnMouseUp(1);
            }
            return 0;
            
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            // Force a render
            if (g_game && g_graphics) {
                g_game->Render();
                g_graphics->EndDraw(hdc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        
        case WM_ERASEBKGND:
            return 1; // Prevent flicker
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void LoadResolutionSettings() {
    std::ifstream file("settings.dat");
    int resolutionIndex = 0;
    
    if (file.is_open()) {
        file >> resolutionIndex;
        file.close();
        if (resolutionIndex < 0 || resolutionIndex > 3) {
            resolutionIndex = 0;
        }
    }
    
    switch (resolutionIndex) {
        case 0: g_windowWidth = 800; g_windowHeight = 600; break;
        case 1: g_windowWidth = 1280; g_windowHeight = 800; break;
        case 2: g_windowWidth = 1600; g_windowHeight = 900; break;
        case 3: g_windowWidth = 1920; g_windowHeight = 1080; break;
        default: g_windowWidth = 800; g_windowHeight = 600; break;
    }
}
