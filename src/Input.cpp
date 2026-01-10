#include "Input.h"
#include <cstring>

Input::Input() : mouseX(0), mouseY(0) {
    memset(keys, 0, sizeof(keys));
    memset(prevKeys, 0, sizeof(prevKeys));
    memset(mouseButtons, 0, sizeof(mouseButtons));
    memset(prevMouseButtons, 0, sizeof(prevMouseButtons));
}

void Input::Update() {
    memcpy(prevKeys, keys, sizeof(keys));
    memcpy(prevMouseButtons, mouseButtons, sizeof(mouseButtons));
}

void Input::OnKeyDown(WPARAM key) {
    if (key < 256) {
        keys[key] = true;
    }
}

void Input::OnKeyUp(WPARAM key) {
    if (key < 256) {
        keys[key] = false;
    }
}

void Input::OnMouseMove(int x, int y) {
    mouseX = x;
    mouseY = y;
}

void Input::OnMouseDown(int button) {
    if (button >= 0 && button < 3) {
        mouseButtons[button] = true;
    }
}

void Input::OnMouseUp(int button) {
    if (button >= 0 && button < 3) {
        mouseButtons[button] = false;
    }
}

bool Input::IsKeyDown(int key) const {
    if (key < 0 || key >= 256) return false;
    return keys[key];
}

bool Input::IsKeyPressed(int key) const {
    if (key < 0 || key >= 256) return false;
    return keys[key] && !prevKeys[key];
}

bool Input::IsKeyReleased(int key) const {
    if (key < 0 || key >= 256) return false;
    return !keys[key] && prevKeys[key];
}

bool Input::IsMouseButtonDown(int button) const {
    if (button < 0 || button >= 3) return false;
    return mouseButtons[button];
}

bool Input::IsMouseButtonPressed(int button) const {
    if (button < 0 || button >= 3) return false;
    return mouseButtons[button] && !prevMouseButtons[button];
}
