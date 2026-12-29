#include "Library/Nerve/BarrelNrvFall.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/Nerve/BarrelNrvFallFirst.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/Barrel.hpp"
#include "System/StaticInitializersPackunFire.hpp"

const char* BarrelNrvFall::getActionName()
{
    return "Fall";
}

void BarrelNrvFall::execute(al::NerveKeeper* a1)
{
    Barrel* host = (Barrel*)a1->mHost;
    bool isOnGround = al::isOnGround_002684F8(host, 0);
    host->controlRolling(isOnGround);
    host->rotateByRolling(isOnGround);
    if (!isOnGround) return;
    al::isNerve(host, &sBarrelNrvFallFirst);
    al::startNerveAction(host, "Move");
}
