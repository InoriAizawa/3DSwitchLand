#pragma once

#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Types.hpp"

namespace al { class SoundVolumeControl; }
namespace al { class SoundVolumeControlLink; }

// The volume, pitch, low-pass filter, reverb and pause that somebody sets, combined with those of the controls above.
// 0x64 bytes
class al::SoundVolumeControl
{
public:
    SoundVolumeControl(s32 maxParentNum); // 00251A9C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual al::SoundControlParam* getParam(); // 001BB5E0 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual al::SoundControlParam* getParamConst(); // 0032F338 v10
    virtual void setChanged(); // 001BB680 v14
    void resetParam(); // 002515E4
    f32 getVolume(); // 00332608
    bool updateCombinedParam(); // 001BB4C8
    bool isChanged(); // 0032F340
    bool addParent(al::SoundVolumeControl* parent); // 001BB5E8
    void clear(); // 001BB778
    void setPauseFadeFrames(s32 fadeFrames); // 001C9DF4
    void setResumeFadeFrames(s32 fadeFrames); // 001C9E7C
    void holdPause(); // 001C9EEC
    void setLpfFreq(f32 freq); // 0025583C

    al::SoundVolumeControlLink* mParents; // 4
    s32 mMaxParentNum; // 8
    s32 mFirstParentIndex; // C
    s32 mParentNum; // 10
    al::SoundControlParam mParam; // 14
    al::SoundControlParam mCombinedParam; // 38
    bool mIsChanged; // 5C
    u8 unk5D[0x3];
    s32 mChangeCount; // 60
};
