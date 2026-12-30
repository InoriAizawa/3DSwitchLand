#include "Library/Nerve/CourseSelectStateStartNrvKinopioHouse.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"

void CourseSelectStateStartNrvKinopioHouse::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mScene->mLayout->resetFrame();
    al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0, 0xA, 1);
    if (!host->updateDemoStageEnd(true, false)) return;
    host->kill();
}
