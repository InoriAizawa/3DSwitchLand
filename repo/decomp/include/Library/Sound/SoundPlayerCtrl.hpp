#pragma once

#include "Types.hpp"

namespace al { class SoundControlParam; }
namespace al { class SoundPlayerCtrl; }
namespace al { class SoundVolumeControl; }
namespace sead { class AudioPlayer; }
namespace sead { class SoundPlayerHandle; }

// One player of the sound archive, with the volume control for all sounds that it plays.
// 0xc bytes
class al::SoundPlayerCtrl
{
public:
    SoundPlayerCtrl(sead::AudioPlayer* audioPlayer, sead::SoundPlayerHandle* playerHandle, s32 maxControlNum); // 001D9C74
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void updateVolume(); // v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual al::SoundControlParam* getParamConst(); // v10
    virtual void setChanged(); // v14
    virtual al::SoundVolumeControl* getVolumeControl(); // 00334790 v18
    s32 getPlayerId(); // 002428C4

    al::SoundVolumeControl* mVolumeControl; // 4
    sead::SoundPlayerHandle* mPlayerHandle; // 8
};
