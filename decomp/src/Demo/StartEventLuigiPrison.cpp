#include "Demo/StartEventLuigiPrison.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Demo/StartEvent.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Audio/BgmFanfareStart.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/StartEventLuigiPrisonNrvDemo.hpp"
#include "Library/Nerve/StartEventLuigiPrisonNrvDemoEnd.hpp"
#include "Library/Nerve/StartEventLuigiPrisonNrvHurryUpAppear.hpp"
#include "Library/Nerve/StartEventLuigiPrisonNrvHurryUpEnd.hpp"
#include "Library/Nerve/StartEventLuigiPrisonNrvHurryUpWait.hpp"
#include "Library/Nerve/StartEventLuigiPrisonNrvWaitPuppet.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "Sound/BgmStartByName.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void StartEventLuigiPrison::init(const al::ActorInitInfo& info)
{
    al::initExecutor(this, info, "\203\146\203\202[Movement]" /* デモ[Movement] */);
    mFadeUpper = new al::WipeSimple("\203\164\203\106\201\133\203\150(\217\343\211\346\226\312)" /* フェード(上画面) */, "WipeFadeBlack", *info.mLayoutInitInfo, "Demo");
    mFadeLower = new al::WipeSimple("\215\225\203\164\203\106\201\133\203\150(\211\272\211\346\226\312)" /* 黒フェード(下画面) */, "WipeFadeBlackD", *info.mLayoutInitInfo, "Demo");
    al::LayoutActor* timer = new al::LayoutActor("\203\136\203\103\203\175\201\133" /* タイマー */);
    mTimer = timer;
    al::initLayoutActor(timer, *info.mLayoutInitInfo, "CounterTimeLimit", "HurryUp");
    mSoundListenerChanger = new SoundListenerChanger();
    mSceneObjHolder = rp::createDemoSceneObjHolder("DemoStartLuigiPrisonStage", info, -1, NULL, false);
    al::initNerve(this, &sStartEventLuigiPrisonNrvWaitPuppet, 0);
    makeActorDead();
}

void StartEventLuigiPrison::appear()
{
    al::setNerve(this, &sStartEventLuigiPrisonNrvWaitPuppet);
    mFadeUpper->startWait();
    mFadeLower->startWait();
    mSoundListenerChanger->start("\203\146\203\202" /* デモ */);
    al::LiveActor::appear();
}

StartEventLuigiPrison::StartEventLuigiPrison(const sead::SafeString& name)
    : StartEvent(name)
{
    mSceneObjHolder = NULL;
    mFadeUpper = NULL;
    mFadeLower = NULL;
    mTimer = NULL;
    mSoundListenerChanger = NULL;
}

void StartEventLuigiPrisonNrvDemo::execute(al::NerveKeeper* a1)
{
    StartEventLuigiPrison* host = (StartEventLuigiPrison*)a1->mHost;
    if (al::isFirstStep(host)) {
        host->mFadeUpper->startOpen(-1);
        host->mSceneObjHolder->startCut(0);
    }
    if ((!host->mSceneObjHolder->isExistPlayer() || !host->mSceneObjHolder->isPlayerCutEnd()) && (!host->mSceneObjHolder->isExistCamera() || !host->mSceneObjHolder->isCameraEnd(0))) return;
    host->mFadeUpper->startWait();
    al::setNerve(host, &sStartEventLuigiPrisonNrvDemoEnd);
}

void StartEventLuigiPrisonNrvDemoEnd::execute(al::NerveKeeper* a1)
{
    StartEventLuigiPrison* host = (StartEventLuigiPrison*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    host->mSoundListenerChanger->end();
    host->mSceneObjHolder->end();
    al::setNerve(host, &sStartEventLuigiPrisonNrvHurryUpAppear);
}

void StartEventLuigiPrisonNrvHurryUpEnd::execute(al::NerveKeeper* a1)
{
    StartEventLuigiPrison* host = (StartEventLuigiPrison*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host->mTimer, "HurryUpEnd");
    if (!al::isLayoutAnimEnd(host->mTimer)) return;
    host->mFadeUpper->startOpen(-1);
    host->mFadeLower->startOpen(-1);
    al::LayoutActor* timer = host->mTimer;
    timer->kill();
    rp::endPuppet(NULL);
    host->kill();
}

void StartEventLuigiPrisonNrvHurryUpWait::execute(al::NerveKeeper* a1)
{
    StartEventLuigiPrison* host = (StartEventLuigiPrison*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host->mTimer, "HurryUpWait");
    if (!al::isGreaterStep(host, 5)) return;
    al::setNerve(host, &sStartEventLuigiPrisonNrvHurryUpEnd);
}

void StartEventLuigiPrisonNrvWaitPuppet::execute(al::NerveKeeper* a1)
{
    StartEventLuigiPrison* host = (StartEventLuigiPrison*)a1->mHost;
    if (!rp::tryStartPuppet(NULL)) return;
    al::startStageBgm("Start");
    if (rp::isCurrentCourseCleared()) {
        al::setNerve(host, &sStartEventLuigiPrisonNrvHurryUpAppear);
        return;
    }
    host->mSceneObjHolder->appear();
    al::setNerve(host, &sStartEventLuigiPrisonNrvDemo);
}

void StartEventLuigiPrisonNrvHurryUpAppear::execute(al::NerveKeeper* a1)
{
    StartEventLuigiPrison* host = (StartEventLuigiPrison*)a1->mHost;
    if (al::isFirstStep(host)) {
        s32 timeLeftToShow = getTimeLeftToShow();
        setTimeText(host->mTimer, "TxtTime", timeLeftToShow);
        al::LayoutActor* timer = host->mTimer;
        timer->appear();
        al::startLayoutAnim(host->mTimer, "HurryUpAppear");
        rp::startBgm("Stage");
        al::startFanfareBgm("HurryUp");
    }
    if (!al::isLayoutAnimEnd(host->mTimer)) return;
    al::setNerve(host, &sStartEventLuigiPrisonNrvHurryUpWait);
}
