#include "MapObj/BlindCloudMove.hpp"

#include "Library/KeyPose/KeyPoseMove.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BlindCloud.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BlindCloud::exeMove()
{
    if (al::isFirstStep(this)) {
        s32 keyMoveTime = toInt(al::calcKeyMoveMoveTime(mKeyPoseKeeper));
        if (keyMoveTime > 0) mMoveTime = keyMoveTime;
        f32 keySpeed = al::calcKeyMoveSpeed(mKeyPoseKeeper);
        if (keySpeed > 0.0f) mMoveSpeed = keySpeed;
        s32 moveTime = mMoveTime;
        if (moveTime > 0) {
            mCurrentMoveTime = moveTime;
        } else if (0.0f < mMoveSpeed) {
            f32 keyDistance = al::calcKeyMoveDistance(mKeyPoseKeeper);
            s32 stepNum = toInt(keyDistance / mMoveSpeed);
            mCurrentMoveTime = stepNum;
            if (stepNum <= 0) mCurrentMoveTime = 1;
        }
    }
    f32 rate = al::calcNerveRate(this, mCurrentMoveTime);
    sead::Vector3f* vector3f = al::getTransPtr(this);
    al::calcLerpKeyTrans(vector3f, mKeyPoseKeeper, rate);
    sead::Quatf* quatf = al::getQuatPtr(this);
    al::calcSlerpKeyQuat(quatf, mKeyPoseKeeper, rate);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    al::setTrans(mEdge, *vector3f2);
    if (!al::isGreaterEqualStep(this, mCurrentMoveTime)) return;
    mKeyPoseKeeper->next();
    if (!mKeyPoseKeeper->mIsStop) {
        al::startNerveAction(this, "Wait");
        return;
    }
    al::startNerveAction(this, "Stop");
}
