#include "Enemy/BombHeiGenerator.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Movement/TurnFrontToDirH.hpp"
#include "Library/Nerve/BombHeiGeneratorNrvGenerate.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D66C4[];

void BombHeiGenerator::init(const al::ActorInitInfo& info)
{
    BombHei* bombHei_;
    al::initNerve(this, &sBombHeiGeneratorNrvGenerate, 0);
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initExecutorEnemyMovement(this, info);
    al::tryGetArg0(&mBombHeiNum, info);
    al::tryGetArg1(&mInterval, info);
    void* group = operator new(0x14);
    if (group) {
        new (group) al::LiveActorGroup("BombHeiGroup", mBombHeiNum);
        field<s32>(group, 0x0) = (s32)data_003D66C4;
    }
    void* bombHeiGroup = group;
    mBombHeiGroup = (al::LiveActorGroup*)group;
    s32 i = 0;
    if (field<s32>(group, 0x8) > 0) {
        do {
            bombHei_ = new BombHei("BombHei");
            al::initCreateActorNoPlacementInfo((al::LiveActor*)bombHei_, info);
            vcall<void>(bombHeiGroup, 0x0, (s32)bombHei_);
            i++;
        } while (field<s32>(bombHeiGroup, 0x8) > i);
    }
    for (s32 j = 0; mBombHeiGroup->mActorNum > j; j++) {
        al::LiveActor* actors = mBombHeiGroup->mActors[j];
        actors->kill();
    }
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

BombHeiGenerator::BombHeiGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mInterval = 0x5A;
    mBombHeiNum = 3;
    mBombHeiGroup = NULL;
}

void BombHeiGeneratorNrvGenerate::execute(al::NerveKeeper* a1)
{
    BombHeiGenerator* host = (BombHeiGenerator*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::LiveActor* deadActor = host->mBombHeiGroup->getDeadActor();
        if (deadActor) {
            al::setTrans(deadActor, al::getTrans(host));
            sead::Vector3f* vector3f = &al::getFront(host);
            al::turnFrontToDirDegreeH(deadActor, al::getFrontPtr(deadActor), *vector3f, 180.0f);
            deadActor->appear();
        }
    }
    if (!al::isGreaterEqualStep(host, host->mInterval)) return;
    al::setNerve(host, &sBombHeiGeneratorNrvGenerate);
}
