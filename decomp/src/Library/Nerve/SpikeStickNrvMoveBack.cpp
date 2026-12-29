#include "Library/Nerve/SpikeStickNrvMoveBack.hpp"

#include "Library/LiveActor/ActorSight.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SpikeStick.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Types.hpp"

const char* SpikeStickNrvMoveBack::getActionName()
{
    return "MoveBack";
}

void SpikeStickNrvMoveBack::execute(al::NerveKeeper* a1)
{
    SpikeStick* host = (SpikeStick*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* vector3f = &al::getTrans(host);
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        host->mMoveBackStartTrans.z = vector3f->z;
        host->mMoveBackStartTrans.x = x5;
        host->mMoveBackStartTrans.y = y;
        host->mMoveTime = host->calcMoveTime(host->mMoveBackStartTrans);
    }
    f32 rate = al::calcNerveJumpRate(host, host->mMoveTime);
    sead::Vector3f* nextKeyTrans = &al::getNextKeyTrans(host->mKeyPoseKeeper);
    al::lerpVec(al::getTransPtr(host), host->mMoveBackStartTrans, *nextKeyTrans, rate);
    f32 quatRate = al::lerpValue(rate, host->mMoveBackStartRate, 1.5f);
    sead::Quatf* quatf = al::getQuatPtr(host);
    al::calcSlerpKeyQuat(quatf, host->mKeyPoseKeeper, quatRate);
    if (!al::isStep(host, host->mMoveTime)) return;
    host->mKeyPoseKeeper->next();
    al::startNerveAction(host, "WaitBack");
}
