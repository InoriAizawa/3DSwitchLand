#include "Library/Nerve/StageSceneNrvKoopaLastDoor.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Scene/StageScene.hpp"

void StageSceneNrvKoopaLastDoor::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        CounterTimeLimit* counterTimeLimit = host->mCounterTimeLimit;
        if (counterTimeLimit) counterTimeLimit->stop();
        al::stopAllBgm(0xF);
        rp::invalidateStageOperation();
        al::invalidateCameraWave();
    }
    host->updatePlay();
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0xF)) return;
    host->kill();
}
