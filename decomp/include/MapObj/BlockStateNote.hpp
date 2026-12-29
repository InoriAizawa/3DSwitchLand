#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// What the note blocks do: they give way under the player, then throw the player up, higher if A is pressed in time or after a hip drop.
// 0x84 bytes
class BlockStateNote : public al::NerveStateBase
{
public:
    BlockStateNote(al::LiveActor* actor, bool isKeepVelocity, bool isSuper); // 0014891C
    virtual void control(); // 00148688 v1C
    bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00147D40
    void exeJump(); // 001486C4
    void startPuppetJump(const sead::Vector3f& up); // 001482D0

    al::LiveActor* mActor; // C
    PlayerBindPuppet* mPuppet; // 10
    s32 mJumpInputTimer; // 14
    s32 mBindTimer; // 18
    sead::Vector3f mStartTrans; // 1C
    sead::Vector3f mHitDir; // 28
    f32 mReactionHeight; // 34
    sead::Vector3f mPuppetOffset; // 38
    f32 mHalfWidth; // 44
    sead::Vector3f mSideDir; // 48
    sead::Vector3f mUpDir; // 54
    sead::Vector3f mFrontDir; // 60
    bool mIsHighJump; // 6C
    u8 unk6D[0x3];
    sead::Vector3f mPlayerVelocity; // 70
    s32 mClippingTimer; // 7C
    bool mIsSuper; // 80
    bool mIsKeepVelocity; // 81
    u8 unk82[0x2];
};
