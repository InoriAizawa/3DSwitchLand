#include "Library/Nerve/TitleSceneNrvTimeOut.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvTimeOutEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleScene.hpp"
#include "Sequence/ProductStateTitleNrvTitle.hpp"

void TitleSceneNrvTimeOut::execute(al::NerveKeeper* a1)
{
    TitleScene* host = (TitleScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->stopTitleBgm(0xA);
        al::stopAllBgm(0xA);
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0xA)) return;
    al::setNerve((al::LiveActor*)host, &sTitleSceneNrvTimeOutEnd);
}
