#include "MapObj/BalanceTruckTilt.hpp"

#include "Enemy/PooSpanner.hpp"
#include "Library/Clipping/ClippingDirector.hpp"
#include "Library/Clipping/ClippingFarClipFlag.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/BalanceTruck.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::validateClipping(al::LiveActor* actor)
{
    if (!actor->mFlags.mIsInvalidClipping) return;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mClippingDirector->mActorHolder->validateClipping(actor);
}

bool al::isNearZero(f32 value, f32 tolerance)
{
    if (!(value > 0.0f)) value = -value;
    return value < tolerance ? 1 : 0;
}

void BalanceTruck::updateTilt()
{
    s32 newTiltFrame;
    f32 newBoardAngle;
    s32 rideSide = mRideSide;
    s32 rideSideBefore = mRideSideBefore;
    f32 tiltSpeed = 4.0f;
    f32 tilt = mTilt;
    if (rideSide <= 0) {
        if (rideSide >= 0) {
            f32 levelAngle = 0.0f;
            s32 tiltFrame = mTiltFrame;
            if (!(levelAngle <= tilt)) {
                if (tiltFrame < 0) tiltSpeed = -8.0f / (f32)tiltFrame;
                f32 raisedTilt = tilt + tiltSpeed;
                mTilt = raisedTilt;
                f32 boardAngle = mBoardAngle;
                if (raisedTilt > levelAngle) raisedTilt = levelAngle;
                mTilt = raisedTilt;
                newBoardAngle = boardAngle + 2.0f;
                mBoardAngle = newBoardAngle;
                if (newBoardAngle > levelAngle) goto L4B;
            } else {
                if (tiltFrame > 0) tiltSpeed = 8.0f / (f32)tiltFrame;
                f32 loweredTilt = tilt - tiltSpeed;
                mTilt = loweredTilt;
                f32 raisedBoardAngle = mBoardAngle;
                if (!(loweredTilt > levelAngle)) loweredTilt = levelAngle;
                mTilt = loweredTilt;
                newBoardAngle = raisedBoardAngle - 2.0f;
                mBoardAngle = newBoardAngle;
                if (!(newBoardAngle > levelAngle)) goto L4B;
            }
            levelAngle = newBoardAngle;
        L4B:;
            mBoardAngle = levelAngle;
            goto L4C;
        }
        f32 backTilt = tilt - 2.0f;
        mTilt = backTilt;
        if ((u32)bits(backTilt) >= (u32)(s32)(s32)0xC0800000) backTilt = -4.0f;
        mTilt = backTilt;
        mBoardAngle = backTilt;
        if (rideSideBefore == 0 || mTiltFrame > 0) mTiltFrame = 0;
        newTiltFrame = mTiltFrame - 1;
        mTiltFrame = newTiltFrame;
        if (newTiltFrame <= -0x28) newTiltFrame = -0x28;
    } else {
        f32 frontTilt = tilt + 2.0f;
        mTilt = frontTilt;
        if (frontTilt <= 4.0f) tiltSpeed = frontTilt;
        mTilt = tiltSpeed;
        mBoardAngle = tiltSpeed;
        if (rideSideBefore == 0 || mTiltFrame < 0) mTiltFrame = 0;
        newTiltFrame = mTiltFrame + 1;
        mTiltFrame = newTiltFrame;
        if (newTiltFrame > 0x28) newTiltFrame = 0x28;
    }
    mTiltFrame = newTiltFrame;
L4C:;
    if (rideSideBefore == rideSide) return;
    if (rideSide > 0) {
        al::tryStartAction(this, "Front");
        al::startHitReactionStart(this);
        return;
    }
    if (rideSide >= 0) {
        al::startHitReactionEnd(this);
        al::tryStartAction(this, "Wait");
        return;
    }
    al::tryStartAction(this, "Back");
    al::startHitReactionStart(this);
}
