#include "Library/KeyPose/KeyPoseMove.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/GoAndReturnParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void GoAndReturnParts::exeReturn()
{
    if (al::isFirstStep(this)) {
        al::tryStartActionIfExist(this, "ReturnLoop");
        s32 keyMoveTime = toInt(al::calcKeyMoveMoveTime(mKeyPoseKeeper));
        if (keyMoveTime > 0) mMoveTime = keyMoveTime;
        f32 keySpeed = al::calcKeyMoveSpeed(mKeyPoseKeeper);
        if (keySpeed > 0.0f) mSpeed = keySpeed;
        s32 moveTime = mMoveTime;
        if (moveTime > 0) {
            mMoveStep = moveTime;
        } else if (0.0f < mSpeed) {
            f32 distance = al::calcKeyMoveDistance(mKeyPoseKeeper);
            s32 moveStep = toInt(distance / mSpeed);
            mMoveStep = moveStep;
            if (moveStep <= 0) mMoveStep = 1;
        }
    }
    f32 rate = al::calcNerveRate(this, mMoveStep);
    sead::Vector3f* trans = al::getTransPtr(this);
    al::calcLerpKeyTrans(trans, mKeyPoseKeeper, rate);
    sead::Quatf* quat = al::getQuatPtr(this);
    al::calcSlerpKeyQuat(quat, mKeyPoseKeeper, rate);
    if (!al::isGreaterEqualStep(this, mMoveStep)) return;
    mKeyPoseKeeper->next();
    al::startNerveAction(this, "ReturnEnd");
}
