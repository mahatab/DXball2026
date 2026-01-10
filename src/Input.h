#ifndef INPUT_H
#define INPUT_H

#include <windows.h>

class Input {
private:
    bool keys[256];
    bool prevKeys[256];
    int mouseX, mouseY;
    bool mouseButtons[3];
    bool prevMouseButtons[3];
    
public:
    Input();
    
    void Update();
    void OnKeyDown(WPARAM key);
    void OnKeyUp(WPARAM key);
    void OnMouseMove(int x, int y);
    void OnMouseDown(int button);
    void OnMouseUp(int button);
    
    bool IsKeyDown(int key) const;
    bool IsKeyPressed(int key) const;
    bool IsKeyReleased(int key) const;
    
    bool IsMouseButtonDown(int button) const;
    bool IsMouseButtonPressed(int button) const;
    
    int GetMouseX() const { return mouseX; }
    int GetMouseY() const { return mouseY; }
};

#endif // INPUT_H
