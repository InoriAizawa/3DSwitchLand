#include "Demo/StartEventDoor.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Demo/StartEvent.hpp"
#include "Demo/StartEventDoorInfo.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/PaneTextBuffer.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/StartEventDoorNrvStandBy.hpp"
#include "Library/Nerve/StartEventDoorNrvStart.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern StartEventDoorInfo sStartEventDoorInfos[3];

void StartEventDoor::init(const al::ActorInitInfo& info)
{
    const char* b20;
    b20 = "";
    al::tryGetObjectName(&b20, info);
    const char* p = b20;
    s32 i = 0;
    while (!al::isEqualString(sStartEventDoorInfos[i].mObjectName, p)) {
        i++;
        if (i < 3) continue;
    L42:;
        makeActorDead();
        return;
    }
    s32 v4 = i * 3;
    s32 info_ = (v4 << 2) + (s32)sStartEventDoorInfos;
    if ((v4 << 2) + (s32)sStartEventDoorInfos == 0) goto L42;
    mOpenStep = field<s32>(info_, 0x4);
    unk68 = field<s32>(info_, 0x8);
    al::initExecutor(this, info, "\203\146\203\202[Movement]" /* デモ[Movement] */);
    al::initActorPoseTRSV(this);
    s32 v10 = (s32)b20;
    if (v10 != 0) al::initActorSeKeeper(this, sead::SafeString((const char*)v10), 4);
    mWipe = new DualWipe("\203\164\203\106\201\133\203\150(\217\343\211\346\226\312)" /* フェード(上画面) */, "WipeFadeBlack", "WipeFadeBlackD", *info.mLayoutInitInfo, 0);
    al::initNerve(this, &sStartEventDoorNrvStandBy, 0);
    goto L42;
}

void StartEventDoor::appear()
{
    al::setNerve(this, &sStartEventDoorNrvStandBy);
    mWipe->closeEnd();
    al::LiveActor::appear();
}

StartEventDoor::StartEventDoor(const sead::SafeString& name)
    : StartEvent(name)
{
    unk68 = 0x1E;
    mOpenStep = 0x2D;
    mWipe = NULL;
}

s32 StartEventDoor::getWipeOpenStep()
{
    return unk68;
}

void StartEventDoorNrvStart::execute(al::NerveKeeper* a1)
{
    StartEventDoor* host = (StartEventDoor*)a1->mHost;
    if (al::isFirstStep(host)) al::startSeByAction(&((al::IUseAudioKeeper&)*host), "Start");
    if (!al::isGreaterStep(host, host->mOpenStep)) return;
    host->mWipe->startOpen(-1);
    al::startStageBgm("Stage");
    rp::endPuppet(NULL);
    host->kill();
}

void StartEventDoorNrvStandBy::execute(al::NerveKeeper* a1)
{
    StartEventDoor* host = (StartEventDoor*)a1->mHost;
    if (!rp::tryStartPuppet(NULL)) return;
    al::setNerve(host, &sStartEventDoorNrvStart);
}
