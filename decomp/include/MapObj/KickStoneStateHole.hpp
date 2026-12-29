#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class KickStone;
class KickStoneStateHoleNrvFall;
namespace al { class HitSensor; }

// A kicked stone that reached a hole: it hops over the edge and falls in.
// 0x4c bytes
class KickStoneStateHole : public al::NerveStateBase
{
public:
    KickStoneStateHole(KickStone* a1); // 00186C10
    bool tryStart(al::HitSensor* self, al::HitSensor* other); // 001869F8

    KickStone* mKickStone; // C
    sead::Vector3f mStartTrans; // 10
    sead::Vector3f mHoleTrans; // 1C
    sead::Vector3f mHoleUp; // 28
    f32 mHoleRadius; // 34
    f32 mHoleDepth; // 38
    sead::Vector3f mTrans; // 3C
    f32 mRadius; // 48
};

extern KickStoneStateHoleNrvFall sKickStoneStateHoleNrvFall;
