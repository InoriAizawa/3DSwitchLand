#include "MapObj/CandlestandObserver.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/HitReactionStopScene.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/CandlestandNrvOff.hpp"
#include "Library/Nerve/CandlestandObserverNrvComplete.hpp"
#include "Library/Nerve/CandlestandObserverNrvWait.hpp"
#include "Library/Nerve/ClockMapPartsNrvStandBy.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/Candlestand.hpp"
#include "MapObj/ClockMapParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern u8 data_003D6628[];

void ClockMapParts::startByStageSwitch()
{
    if (!al::isNerve(this, &sClockMapPartsNrvStandBy)) return;
    al::startNerveAction(this, "Rotate");
}

void CandlestandObserver::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initActorSRT(this, info);
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    mCompleteSeType = -1;
    al::tryGetArg0(&mCompleteSeType, info);
    s32 childNum = al::calcLinkChildNum(info);
    void* group = operator new(0x14);
    if (group) {
        new (group) al::LiveActorGroup("CandlestandGroup", childNum);
        field<s32>(group, 0x0) = (s32)data_003D6628;
    }
    mCandlestandGroup = (al::LiveActorGroup*)group;
    for (s32 i = 0; i < childNum; i++) {
        Candlestand* candlestand_ = new Candlestand("Candlestand");
        al::initLinksActor((al::LiveActor*)candlestand_, info, i);
        al::LiveActorGroup* candlestandGroup = mCandlestandGroup;
        candlestandGroup->registerActor((al::LiveActor*)candlestand_);
    }
    al::initExecutorMapObjMovement(this, info);
    al::initNerve(this, &sCandlestandObserverNrvWait, 0);
    al::initActorSeKeeper(this, sead::SafeString("CandlestandObserver"), 4);
    makeActorAppeared();
}

CandlestandObserver::CandlestandObserver(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mCompleteSeType = -1;
    mCandlestandGroup = NULL;
}

bool Candlestand::isBurning()
{
    s32 v2;
    if (al::isNerve(this, &sCandlestandNrvOff)) {
        v2 = 0;
    } else {
        v2 = 1;
    }
    return v2;
}

const char* ClockMapPartsNrvStandBy::vf08()
{
    return "StandBy";
}

void ClockMapPartsNrvStandBy::execute(al::NerveKeeper* a1)
{

}

void CandlestandObserverNrvWait::execute(al::NerveKeeper* a1)
{
    s32 i = 0;
    CandlestandObserver* host = (CandlestandObserver*)a1->mHost;
    if (host->mCandlestandGroup->mActorNum > 0) {
        while (((Candlestand*)host->mCandlestandGroup->mActors[i])->isBurning()) {
            i++;
            if (host->mCandlestandGroup->mActorNum <= i) goto L13;
        }
        return;
    }
L13:;
    al::setNerve(host, &sCandlestandObserverNrvComplete);
}

void CandlestandObserverNrvComplete::execute(al::NerveKeeper* a1)
{
    CandlestandObserver* host = (CandlestandObserver*)a1->mHost;
    if (!al::isStep(host, 4)) return;
    al::requestStopScene(0);
    s32 completeSeType = host->mCompleteSeType;
    if (completeSeType == -1) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyRiddleS");
    } else if (completeSeType == 0) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyRiddleZelda");
    } else if (completeSeType == 1) {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyRiddleZeldaLike");
    }
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*host));
}
