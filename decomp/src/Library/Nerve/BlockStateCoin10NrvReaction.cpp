#include "Library/Nerve/BlockStateCoin10NrvReaction.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BlockStateCoin10NrvWaitNextHit.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateCoin10.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void BlockStateCoin10NrvReaction::execute(al::NerveKeeper* a1)
{
    BlockStateCoin10* host = (BlockStateCoin10*)a1->mHost;
    host->mTimer++;
    if (al::isActionEnd(host->mActor)) {
        s32 maxCoinNum = host->mMaxCoinNum;
        if (maxCoinNum >= 0 && (host->mTimer > 0x4B || host->mCoinNum >= maxCoinNum)) {
            host->kill();
            return;
        }
        if (al::isGreaterStep((al::IUseNerve*)host, host->mHitInterval)) al::setNerve((al::LiveActor*)host, &sBlockStateCoin10NrvWaitNextHit);
    }
}
