#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateJumpHorizontalNrvStart;

// Bowser jumps to a move point near the player, or far back if the player is in another area.
// 0x2c bytes
class KoopaStateJumpHorizontal : public al::NerveStateBase
{
public:
    KoopaStateJumpHorizontal(Koopa* koopa); // 001A34A8
    virtual void appear(); // 001A3494 v10
    void decideTarget(); // 001A3248

    Koopa* mKoopa; // C
    s32 mJumpStep; // 10
    f32 mJumpHeight; // 14
    sead::Vector3f mPlayerTrans; // 18
    f32 mTurnDegree; // 24
    bool mIsJumpBack; // 28
    u8 unk29[0x3];
};

extern KoopaStateJumpHorizontalNrvStart sKoopaStateJumpHorizontalNrvStart;
