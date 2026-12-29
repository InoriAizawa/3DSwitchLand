#include "Enemy/FugumannenGeneratorParts.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Fugumannen.hpp"
#include "Enemy/FugumannenFromGenerator.hpp"
#include "Enemy/FugumannenGenerator.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/FugumannenGeneratorNrvGenerate.hpp"
#include "Library/Nerve/FugumannenGeneratorNrvSwitchWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BAD70;
extern s32 data_003BAD74;
extern u8 data_003BAD78[];
extern u8 data_003D6694[];

void FugumannenGenerator::init(const al::ActorInitInfo& info)
{
    al::FunctorBase stopFunctor;
    al::FunctorBase startFunctor;
    FugumannenFromGenerator* fugumannen;
    al::initActorPoseTFSV(this);
    al::initActorSRT(this, info);
    al::initActorClipping(this, info);
    al::initGroupClipping(this, info, 64);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    if (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sFugumannenGeneratorNrvGenerate, 0);
    } else {
        copy<2>(&stopFunctor.mFunction, (void*)data_003BAD78);
        field<s32>(&stopFunctor, 0x0) = (s32)data_003D5D1C;
        stopFunctor.mObject = this;
        s32 v14 = data_003BAD70;
        s32 v15 = data_003BAD74;
        field<s32>(&startFunctor, 0x0) = (s32)data_003D5D1C;
        startFunctor.mObject = this;
        startFunctor.mFunction = v14;
        startFunctor.mFunctionAdjustment = v15;
        al::listenStageSwitchOnOffA(&((al::IUseStageSwitch&)*this), startFunctor, stopFunctor);
        al::initNerve(this, &sFugumannenGeneratorNrvSwitchWait, 0);
    }
    al::initExecutorMapObjMovement(this, info);
    if (al::isExistRail(info)) initRailKeeper(info);
    al::tryGetArg0(&mGenerateInterval, info);
    al::tryGetArg1(&mMoveSpeed, info);
    f32 railLength = al::getRailTotalLength(this);
    s32 fugumannenNum = toInt(railLength / mMoveSpeed) / mGenerateInterval + 1;
    void* p = operator new(0x14);
    if (p) {
        new (p) al::LiveActorGroup("FugumannenGroup", fugumannenNum);
        field<s32>(p, 0x0) = (s32)data_003D6694;
    }
    void* fugumannenGroup = p;
    mFugumannenGroup = (al::LiveActorGroup*)p;
    s32 i = 0;
    if (field<s32>(p, 0x8) > 0) {
        do {
            fugumannen = new FugumannenFromGenerator("Fugumannen");
            al::initCreateActorWithPlacementInfo((al::LiveActor*)fugumannen, info);
            vcall<void>(fugumannenGroup, 0x0, (s32)fugumannen);
            i++;
        } while (field<s32>(fugumannenGroup, 0x8) > i);
    }
    s32 j = 0;
    if (mFugumannenGroup->mActorNum > 0) {
        do {
            al::LiveActor* actors = mFugumannenGroup->mActors[j];
            j++;
            field<s32>(actors, 0x68) = (s32)this;
        } while (mFugumannenGroup->mActorNum > j);
    }
    mFugumannenGroup->killAll();
    rp::initItemPopCoin(this, info, 9);
    rp::initItemCountUpCoin(this, info, 9);
    makeActorAppeared();
}

FugumannenGenerator::FugumannenGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mGenerateInterval = 0x64;
    mMoveSpeed = 15.0f;
    mCoinAppearNum = 0;
}
