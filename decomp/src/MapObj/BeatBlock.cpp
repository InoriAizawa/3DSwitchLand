#include "MapObj/BeatBlock.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BeatBlockNrvAppear.hpp"
#include "Library/Nerve/BeatBlockNrvHide.hpp"
#include "Library/Nerve/BeatBlockNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"

extern const char* sBeatBlockColorNames[3];

void BeatBlock::init(const al::ActorInitInfo& info)
{
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sBeatBlockNrvWait, 0);
    al::validateClipping(this);
    mOrder = 0;
    al::tryGetArg0(&mOrder, info);
    al::setNerve(this, &sBeatBlockNrvHide);
    mIsExistDisappearAction = al::tryStartActionIfExist(this, "Disappear");
    al::tryStartMtpAnimIfExist(this, sBeatBlockColorNames[mOrder]);
    if (!mIsExistDisappearAction) {
        makeActorDead();
        return;
    }
    makeActorAppeared();
}

BeatBlock::BeatBlock(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mOrder = 0;
    mIsExistDisappearAction = false;
}

void BeatBlockNrvHide::execute(al::NerveKeeper* a1)
{
    BeatBlock* host = (BeatBlock*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::invalidateCollisionParts(host);
}

void BeatBlockNrvWait::execute(al::NerveKeeper* a1)
{
    BeatBlock* host = (BeatBlock*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
}

void BeatBlockNrvAppear::execute(al::NerveKeeper* a1)
{
    BeatBlock* host = (BeatBlock*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateCollisionParts(host);
    al::tryStartActionIfExist(host, "Appear");
    al::startHitReactionAppear(host);
    al::setNerve(host, &sBeatBlockNrvWait);
}
