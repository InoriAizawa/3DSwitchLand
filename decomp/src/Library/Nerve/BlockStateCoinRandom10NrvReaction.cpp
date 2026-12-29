#include "Library/Nerve/BlockStateCoinRandom10NrvReaction.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BlockStateCoinRandom10NrvWaitNextHit.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateCoinRandom10.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void BlockStateCoinRandom10NrvReaction::execute(al::NerveKeeper* a1)
{
    BlockStateCoinRandom10* host = (BlockStateCoinRandom10*)a1->mHost;
    host->mTimer++;
    if (al::isActionEnd(host->mActor)) {
        s32 maxCoinNum = host->mMaxCoinNum;
        if (maxCoinNum >= 0 && (host->mTimer > 0x4B || host->mCoinNum >= maxCoinNum)) {
            host->kill();
            return;
        }
        if (al::isGreaterStep((al::IUseNerve*)host, host->mHitInterval)) al::setNerve((al::LiveActor*)host, &sBlockStateCoinRandom10NrvWaitNextHit);
    }
}
