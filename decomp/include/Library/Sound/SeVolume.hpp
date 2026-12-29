#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00273A60;
struct S_00273A60_0;
namespace al { class IUseAudioKeeper; }
namespace al { class SoundVolumeControl; }

// 0x4 bytes, as far as is known
struct S_00273A60
{
    S_00273A60_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00273A60_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
};

namespace al { void holdSeVolume(const char* presetName, s32 startFrames, s32 endFrames, s32 holdFrames); } // 00273A20
namespace al { void setSeVolume(al::SoundVolumeControl* control, f32 volume); } // 00273A60
namespace al { bool isPlayingSeByName(al::IUseAudioKeeper* user, const sead::SafeString& soundName); } // 00273AB4
