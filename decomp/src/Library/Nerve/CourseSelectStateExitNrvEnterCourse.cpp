#include "Library/Nerve/CourseSelectStateExitNrvEnterCourse.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/SceneUtil.hpp"

void CourseSelectStateExitNrvEnterCourse::execute(al::NerveKeeper* a1)
{
    CourseSelectStateExit* host = (CourseSelectStateExit*)a1->mHost;
    CourseSelectPlayer* player = host->mScene->mPlayer;
    if (al::isFirstStep((al::IUseNerve*)host)) player->startDemoExit("DemoStageStart");
    if (al::isStep((al::IUseNerve*)host, 0x14)) rp::stopBgm(0x13);
    if (al::isStep((al::IUseNerve*)host, 0x28)) {
        host->mScene->mWorld->reactMiniature();
        player->hide();
    }
    if (!al::isStep((al::IUseNerve*)host, 0x41)) return;
    host->kill();
}
