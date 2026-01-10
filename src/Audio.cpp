#include "Audio.h"
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

Audio::Audio() : enabled(true) {
}

Audio::~Audio() {
    Shutdown();
}

bool Audio::Initialize() {
    // Simple audio system using Windows multimedia
    return true;
}

void Audio::Shutdown() {
    // Cleanup if needed
}

void Audio::PlaySound(const std::string& soundName) {
    if (!enabled) return;
    
    // Play system sound as placeholder
    // In a full implementation, load WAV files from assets/sounds/
    MessageBeep(MB_OK);
}

void Audio::PlayBrickHit() {
    if (!enabled) return;
    Beep(800, 50);
}

void Audio::PlayBombBlast() {
    if (!enabled) return;
    // Lower frequency explosion sound with longer duration
    Beep(200, 80);
}

void Audio::PlayPaddleHit() {
    if (!enabled) return;
    Beep(600, 50);
}

void Audio::PlayPowerUp() {
    if (!enabled) return;
    Beep(1000, 100);
}

void Audio::PlayLevelComplete() {
    if (!enabled) return;
    Beep(1200, 200);
}

void Audio::PlayGameOver() {
    if (!enabled) return;
    Beep(400, 500);
}

void Audio::PlayLaserFire() {
    if (!enabled) return;
    Beep(1500, 30);
}
