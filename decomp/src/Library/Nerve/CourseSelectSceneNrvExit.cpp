#include "Library/Nerve/CourseSelectSceneNrvExit.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sound/HeadphoneFilter.hpp"

void CourseSelectSceneNrvExit::execute(al::NerveKeeper* a1)
{
    CourseSelectScene* host = (CourseSelectScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mLayout->setActive(false);
        stopBgm(0x1E);
    }
    al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\203\164\203\106\201\133\203\150" /* コースセレクトフェード */, 0xF, 0, 1);
    if (!al::updateNerveState((al::IUseNerve*)host)) {
        host->updateActors(0);
        return;
    }
    host->kill();
}
