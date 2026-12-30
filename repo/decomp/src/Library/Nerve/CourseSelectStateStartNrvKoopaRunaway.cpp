#include "Library/Nerve/CourseSelectStateStartNrvKoopaRunaway.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvWorldChange.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/GfxVramPosition.hpp"

void CourseSelectStateStartNrvKoopaRunaway::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mScene->mPlayer->hide();
        host->mScene->mPlayer->mWaitActionName = "WaitPanic";
        host->mCinemaFrame->startWait();
        ((DemoSceneObjHolder*)host->mKoopaRunawayMtx)->appear();
        ((DemoSceneObjHolder*)host->mKoopaRunawayMtx)->startCut(0);
    }
    if (!al::isStep((al::IUseNerve*)host, 0xD7)) return;
    host->mCinemaFrame->startOpen(-1);
    ((DemoSceneObjHolder*)host->mKoopaRunawayMtx)->end();
    al::setNerve((al::LiveActor*)host, &sCourseSelectStateStartNrvWorldChange);
}
