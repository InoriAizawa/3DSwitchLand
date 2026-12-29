#include "MapObj/ChildStep.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ChildStepNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void ChildStepNrvWait::execute(al::NerveKeeper* a1)
{
    ChildStep* host = (ChildStep*)a1->mHost;
    sead::Vector3f* trans = al::getTransPtr(host);
    al::multVecPose(trans, host->mParent, host->mLocalOffset);
}

bool ChildStep::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    al::LiveActor* parent = mParent;
    return parent->receiveMsg(msg, other, self);
}

void ChildStep::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sChildStepNrvWait, 0);
    sead::Vector3f* trans = &al::getTrans(this);
    al::calcTransLocalOffset(&mLocalOffset, mParent, *trans);
    makeActorAppeared();
}
