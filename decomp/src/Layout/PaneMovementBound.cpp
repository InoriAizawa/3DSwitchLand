#include "Layout/PaneMovementBound.hpp"

#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/PaneMovement.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PaneMovementBoundNrvBound.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void PaneMovementBound::shake()
{
    s32 triggerCycle = mTriggerCycle;
    if (triggerCycle <= 1 || mShakeCount % triggerCycle == mTriggerTiming) {
        f32 accel = mAccel;
        mVelocity = accel;
        al::IUseAudioKeeper* layout = (al::IUseAudioKeeper*)(void*)mLayout;
        PaneMovementSound* soundJump = mSoundJump;
        if (!(accel > 0.0f)) accel = -accel;
        if (layout) layout = (al::IUseAudioKeeper*)((u8*)layout + 0x4);
        rp::tryStartPaneMovementSound(layout, soundJump, accel);
    }
    mShakeCount++;
}

void PaneMovementBound::init(const al::ByamlIter& iter)
{
    bool v;
    F3 q1;
    ((al::ByamlIter&)iter).tryGetStringByKey(&mPaneName, "Pane");
    if (al::isExistPane(mLayout, mPaneName)) {
        al::ByamlIter soundJumpIter;
        if (((al::ByamlIter&)iter).tryGetIterByKey(&soundJumpIter, "SoundJump")) {
            PaneMovementSound* soundJump = new PaneMovementSound();
            mSoundJump = soundJump;
            (soundJump)->load(soundJumpIter);
        }
        al::ByamlIter soundLandIter;
        if (((al::ByamlIter&)iter).tryGetIterByKey(&soundLandIter, "SoundLand")) {
            PaneMovementSound* soundLand = new PaneMovementSound();
            mSoundLand = soundLand;
            (soundLand)->load(soundLandIter);
        }
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mAccel, "Accel");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mGravity, "Gravity");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mMaxHeight, "MaxHeight");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mReboundRate, "ReboundRate");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mFriction, "Friction");
        ((al::ByamlIter&)iter).tryGetIntByKey(&mTriggerTiming, "TriggerTiming");
        ((al::ByamlIter&)iter).tryGetIntByKey(&mTriggerCycle, "TriggerCycle");
        s32 triggerCycle = mTriggerCycle;
        if (mTriggerTiming >= triggerCycle) mTriggerTiming = triggerCycle - 1;
        q1 = al::getPaneLocalTrans(mLayout, mPaneName);
        f32 paneX = q1.v[0];
        f32 paneY = q1.v[1];
        f32 paneZ = q1.v[2];
        mPaneTrans.x = paneX;
        mPaneTrans.y = paneY;
        mPaneTrans.z = paneZ;
        initNerve(&sPaneMovementBoundNrvBound, 0);
    }
}

void PaneMovementBound::reset()
{
    al::setPaneLocalTrans(mLayout, sead::SafeString(mPaneName), mPaneTrans);
    mHeight = 0.0f;
    mVelocity = 0.0f;
}

void PaneMovementBound::applyAccel(const sead::Vector3f& accel)
{

}

PaneMovementBound::PaneMovementBound(PhotoLayout* layout)
    : PaneMovement("\203\171\203\103\203\223\203\157\203\105\203\223\203\150" /* ペインバウンド */, layout)
{
    mSoundJump = NULL;
    mPaneName = "";
    mSoundLand = NULL;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mVelocity = 0.0f;
    mHeight = 0.0f;
    mPaneTrans.x = x;
    mPaneTrans.y = y;
    mPaneTrans.z = z;
    mAccel = 10.0f;
    mGravity = 1.0f;
    mMaxHeight = 1000.0f;
    mReboundRate = 0.5f;
    mFriction = 0.98f;
    mShakeCount = 0;
    mTriggerTiming = 0;
    mTriggerCycle = 1;
}
