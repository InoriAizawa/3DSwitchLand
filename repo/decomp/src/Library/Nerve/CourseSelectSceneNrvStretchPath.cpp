#include "Library/Nerve/CourseSelectSceneNrvStretchPath.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectSceneNrvDemoEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void CourseSelectSceneNrvStretchPath::execute(al::NerveKeeper* a1)
{
    CourseSelectScene* host = (CourseSelectScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mLayout->setActive(false);
        host->mCinemaFrame->startClose(-1);
        host->mLayout->hideFrame(false);
        host->mPlayer->startDemo("PathStretch");
        rp::changeBgmVolume(2, 0x14);
    }
    if (al::isStep((al::IUseNerve*)host, 0xF)) host->mWorld->startStretchPath();
    host->updateActors(1);
    if (!al::isGreaterStep((al::IUseNerve*)host, 0xF) || !host->mPlayer->isWait() || !host->mWorld->isWait()) return;
    openNextRoad(host->mCursor->calcSerialIndex());
    host->mLayout->updateCourseStates();
    host->mWorld->updateRoads();
    host->mWorld->updateCurrentCourse();
    al::setNerve((al::LiveActor*)host, &sCourseSelectSceneNrvDemoEnd);
    rp::changeBgmVolume(0, 0x14);
}
