#include "Layout/PaneMovementSwing.hpp"

#include "Layout/PaneMovement.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PaneMovementSwingNrvSwing.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/Pane.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

F3 al::getPaneLocalRotate(al::LayoutActor* layout, const sead::SafeString& paneName)
{
    sead::Vector3f* vector3f = &al::getPane(layout, paneName)->mRotate;
    return pack(vector3f->x, vector3f->y, vector3f->z);
}

void PaneMovementSwing::shake()
{
    if (mIsUseAccel) return;
    f32 accel = mAccel;
    mVelocity = accel;
    PhotoLayout* layout = mLayout;
    PaneMovementSound* soundTrigger = mSoundTrigger;
    if (!(accel > 0.0f)) accel = -accel;
    rp::tryStartPaneMovementSound(layout ? &((al::IUseAudioKeeper&)*layout) : NULL, soundTrigger, accel);
}

void PaneMovementSwing::init(const al::ByamlIter& iter)
{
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
        al::ByamlIter soundSwingIter;
        if (((al::ByamlIter&)iter).tryGetIterByKey(&soundSwingIter, "SoundSwing")) {
            PaneMovementSound* soundSwing = new PaneMovementSound();
            mSoundSwing = soundSwing;
            (soundSwing)->load(soundSwingIter);
        }
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mAccel, "Accel");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mMaxRotate, "MaxRotate");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mReboundRate, "ReboundRate");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mFriction, "Friction");
        ((al::ByamlIter&)iter).tryGetBoolByKey(&mIsUseAccel, "IsUseAccel");
        q1 = al::getPaneLocalRotate(mLayout, mPaneName);
        f32 x13 = q1.v[0];
        f32 x14 = q1.v[1];
        f32 x15 = q1.v[2];
        mPaneRotate.x = x13;
        mPaneRotate.y = x14;
        mPaneRotate.z = x15;
        initNerve(&sPaneMovementSwingNrvSwing, 0);
    }
}

void PaneMovementSwing::reset()
{
    al::setPaneRotate(mLayout, mPaneName, mPaneRotate);
    mRotateOffset = 0.0f;
    mVelocity = 0.0f;
}

void PaneMovementSwing::applyAccel(const sead::Vector3f& accel)
{
    if (mIsUseAccel) mVelocity = mVelocity - accel.x * mAccel;
}

PaneMovementSwing::PaneMovementSwing(PhotoLayout* layout)
    : PaneMovement("\203\171\203\103\203\223\203\130\203\103\203\223\203\117" /* ペインスイング */, layout)
{
    mSoundTrigger = NULL;
    mPaneName = "";
    mSoundSwing = NULL;
    mPaneRotate = *&sead::Vector3f::zero;
    mRotateOffset = 0.0f;
    mVelocity = 0.0f;
    mAccel = 3.0f;
    mMaxRotate = 30.0f;
    mReboundRate = 0.2f;
    mFriction = 0.98f;
    mIsUseAccel = false;
}
