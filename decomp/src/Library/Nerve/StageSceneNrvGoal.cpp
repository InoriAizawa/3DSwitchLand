#include "Library/Nerve/StageSceneNrvGoal.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterHolderForceShow.hpp"
#include "Layout/CounterTimeLimit.hpp"
#include "Layout/CourseClear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/GyroLauncherNrvAim.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/StageSceneNrvClear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Scene/IUseGoal.hpp"
#include "Scene/StageScene.hpp"

void StageSceneNrvGoal::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        CounterTimeLimit* counterTimeLimit = host->mCounterTimeLimit;
        if (counterTimeLimit) counterTimeLimit->stop();
        rp::forceShowCounterCoin();
        rp::invalidateStageOperation();
        al::invalidateCameraWave();
    }
    IUseGoal* poleGoal = host->mPoleGoal;
    if (poleGoal->isShowClear()) {
        CourseClear* courseClearText = host->mCourseClearText;
        if (!courseClearText->mIsAlive) courseClearText->appear();
    }
    host->updatePlay();
    IUseGoal* poleGoal2 = host->mPoleGoal;
    if (!poleGoal2->isDemoEnd()) return;
    rp::endForceShowCounterCoin();
    al::setNerve((al::LiveActor*)host, &sStageSceneNrvClear);
    host->kill();
}
