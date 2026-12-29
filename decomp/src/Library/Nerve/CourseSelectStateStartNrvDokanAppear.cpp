#include "Library/Nerve/CourseSelectStateStartNrvDokanAppear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoSceneObjHolderCut.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectStateStartNrvSave.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"

void CourseSelectStateStartNrvDokanAppear::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mCinemaFrame->startWait();
        host->mScene->mPlayer->hide();
    }
    if (al::isStep((al::IUseNerve*)host, 0x1E)) {
        ((DemoSceneObjHolder*)host->mDokanWorldMapMtx)->appear();
        ((DemoSceneObjHolder*)host->mDokanWorldMapMtx)->startCut(0);
    }
    if (al::isStep((al::IUseNerve*)host, 0x46)) ((DemoSceneObjHolder*)host->mDokanWorldMapMtx)->startCut(1);
    if (al::isStep((al::IUseNerve*)host, 0x97)) ((DemoSceneObjHolder*)host->mDokanWorldMapMtx)->startCut(2);
    if (!al::isStep((al::IUseNerve*)host, 0xE4)) return;
    ((DemoSceneObjHolder*)host->mDokanWorldMapMtx)->end();
    host->mScene->mPlayer->startWait();
    al::setNerve((al::LiveActor*)host, &sCourseSelectStateStartNrvSave);
}
