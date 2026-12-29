#include "Library/Nerve/CourseSelectStateExitNrvEnterMysteryBox.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Scene/CourseMiniature.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/SceneUtil.hpp"
#include "Types.hpp"

void CourseSelectWorld::startMysteryBoxIn()
{
    s32 courseIndex = mCourseIndex;
    al::tryStartAction((mCourses.at(courseIndex))->mMiniature->mModel, "In");
}

void CourseSelectStateExitNrvEnterMysteryBox::execute(al::NerveKeeper* a1)
{
    CourseSelectStateExit* host = (CourseSelectStateExit*)a1->mHost;
    CourseSelectPlayer* player = host->mScene->mPlayer;
    if (al::isFirstStep((al::IUseNerve*)host)) player->startDemoExit("DemoMysteryBoxIn");
    if (al::isStep((al::IUseNerve*)host, 0x14)) rp::stopBgm(0x11);
    if (al::isStep((al::IUseNerve*)host, 0x26)) host->mScene->mWorld->startMysteryBoxIn();
    if (!al::isStep((al::IUseNerve*)host, 0x51)) return;
    host->kill();
}
