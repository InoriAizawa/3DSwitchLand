#include "Boss/KoopaFireGenerator.hpp"

#include "Boss/KoopaFire.hpp"
#include "Boss/KoopaKillFires.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/KoopaFireGeneratorNrvInterval.hpp"
#include "Library/Nerve/KoopaFireGeneratorNrvShoot.hpp"
#include "Library/Nerve/KoopaFireGeneratorNrvStartDelay.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void KoopaFireGenerator::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 16);
    al::initExecutorMapObjMovement(this, info);
    mFires = new KoopaFires(this, info, "KoopaFire", 0xA);
    al::tryGetArg0(&mLifeTime, info);
    al::tryGetArg1(&mStartDelay, info);
    al::tryGetArg2(&mShootNum, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
    if (mStartDelay <= 0) {
        al::initNerve(this, &sKoopaFireGeneratorNrvShoot, 0);
        return;
    }
    al::initNerve(this, &sKoopaFireGeneratorNrvStartDelay, 0);
}

KoopaFireGenerator::KoopaFireGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mFires = NULL;
    mLifeTime = 0x12C;
    mStartDelay = 0;
    mShootNum = -1;
    mIsFirstShot = true;
}

// The fire breaks what it meets, but only the first thing.
void KoopaFire::setBreakOnce()
{
    mIsCheckBreak = true;
    mIsKillOnCollide = false;
    mIsBreakOnce = true;
}

void KoopaFireGeneratorNrvShoot::execute(al::NerveKeeper* a1)
{
    sead::Vector3f fireVelocity;
    sead::Vector3f velocity;
    KoopaFireGenerator* host = (KoopaFireGenerator*)a1->mHost;
    if (al::isIntervalStep(host, 0x3C)) {
        velocity.setMul(al::getFront(host), 40.0f);
        fireVelocity = velocity;
        sead::Vector3f* trans = &al::getTrans(host);
        KoopaFire* fire = host->mFires->shoot(*trans, fireVelocity, host->mLifeTime, "KoopaFireMiddle");
        if (host->mIsFirstShot) fire->setBreakOnce();
        s32 shootNum = host->mShootNum;
        host->mIsFirstShot = false;
        if (shootNum != -1) {
            host->mShootNum = shootNum - 1;
            if (shootNum == 1) host->kill();
        }
    }
    if (!al::isStep(host, 0x78)) return;
    al::setNerve(host, &sKoopaFireGeneratorNrvInterval);
}

void KoopaFireGeneratorNrvInterval::execute(al::NerveKeeper* a1)
{
    KoopaFireGenerator* host = (KoopaFireGenerator*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0x78)) return;
    al::setNerve(host, &sKoopaFireGeneratorNrvShoot);
}

void KoopaFireGeneratorNrvStartDelay::execute(al::NerveKeeper* a1)
{
    KoopaFireGenerator* host = (KoopaFireGenerator*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mStartDelay)) return;
    al::setNerve(host, &sKoopaFireGeneratorNrvShoot);
}
