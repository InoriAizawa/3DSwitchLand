#include "Layout/PaneMovementShake.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/PaneMovement.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/PaneMovementSpeedHistory.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PaneMovementShakeNrvShake.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PaneMovementShake::shake()
{
    sead::Vector2f shakeDir;
    f32 y;
    if (!mIsUseAccel) {
        shakeDir = mShakeAxis;
        if (mIsRandom) {
            shakeDir.x = al::getRandom(-1.0f, 1.0f);
            shakeDir.y = al::getRandom(-1.0f, 1.0f);
            if (al::normalizeOrZero(&shakeDir)) {
                shakeDir.x = 0.0f;
                shakeDir.y = 1.0f;
            }
        }
        f32 accel = mAccel;
        f32 velocityX = shakeDir.x * accel;
        mVelocity.x = velocityX;
        y = shakeDir.y;
        mVelocity.z = 0.0f;
        mVelocity.y = y * accel;
        al::IUseAudioKeeper* layout = (al::IUseAudioKeeper*)(void*)mLayout;
        PaneMovementSound* soundTrigger = mSoundTrigger;
        if (layout) layout = (al::IUseAudioKeeper*)((u8*)layout + 0x4);
        rp::tryStartPaneMovementSound(layout, soundTrigger, __builtin_sqrtf(velocityX * velocityX + y * accel * (y * accel) + 0.0f * 0.0f));
    }
}

void PaneMovementShake::init(const al::ByamlIter& iter)
{
    s32 b20[2];
    bool v;
    F3 q1;
    ((al::ByamlIter&)iter).tryGetStringByKey(&mPaneName, "Pane");
    if (al::isExistPane(mLayout, mPaneName)) {
        al::ByamlIter soundTriggerIter;
        if (((al::ByamlIter&)iter).tryGetIterByKey(&soundTriggerIter, "SoundTrigger")) {
            PaneMovementSound* soundTrigger = new PaneMovementSound();
            mSoundTrigger = soundTrigger;
            (soundTrigger)->load(soundTriggerIter);
        }
        al::ByamlIter soundShakeIter;
        if (((al::ByamlIter&)iter).tryGetIterByKey(&soundShakeIter, "SoundShake")) {
            PaneMovementSound* soundShake = new PaneMovementSound();
            mSoundShake = soundShake;
            (soundShake)->load(soundShakeIter);
        }
        field<s32>(b20, 0x0) = 16;
        ((al::ByamlIter&)iter).tryGetIntByKey((s32*)b20, "SpeedHistorySize");
        void* speedHistory = operator new(16);
        if (speedHistory) {
            field<s32>(speedHistory, 0x0) = 0;
            field<s32>(speedHistory, 0x4) = 0;
            field<s32>(speedHistory, 0x8) = 0;
            field<s32>(speedHistory, 0xC) = 0;
        } else {
            speedHistory = NULL;
        }
        mSpeedHistory = (PaneMovementSpeedHistory*)speedHistory;
        s32 v17 = field<s32>(b20, 0x0);
        void* p4 = speedHistory;
        if (v17 > 0) {
            void* speeds = allocFromHeap(v17 << 2, NULL, 4);
            if (speeds) {
                field<s32>(p4, 0xC) = 0;
                field<s32>(p4, 0x0) = (s32)speeds;
                field<s32>(p4, 0x4) = v17;
                field<s32>(p4, 0x8) = 0;
            }
        }
        al::tryGetByamlV2f(&mShakeAxis, iter, "ShakeAxis");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mAccel, "Accel");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mMaxRadius, "MaxRadius");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mReboundRate, "ReboundRate");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mFriction, "Friction");
        ((al::ByamlIter&)iter).tryGetBoolByKey(&mIsRandom, "IsRandom");
        ((al::ByamlIter&)iter).tryGetBoolByKey(&mIsUseAccel, "IsUseAccel");
        q1 = al::getPaneLocalTrans(mLayout, mPaneName);
        f32 x21 = q1.v[0];
        f32 x22 = q1.v[1];
        f32 x23 = q1.v[2];
        mPaneTrans.x = x21;
        mPaneTrans.y = x22;
        mPaneTrans.z = x23;
        initNerve(&sPaneMovementShakeNrvShake, 0);
    }
}

void PaneMovementShake::reset()
{
    al::setPaneLocalTrans(mLayout, sead::SafeString(mPaneName), mPaneTrans);
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mOffset.x = sead::Vector3f::zero.x;
    mOffset.y = y;
    mOffset.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mVelocity.x = sead::Vector3f::zero.x;
    mVelocity.y = y2;
    mVelocity.z = z2;
    PaneMovementSpeedHistory* speedHistory = mSpeedHistory;
    speedHistory->mNum = 0;
    speedHistory->mHead = 0;
    mIsSoundHeld = false;
}

void PaneMovementShake::applyAccel(const sead::Vector3f& accel)
{
    if (mIsUseAccel) {
        f32 accel2 = mAccel;
        mVelocity.x = mVelocity.x - accel.x * accel2;
        mVelocity.y = mVelocity.y + accel.z * accel2;
    }
}

PaneMovementShake::PaneMovementShake(PhotoLayout* layout)
    : PaneMovement("\203\171\203\103\203\223\227\150\202\347\202\265" /* ペイン揺らし */, layout)
{
    mSoundTrigger = NULL;
    mPaneName = "";
    mSoundShake = NULL;
    mSpeedHistory = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mPaneTrans.x = sead::Vector3f::zero.x;
    mPaneTrans.y = y;
    mPaneTrans.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mOffset.x = sead::Vector3f::zero.x;
    mOffset.y = y2;
    mOffset.z = z2;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    mVelocity.x = sead::Vector3f::zero.x;
    mVelocity.y = y3;
    mVelocity.z = z3;
    mShakeAxis = *&sead::Vector2f::ey;
    mAccel = 5.0f;
    mMaxRadius = 20.0f;
    mReboundRate = 0.2f;
    mFriction = 0.98f;
    mIsRandom = true;
    mIsUseAccel = false;
    mIsSoundHeld = false;
}
