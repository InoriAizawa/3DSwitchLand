#include "Library/Nerve/SpikeStickNrvMoveSign.hpp"

#include "Library/KeyPose/KeyPoseMove.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/SpikeStick.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Types.hpp"

const char* SpikeStickNrvMoveSign::getActionName()
{
    return "MoveSign";
}

void SpikeStickNrvMoveSign::execute(al::NerveKeeper* a1)
{
    SpikeStick* host = (SpikeStick*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReaction(host, "\227\134\222\233" /* 予兆 */);
        f32 moveDistance = al::calcKeyMoveDistance(host->mKeyPoseKeeper);
        host->mMoveSignRate = host->mMoveSignDistance / moveDistance;
    }
    f32 rate = al::calcNerveRate(host, 0, 0xA);
    f32 transRate = host->mMoveSignRate * rate;
    sead::Vector3f* vector3f = al::getTransPtr(host);
    al::calcLerpKeyTrans(vector3f, host->mKeyPoseKeeper, transRate);
    f32 quatRate = al::lerpValue(rate, -0.5f, 0.0f);
    sead::Quatf* quatf = al::getQuatPtr(host);
    al::calcSlerpKeyQuat(quatf, host->mKeyPoseKeeper, quatRate);
    if (!al::isStep(host, 0x19)) return;
    al::startNerveAction(host, "MoveFront");
}
