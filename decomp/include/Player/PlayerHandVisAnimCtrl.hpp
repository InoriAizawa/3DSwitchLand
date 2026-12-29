#pragma once

#include "Types.hpp"

class PlayerDecoration;
class PlayerHandControlJoint;
class PlayerHandVisAnimCtrl;
struct S_0019893C;

// 0x4 bytes, as far as is known
struct S_0019893C
{
    s32* unk0; // 0
};

// Shows the shape of the player's hand that the frame of the hand's control joint asks for.
// 0x14 bytes
class PlayerHandVisAnimCtrl
{
public:
    PlayerHandVisAnimCtrl(PlayerDecoration* hand, const char* animName, PlayerHandControlJoint* controlJoint, f32 frameOffset); // 0019893C
    virtual void init(); // 0019889C v00
    virtual void update(); // 001988D8 v04

    PlayerDecoration* mHand; // 4
    const char* mAnimName; // 8
    PlayerHandControlJoint* mControlJoint; // C
    f32 mFrameOffset; // 10
};
