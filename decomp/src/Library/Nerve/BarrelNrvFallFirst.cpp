#include "Library/Nerve/BarrelNrvFallFirst.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/Barrel.hpp"
#include "System/StaticInitializersPackunFire.hpp"

const char* BarrelNrvFallFirst::getActionName()
{
    return "FallFirst";
}

void BarrelNrvFallFirst::execute(al::NerveKeeper* a1)
{
    Barrel* host = (Barrel*)a1->mHost;
    bool isOnGround = al::isOnGround_002684F8(host, 0);
    host->controlRolling(isOnGround);
    host->rotateByRolling(isOnGround);
    if (!isOnGround) return;
    al::isNerve(host, &sBarrelNrvFallFirst);
    al::startNerveAction(host, "Move");
}
