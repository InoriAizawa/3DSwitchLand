#pragma once

#include "Boss/KoopaJumpKind.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateJumpParam;

// Bowser jumps to the move point that suits the player's place.
// 0x34 bytes
class KoopaStateJump : public al::NerveStateBase
{
public:
    KoopaStateJump(Koopa* koopa); // 0014D7E8
    virtual void appear(); // 0014D660 v10
    void exeJump(); // 0014D67C
    void decideTarget(); // 0014D2B4
    void updateTurnDegree(); // 0014D528

    Koopa* mKoopa; // C
    KoopaStateJumpParam* mParam; // 10
    s32 mJumpStep; // 14
    KoopaJumpKind mJumpKind; // 18
    u8 unk19[0x3];
    s32 mJumpCount; // 1C
    sead::Vector3f mPlayerTrans; // 20
    f32 mTurnDegree; // 2C
    bool mIsHighJump; // 30
    u8 unk31[0x3];
};
