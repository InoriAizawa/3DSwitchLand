#include "Library/Nerve/KinopioHouseSceneNrvStopPlay.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmDirectorPause.hpp"
#include "Library/Audio/BgmStagePause.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/KinopioHouseSceneNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/KinopioHouseScene.hpp"
#include "Scene/KinopioHouseSceneParts.hpp"

void KinopioHouseSceneNrvStopPlay::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::pauseBeatStageBgm();
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, host->mPlayStopFrame)) return;
    host->mIsRequestedPlayStop = false;
    host->mPlayStopDelay = 0;
    al::resumeBeatStageBgm();
    al::setNerve((al::LiveActor*)host, &sKinopioHouseSceneNrvWait);
}
