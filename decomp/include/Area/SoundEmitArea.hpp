#pragma once

#include "Library/Area/AreaObj.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class AudioKeeper; }
namespace al { class ByamlIter; }

// 0x64 bytes
class SoundEmitArea : public al::AreaObj, public al::IUseAudioKeeper
{
public:
    SoundEmitArea(const char* name); // 00143F9C
    virtual void init(const al::ByamlIter& placementInfo); // 00143F0C v08
    virtual al::AudioKeeper* getAudioKeeper(); // v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    void tryStart(); // 00143E4C
    void tryStop(); // 00143EB4

    bool mIsOnce; // 50
    bool mIsPlayed; // 51
    u8 unk52[0x2];
    al::AudioKeeper* mAudioKeeper; // 54
    bool mIsPlaying; // 58
    u8 unk59[0x3];
    S_0026712C unk5C; // 5C
    s32 mFadeFrames; // 60
};
