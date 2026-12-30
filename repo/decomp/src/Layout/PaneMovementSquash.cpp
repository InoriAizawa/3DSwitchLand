#include "Layout/PaneMovementSquash.hpp"

#include "Layout/PaneMovement.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PaneMovementSquashNrvSquash.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/Pane.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PaneMovementSquash::shake()
{
    f32 accel = mAccel;
    mVelocity = accel;
    PhotoLayout* layout = mLayout;
    PaneMovementSound* soundTrigger = mSoundTrigger;
    if (!(accel > 0.0f)) accel = -accel;
    rp::tryStartPaneMovementSound(layout ? &((al::IUseAudioKeeper&)*layout) : NULL, soundTrigger, accel);
}

void PaneMovementSquash::init(const al::ByamlIter& iter)
{
    bool v;
    F2 q1;
    ((al::ByamlIter&)iter).tryGetStringByKey(&mPaneName, "Pane");
    if (al::isExistPane(mLayout, mPaneName)) {
        al::ByamlIter soundTriggerIter;
        if (((al::ByamlIter&)iter).tryGetIterByKey(&soundTriggerIter, "SoundTrigger")) {
            PaneMovementSound* soundTrigger = new PaneMovementSound();
            mSoundTrigger = soundTrigger;
            (soundTrigger)->load(soundTriggerIter);
        }
        al::ByamlIter soundSquashIter;
        if (((al::ByamlIter&)iter).tryGetIterByKey(&soundSquashIter, "SoundSquash")) {
            PaneMovementSound* soundSquash = new PaneMovementSound();
            mSoundSquash = soundSquash;
            (soundSquash)->load(soundSquashIter);
        }
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mAccel, "Accel");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mMinScale, "MinScale");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mMaxScale, "MaxScale");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mReboundRate, "ReboundRate");
        ((al::ByamlIter&)iter).tryGetFloatByKey(&mFriction, "Friction");
        ((al::ByamlIter&)iter).tryGetBoolByKey(&mIsSameScaleXY, "SameScaleXY");
        q1 = al::getPaneLocalScale(mLayout, mPaneName);
        f32 x13 = q1.v[0];
        f32 x14 = q1.v[1];
        mPaneScale.x = x13;
        mPaneScale.y = x14;
        initNerve(&sPaneMovementSquashNrvSquash, 0);
    }
}

void PaneMovementSquash::reset()
{
    al::setPaneLocalScale(mLayout, mPaneName, mPaneScale);
    mScaleRate = *&sead::Vector2f::ones;
    mVelocity = 0.0f;
}

void PaneMovementSquash::applyAccel(const sead::Vector3f& accel)
{

}

PaneMovementSquash::PaneMovementSquash(PhotoLayout* layout)
    : PaneMovement("\203\171\203\103\203\223\202\302\202\324\202\265" /* ペインつぶし */, layout)
{
    mSoundTrigger = NULL;
    mPaneName = "";
    mSoundSquash = NULL;
    mPaneScale = *&sead::Vector2f::ones;
    mScaleRate = *&sead::Vector2f::ones;
    mVelocity = 0.0f;
    mAccel = 0.1f;
    mMinScale = 0.5f;
    mMaxScale = 1.5f;
    mReboundRate = 0.2f;
    mFriction = 0.95f;
    mIsSameScaleXY = false;
    mSquashCount = 0;
    mSquashCountTimer = 0;
}

F2 al::getPaneLocalScale(al::LayoutActor* actor, const sead::SafeString& paneName)
{
    sead::Vector2f* scale = &al::getPane(actor, paneName)->mScale;
    return pack(scale->x, scale->y);
}
