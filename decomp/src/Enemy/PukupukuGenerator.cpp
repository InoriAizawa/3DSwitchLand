#include "Enemy/PukupukuGeneratorParts.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/Pukupuku.hpp"
#include "Enemy/PukupukuFromGenerator.hpp"
#include "Enemy/PukupukuGenerator.hpp"
#include "Enemy/PukupukuGeneratorFunctor.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PukupukuFromGeneratorNrvAppear.hpp"
#include "Library/Nerve/PukupukuFromGeneratorNrvMove.hpp"
#include "Library/Nerve/PukupukuGeneratorNrvGenerate.hpp"
#include "Library/Nerve/PukupukuGeneratorNrvStandBy.hpp"
#include "Library/Nerve/PukupukuGeneratorNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern s32 data_003BC2C0;
extern s32 data_003BC2C4;
extern u8 data_003BC2C8[];
extern u8 data_003D6688[];

void PukupukuGenerator::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    PukupukuFromGenerator* pukupuku;
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 64);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    if (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sPukupukuGeneratorNrvGenerate, 0);
    } else {
        copy<2>(&functorBase2.mFunction, (void*)data_003BC2C8);
        field<s32>(&functorBase2, 0x0) = (s32)data_003D5CFC;
        functorBase2.mObject = this;
        s32 v14 = data_003BC2C0;
        s32 v15 = data_003BC2C4;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5CFC;
        functorBase.mObject = this;
        functorBase.mFunction = v14;
        functorBase.mFunctionAdjustment = v15;
        al::listenStageSwitchOnOffA(&((al::IUseStageSwitch&)*this), functorBase, functorBase2);
        al::initNerve(this, &sPukupukuGeneratorNrvStandBy, 0);
    }
    al::initExecutorMapObjMovement(this, info);
    if (al::isExistRail(info)) initRailKeeper(info);
    al::tryGetArg0(&mInterval, info);
    al::tryGetArg1(&mMoveSpeed, info);
    al::tryGetArg2(&mIsStartAppear, info);
    f32 railLength = al::getRailTotalLength(this);
    s32 actorNum = toInt(railLength / mMoveSpeed) / mInterval + 1;
    void* group = operator new(0x14);
    if (group) {
        new (group) al::LiveActorGroup("PukupukuGroup", actorNum);
        field<s32>(group, 0x0) = (s32)data_003D6688;
    }
    void* p3 = group;
    mPukupukuGroup = (al::LiveActorGroup*)group;
    s32 i = 0;
    if (field<s32>(group, 0x8) > 0) {
        do {
            pukupuku = new PukupukuFromGenerator("PukupukuFromGenerator");
            al::initCreateActorWithPlacementInfo((al::LiveActor*)pukupuku, info);
            vcall<void>(p3, 0x0, (s32)pukupuku);
            i++;
        } while (field<s32>(p3, 0x8) > i);
    }
    s32 j = 0;
    if (mPukupukuGroup->mActorNum > 0) {
        do {
            al::LiveActor* actors = mPukupukuGroup->mActors[j];
            j++;
            field<s32>(actors, 0x6C) = (s32)this;
        } while (mPukupukuGroup->mActorNum > j);
    }
    mPukupukuGroup->killAll();
    rp::initItemCoin(this, info, 3);
    makeActorAppeared();
}

PukupukuGenerator::PukupukuGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mInterval = 0x64;
    mMoveSpeed = 15.0f;
    mCoinNum = 0;
    mIsStartAppear = true;
}

void PukupukuFromGenerator::start(bool isUseAppearAnim)
{
    al::onDrawClipping(this);
    al::setSyncRailToStart(this);
    if (!isUseAppearAnim) {
        al::setNerve(this, &sPukupukuFromGeneratorNrvMove);
    } else {
        al::setNerve(this, &sPukupukuFromGeneratorNrvAppear);
    }
    appear();
}

void PukupukuGeneratorNrvWait::execute(al::NerveKeeper* a1)
{
    PukupukuGenerator* host = (PukupukuGenerator*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mInterval)) return;
    al::setNerve(host, &sPukupukuGeneratorNrvGenerate);
}

void PukupukuGeneratorNrvGenerate::execute(al::NerveKeeper* a1)
{
    PukupukuGenerator* host = (PukupukuGenerator*)a1->mHost;
    al::LiveActor* deadActor = host->mPukupukuGroup->getDeadActor();
    if (deadActor) {
        field<f32>(deadActor, 0x60) = host->mMoveSpeed;
        ((PukupukuFromGenerator*)deadActor)->start(host->mIsStartAppear);
    }
    al::setNerve(host, &sPukupukuGeneratorNrvWait);
}
