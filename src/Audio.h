#ifndef AUDIO_H
#define AUDIO_H

#include <windows.h>
#include <string>

class Audio {
private:
    bool enabled;
    
public:
    Audio();
    ~Audio();
    
    bool Initialize();
    void Shutdown();
    
    void PlaySound(const std::string& soundName);
    void PlayBrickHit();
    void PlayBombBlast();
    void PlayPaddleHit();
    void PlayPowerUp();
    void PlayLevelComplete();
    void PlayGameOver();
    void PlayLaserFire();
    
    void SetEnabled(bool enable) { enabled = enable; }
    bool IsEnabled() const { return enabled; }
};

#endif // AUDIO_H
