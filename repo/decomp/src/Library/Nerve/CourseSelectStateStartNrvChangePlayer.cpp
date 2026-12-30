#include "Library/Nerve/CourseSelectStateStartNrvChangePlayer.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"

void CourseSelectStateStartNrvChangePlayer::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    CourseSelectPlayer* player = host->mScene->mPlayer;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mScene->mLayout->resetFrame();
        player->startDemo("DemoChangePlayer");
    }
    if (!player->isWait()) return;
    host->kill();
}
