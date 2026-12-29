#include "Library/Rail/RailKeeperInitCamera.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/Rail.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::RailKeeper::RailKeeper(const al::ByamlIter& iter)
{
    mRail = NULL;
    mRailRider = NULL;
    al::Rail* p = new al::Rail();
    mRail = p;
    (p)->init(iter);
    mRailRider = new al::RailRider(mRail);
}

s32 comparePointers(u32* a, u32* b)
{
    s32 v3;
    u32 v = *a;
    u32 v2 = *b;
    if ((s32)v == (s32)v2) {
        v3 = 0;
        if (v >= v2) return v3;
    } else if (v > v2) {
        v3 = 1;
        return v3;
    }
    v3 = -1;
    return v3;
}

s32 compareValues(u32* a, u32* b)
{
    u32 a2 = *a;
    u32 v = *b;
    u32 v2 = a2;
    if ((s32)v == (s32)v2) a2 = 0;
    if (v < v2) {
        a2 = 1;
    } else if (v > v2) {
        a2 = -1;
    }
    return a2;
}

al::SoundProperty::SoundProperty()
{
    s32 cInvalidSoundId2 = cInvalidSoundId;
    mBitFlag = 0;
    mSoundId = cInvalidSoundId2;
    mLimitPlayingNum = 0;
    mLimitFrameFrame = 0;
    mLimitFramePlayingNum = 0;
}
