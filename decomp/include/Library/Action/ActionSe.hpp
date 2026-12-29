#pragma once

#include "Types.hpp"

namespace al { class ActionSe; }
namespace al { class ActionSeInfo; }
namespace al { class AudioKeeper; }
namespace al { class SoundProperty; }

// 0x1c bytes, as far as is known
class al::ActionSeInfo
{
public:
    u8 unk0[0x4];
    s32 mSeId; // 4
    f32 mStartFrame; // 8
    f32 mEndFrame; // C
    bool mIsHold; // 10
    bool mIsOnce; // 11
    u8 unk12[0x2];
    const char* mEmitterName; // 14
    al::SoundProperty* mProperty; // 18
};

// One sound of an animation: whether it is being held or was played.
// 0xc bytes, as far as is known
class al::ActionSe
{
public:
    ActionSe(al::ActionSeInfo* info); // 001E4EC0
    void start(al::AudioKeeper* audioKeeper); // 001E4CA8
    bool isHold(); // 003362E8
    f32 getStartFrame(); // 003362F4
    s32 getSeId(); // 00242EF4
    void updateHold(al::AudioKeeper* audioKeeper, f32 frame, f32 frameRate); // 001E4DF4
    void update(al::AudioKeeper* audioKeeper, f32 frame, f32 frameRate); // 001E4EB8
    void updateOneShot(al::AudioKeeper* audioKeeper, s32 unused1, s32 unused2, f32 frame, f32 frameRate); // 001E4D48

    void* mUpdateFunc; // 0
    al::ActionSeInfo* mInfo; // 4
    bool mIsHolding; // 8
    bool mIsPlayed; // 9
    u8 unkA[0x2];
};
