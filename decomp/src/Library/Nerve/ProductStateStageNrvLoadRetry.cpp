#include "Library/Nerve/ProductStateStageNrvLoadRetry.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CounterMarioInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvPlay.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void ProductStateStageNrvLoadRetry::execute(al::NerveKeeper* a1)
{
    ProductStateStage* host = (ProductStateStage*)a1->mHost;
    bool isFirstStep = al::isFirstStep((al::IUseNerve*)host);
    if (isFirstStep) {
        host->startSceneInit(host->mIsKoopaLastDoor ? host->mNextStartParam : host->mStartParam);
        CounterMarioInfo* retryInfo = host->mRetryInfo;
        retryInfo->appear();
    }
    bool isInitDone = host->mInitializeThread->tryWaitDone();
    if (!isInitDone || host->mRetryInfo->mIsAlive) return;
    host->mInitializeThread = NULL;
    host->mProductSequence->mWipeHolder->startOpenAll();
    rp::endDrawCapturedScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateStageNrvPlay);
}
