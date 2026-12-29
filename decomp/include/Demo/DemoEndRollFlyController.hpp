#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

// Lets the player steer the flight in the credits with the slide pad; a button makes the two spin.
// 0x60 bytes
class DemoEndRollFlyController : public al::NerveExecutor
{
public:
    DemoEndRollFlyController(); // 00140DE0
    void startReturn(s32 time); // 00140B64
    void updateTrans(); // 00140B74
    void startMove(al::LiveActor* player, al::LiveActor* peach); // 00140C30
    void updateInput(); // 00140C98
    bool isEnd(); // 00327674

    al::LiveActor* mPlayer; // 8
    al::LiveActor* mPeach; // C
    sead::Vector3f mStartTrans; // 10
    sead::Vector3f mOffset; // 1C
    sead::Vector3f mReturnOffset; // 28
    sead::Vector3f mVelocity; // 34
    sead::Vector3f mSideDir; // 40
    sead::Vector3f mUpDir; // 4C
    s32 mReturnTime; // 58
    bool mIsSpin; // 5C
    u8 unk5D[0x3];
};
