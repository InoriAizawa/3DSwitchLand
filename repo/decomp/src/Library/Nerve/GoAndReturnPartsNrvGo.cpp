#include "Library/Nerve/GoAndReturnPartsNrvGo.hpp"

#include "Library/KeyPose/KeyPoseMove.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/GoAndReturnParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void GoAndReturnPartsNrvGo::execute(al::NerveKeeper* a1)
{
    GoAndReturnParts* host = (GoAndReturnParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartActionIfExist(host, "GoLoop");
        s32 moveTime_ = toInt(al::calcKeyMoveMoveTime(host->mKeyPoseKeeper));
        if (moveTime_ > 0) host->mMoveTime = moveTime_;
        f32 speed = al::calcKeyMoveSpeed(host->mKeyPoseKeeper);
        if (speed > 0.0f) host->mSpeed = speed;
        s32 moveTime = host->mMoveTime;
        if (moveTime > 0) {
            host->mMoveStep = moveTime;
        } else if (0.0f < host->mSpeed) {
            f32 distance = al::calcKeyMoveDistance(host->mKeyPoseKeeper);
            s32 moveStep = toInt(distance / host->mSpeed);
            host->mMoveStep = moveStep;
            if (moveStep <= 0) host->mMoveStep = 1;
        }
    }
    f32 rate = al::calcNerveRate(host, host->mMoveStep);
    sead::Vector3f* trans = al::getTransPtr(host);
    al::calcLerpKeyTrans(trans, host->mKeyPoseKeeper, rate);
    sead::Quatf* quat = al::getQuatPtr(host);
    al::calcSlerpKeyQuat(quat, host->mKeyPoseKeeper, rate);
    if (!al::isGreaterEqualStep(host, host->mMoveStep)) return;
    host->mKeyPoseKeeper->next();
    al::startNerveAction(host, "GoEnd");
}

const char* GoAndReturnPartsNrvGo::getActionName()
{
    return "Go";
}
