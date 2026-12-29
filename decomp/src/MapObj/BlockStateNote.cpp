#include "Enemy/KuriboTail.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BlockStateNoteNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BlockNote.hpp"
#include "MapObj/BlockStateNote.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BlockStateNote::control()
{
    s32 bindTimer = mBindTimer;
    if (bindTimer > 0) mBindTimer = bindTimer - 1;
    s32 clippingTimer = mClippingTimer;
    if (clippingTimer > 0) {
        mClippingTimer = clippingTimer - 1;
        if (clippingTimer == 1) al::validateClipping(mActor);
    }
}

BlockStateNote::BlockStateNote(al::LiveActor* actor, bool isKeepVelocity, bool isSuper)
{
    f32 x;
    mActor = actor;
    mPuppet = NULL;
    mJumpInputTimer = 0;
    mBindTimer = 0;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mStartTrans.x = sead::Vector3f::zero.x;
    mStartTrans.y = y;
    mStartTrans.z = z;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    x = data_004305DC;
    mHitDir.x = sead::Vector3f::ey.x;
    mHitDir.y = s_001EBDCC;
    mHitDir.z = x;
    mReactionHeight = 30.0f;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mPuppetOffset.x = sead::Vector3f::zero.x;
    mPuppetOffset.y = y2;
    mPuppetOffset.z = z2;
    mHalfWidth = 80.0f;
    mIsHighJump = false;
    f32 z3 = sead::Vector3f::zero.z;
    copy<2>(&mPlayerVelocity, (void*)&sead::Vector3f::zero);
    mClippingTimer = 0;
    mPlayerVelocity.z = z3;
    mIsSuper = isSuper;
    mIsKeepVelocity = isKeepVelocity;
    initNerve(&sBlockStateNoteNrvWait, 0);
    sead::Vector3f* vector3f = &al::getTrans(mActor);
    mStartTrans.x = vector3f->x;
    mStartTrans.y = vector3f->y;
    mStartTrans.z = vector3f->z;
    al::calcSideDir(&mSideDir, mActor);
    al::calcFrontDir(&mFrontDir, mActor);
    al::calcUpDir(&mUpDir, mActor);
}
