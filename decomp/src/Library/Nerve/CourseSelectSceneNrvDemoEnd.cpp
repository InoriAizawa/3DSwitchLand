#include "Library/Nerve/CourseSelectSceneNrvDemoEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectSceneNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void CourseSelectSceneNrvDemoEnd::execute(al::NerveKeeper* a1)
{
    CourseSelectScene* host = (CourseSelectScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mLayout->setActive(false);
        host->mCinemaFrame->startOpen(-1);
    }
    host->updateActors(1);
    if (host->mCinemaFrame->mIsAlive) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectSceneNrvWait);
}
