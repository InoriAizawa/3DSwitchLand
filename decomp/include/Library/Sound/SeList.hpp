#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace al { class Se; }
namespace al { class SeList; }
namespace al { class SoundDirector; }
namespace al { class SoundProperty; }

// 0x30 bytes
class al::SeList : public sead::IDisposer
{
public:
    SeList(al::SoundDirector* soundDirector, s32 maxNum); // 001DA0E8
    ~SeList(); // 001DA1F8
    void stopSe(s32 seId, s32 fadeFrames); // 00250154
    al::Se* tryFindPlayingSe(s32 seId); // 0025001C
    void stopAll(s32 fadeFrames); // 001D9F08
    void update(); // 001DA06C
    al::Se* start(void* emitterSource, s32 seId, al::SoundProperty* property, s32 holdFrames, sead::PtrArrayImpl* volumeControls); // 001D9F70

    al::SoundDirector* mSoundDirector; // 10
    sead::PtrArrayImpl mFreeNodes; // 14
    sead::ListNode mPlayingList; // 20
    s32 mPlayingNum; // 28
    al::Se* mDummySe; // 2C
};
