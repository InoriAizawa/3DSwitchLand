#pragma once

#include "Library/Sound/AudioSystem.hpp"
#include "Types.hpp"

class HeadphoneFilter;
class MasterVolume;
class MicLevelInput;
namespace al { class BgmPlayer; }

// The game's sound: resources, database of sound effects, 3D sound, music, microphone, volume.
// 0x40 bytes
class SoundSystem : public al::AudioSystem
{
public:
    SoundSystem(); // 0015C8D8
    virtual void finalize(); // 001BD128 v08
    virtual void update(); // 001CE98C v0C
    virtual void stopAll(s32 fadeFrames); // 001BD0E4 v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual void createResourceLoader(); // 0015C738 v1C
    virtual void createDataBase(); // 0015C544 v20
    virtual void createListeners(); // 001CE8E8 v24
    virtual void createSeDirector(); // 0015C6FC v28
    virtual void createSoundDirector(); // 001CE894 v2C
    void setPlayerSoundMario(); // 0015C5A0
    void initAfterResourceLoad(); // 0015C5CC
    void loadUserInfos(); // 0015C7B8
    void loadTables(); // 0015C7F0
    void requestStationedBanks(); // 0015C828
    void requestObjectSounds(); // 0015C860
    void createDefaultResourceLoader(); // 001CE900
    void createAndLoadDataBase(); // 001CE7BC
    void resumeBgm(); // 0015C9C8
    void createDefaultSeDirector(); // 001CE854

    bool mIsInitialized; // 2C
    u8 unk2D[0x3];
    al::BgmPlayer* mBgmPlayer; // 30
    MicLevelInput* mMicInput; // 34
    HeadphoneFilter* mHeadphoneFilter; // 38
    MasterVolume* mMasterVolume; // 3C
};
