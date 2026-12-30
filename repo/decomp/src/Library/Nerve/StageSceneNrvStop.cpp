#include "Library/Nerve/StageSceneNrvStop.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmDirectorPause.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageSceneNrvDemo.hpp"
#include "Library/Nerve/StageSceneNrvPlay.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/StageScene.hpp"

void StageSceneNrvStop::execute(al::NerveKeeper* a1)
{
    StageScene* host = (StageScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::pauseBeatStageBgm();
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, host->mPlayStopFrame)) return;
    host->mIsRequestedPlayStop = false;
    host->mPlayStopDelay = 0;
    al::setNerve((al::LiveActor*)host, &sStageSceneNrvPlay);
    al::resumeBeatStageBgm();
}
