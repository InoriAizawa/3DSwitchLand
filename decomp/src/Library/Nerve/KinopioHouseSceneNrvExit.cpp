#include "Library/Nerve/KinopioHouseSceneNrvExit.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/KinopioHouseScene.hpp"

void KinopioHouseSceneNrvExit::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::stopAllBgm(0xA);
    if (!al::isStep((al::IUseNerve*)host, 0xA)) return;
    host->kill();
}
