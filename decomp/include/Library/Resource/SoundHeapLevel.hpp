#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class SeadAudioPlayer; }
namespace al { class SoundHeapLevel; }

// What was loaded into the sound heap since a point to which it can go back.
// 0x20 bytes
class al::SoundHeapLevel
{
public:
    SoundHeapLevel(al::SeadAudioPlayer* audioPlayer, s32 maxItemNum); // 001D7DEC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool loadItem(s32 itemId, s32 loadFlag); // 001D7D1C v08
    void reset(const sead::SafeString& name); // 001D7DD4
    bool isLoaded(s32 itemId); // 001D7D78

    sead::SafeString mName; // 4
    al::SeadAudioPlayer* mAudioPlayer; // C
    s32* mItemIds; // 10
    s32 mMaxItemNum; // 14
    s32 mHeadIndex; // 18
    s32 mItemNum; // 1C
};
