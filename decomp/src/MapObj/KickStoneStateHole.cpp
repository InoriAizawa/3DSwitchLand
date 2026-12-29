#include "MapObj/KickStoneStateHole.hpp"

#include "Library/Nerve/KickStoneStateHoleNrvFall.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

KickStoneStateHole::KickStoneStateHole(KickStone* a1)
{
    mKickStone = a1;
    mStartTrans = *&sead::Vector3f::zero;
    mHoleTrans = *&sead::Vector3f::zero;
    mHoleUp = *&sead::Vector3f::ey;
    mHoleRadius = 90.0f;
    mHoleDepth = 150.0f;
    f32 z = sead::Vector3f::zero.z;
    copy<2>(&mTrans, (void*)&sead::Vector3f::zero);
    mTrans.z = z;
    mRadius = 0.0f;
    initNerve(&sKickStoneStateHoleNrvFall, 0);
}
