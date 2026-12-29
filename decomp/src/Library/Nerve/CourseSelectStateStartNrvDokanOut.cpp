#include "Library/Nerve/CourseSelectStateStartNrvDokanOut.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void CourseSelectStateStartNrvDokanOut::execute(al::NerveKeeper* a1)
{
    s32 courseId[2];
    const char* demoName;
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    CourseSelectPlayer* player = host->mScene->mPlayer;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mScene->mLayout->resetFrame();
        new (courseId) CourseId(host->mStartParam->calcSerialIndex());
        if (((CourseId*)courseId)->isSpecialWorld()) {
            demoName = "DemoDokanToSpecialWorldOut";
        } else {
            demoName = "DemoDokanToWorldOut";
        }
        player->startDemo(demoName);
    }
    if (!player->isWait()) return;
    host->kill();
}
