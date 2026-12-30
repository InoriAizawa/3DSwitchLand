#include "Library/Nerve/ProductStateStageNrvLoadKoopaLastDoor.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvPlay.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ProductStateStageNrvLoadKoopaLastDoor::execute(al::NerveKeeper* a1)
{
    ProductStateStage* host = (ProductStateStage*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mAudioKeeper->startSeByName("SeOjKoopaThirdLastGateClose", 0);
        host->startSceneInit(host->mNextStartParam);
    }
    if (!host->mInitializeThread->tryWaitDone()) return;
    host->mInitializeThread = NULL;
    rp::endDrawCapturedScreen(host->mProductSequence);
    host->mProductSequence->mWipeHolder->startOpenAll();
    al::setNerve((al::LiveActor*)host, &sProductStateStageNrvPlay);
}
