#include "Library/Nerve/StageSceneNrvWorldWarp.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/DokanWorldWarp.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Scene/StageScene.hpp"

void StageSceneNrvWorldWarp::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        CounterTimeLimit* counterTimeLimit = host->mCounterTimeLimit;
        if (counterTimeLimit) counterTimeLimit->stop();
        al::stopAllBgm(5);
        rp::invalidateStageOperation();
        al::invalidateCameraWave();
    }
    host->updatePlay();
    DokanWorldWarp* dokanWorldWarp = host->mDokanWorldWarp;
    if (!dokanWorldWarp->isDemoEnd()) return;
    host->kill();
}
