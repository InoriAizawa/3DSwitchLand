#include "Library/Nerve/TitleSceneNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/TitleScene.hpp"

void TitleSceneNrvEnd::execute(al::NerveKeeper* a1)
{
    TitleScene* host = (TitleScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::stopAllBgm(0x14);
    host->kill();
}
