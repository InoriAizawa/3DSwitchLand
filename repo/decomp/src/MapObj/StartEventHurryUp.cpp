#include "MapObj/StartEventHurryUp.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Demo/StartEvent.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Audio/BgmFanfareStart.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/StartEventHurryUpNrvAppear.hpp"
#include "Library/Nerve/StartEventHurryUpNrvEnd.hpp"
#include "Library/Nerve/StartEventHurryUpNrvStandBy.hpp"
#include "Library/Nerve/StartEventHurryUpNrvWait.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void StartEventHurryUp::init(const al::ActorInitInfo& info)
{
    al::initExecutor(this, info, "\203\146\203\202[Movement]" /* デモ[Movement] */);
    al::initActorPoseTRSV(this);
    al::initNerve(this, &sStartEventHurryUpNrvStandBy, 0);
    mFade = new DualWipe("\203\164\203\106\201\133\203\150(\217\343\211\346\226\312)" /* フェード(上画面) */, "WipeFadeBlack", "WipeFadeBlackD", *info.mLayoutInitInfo, 0);
    al::LayoutActor* p2 = new al::LayoutActor("\203\136\203\103\203\175\201\133" /* タイマー */);
    mTimer = p2;
    al::initLayoutActor(p2, *info.mLayoutInitInfo, "CounterTimeLimit", "HurryUp");
    makeActorDead();
}

void StartEventHurryUp::appear()
{
    al::setNerve(this, &sStartEventHurryUpNrvStandBy);
    mFade->closeEnd();
    al::LiveActor::appear();
}

StartEventHurryUp::StartEventHurryUp(const sead::SafeString& name)
    : StartEvent(name)
{
    mFade = NULL;
    mTimer = NULL;
}

void StartEventHurryUpNrvEnd::execute(al::NerveKeeper* a1)
{
    StartEventHurryUp* host = (StartEventHurryUp*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host->mTimer, "HurryUpEnd");
    if (!al::isLayoutAnimEnd(host->mTimer)) return;
    host->mFade->startOpen(-1);
    al::LayoutActor* timer = host->mTimer;
    timer->kill();
    rp::endPuppet(NULL);
    host->kill();
}

void StartEventHurryUpNrvWait::execute(al::NerveKeeper* a1)
{
    StartEventHurryUp* host = (StartEventHurryUp*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host->mTimer, "HurryUpWait");
    if (!al::isGreaterStep(host, 5)) return;
    al::setNerve(host, &sStartEventHurryUpNrvEnd);
}

void StartEventHurryUpNrvAppear::execute(al::NerveKeeper* a1)
{
    StartEventHurryUp* host = (StartEventHurryUp*)a1->mHost;
    if (al::isFirstStep(host)) {
        s32 timeLeftToShow = getTimeLeftToShow();
        setTimeText(host->mTimer, "TxtTime", timeLeftToShow);
        al::LayoutActor* timer = host->mTimer;
        timer->appear();
        al::startLayoutAnim(host->mTimer, "HurryUpAppear");
        al::startStageBgm("Stage");
        al::pauseStageBgm(0);
        al::startFanfareBgm("HurryUp");
    }
    if (!al::isLayoutAnimEnd(host->mTimer)) return;
    al::setNerve(host, &sStartEventHurryUpNrvWait);
}

void StartEventHurryUpNrvStandBy::execute(al::NerveKeeper* a1)
{
    StartEventHurryUp* host = (StartEventHurryUp*)a1->mHost;
    if (!rp::tryStartPuppet(NULL)) return;
    al::setNerve(host, &sStartEventHurryUpNrvAppear);
}
