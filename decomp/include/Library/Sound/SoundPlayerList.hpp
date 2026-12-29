#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

namespace al { class Se; }
namespace al { class SoundPlayerCtrl; }
namespace al { class SoundPlayerList; }
namespace al { class SoundVolumeControl; }
namespace sead { class AudioPlayer; }

// 0x10 bytes
class al::SoundPlayerList
{
public:
    SoundPlayerList(sead::AudioPlayer* audioPlayer, s32 maxControlNum); // 001E3D78
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void addVolumeControlToSound(al::Se* se); // 001E3CF8 v08
    void addVolumeControl(s32 playerId, al::SoundVolumeControl* control); // 002557BC
    void addVolumeControlAll(al::SoundVolumeControl* control); // 001E3C5C
    void addVolumeControlExcept(al::SoundVolumeControl* control, s32 exceptPlayerId); // 001E3C9C

    sead::PtrArray<al::SoundPlayerCtrl> mPlayerCtrls; // 4
};
