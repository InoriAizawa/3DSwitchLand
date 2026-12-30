#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x4 bytes, as far as is known
class IPlayerInput
{
public:
    virtual s32 vf00() { return 0; } // v00
    virtual s32 vf04() { return 0; } // v04
    virtual bool isMove() = 0; // v08
    virtual sead::Vector3f& getMoveInput() = 0; // v0C
    virtual sead::Vector3f& getRawMoveInput() = 0; // v10
    virtual f32 getStickX() = 0; // v14
    virtual f32 getStickY() = 0; // v18
    virtual s32 vf1C() { return 0; } // v1C
    virtual s32 vf20() { return 0; } // v20
    virtual bool isJumpTriggeredRecently() = 0; // v24
    virtual bool isHoldJump() = 0; // v28
    virtual bool isTriggerDash() = 0; // v2C
    virtual bool isHoldDash() = 0; // v30
    virtual bool isTriggerSquat() = 0; // v34
    virtual bool isHoldSquat() = 0; // v38
    virtual bool isTriggerStatue() = 0; // v3C
    virtual bool isHoldStatue() = 0; // v40
    virtual bool isTriggerThrow() = 0; // v44
    virtual bool isTriggerTailAttack() = 0; // v48
    virtual bool isTriggerPaddle() = 0; // v4C
    virtual bool isHoldPaddle() = 0; // v50
    virtual bool isTriggerLR() = 0; // v54
    virtual bool isHoldLR() = 0; // v58
    virtual bool isActionTriggeredRecently() = 0; // v5C
    virtual s32 vf60() { return 0; } // v60

};
