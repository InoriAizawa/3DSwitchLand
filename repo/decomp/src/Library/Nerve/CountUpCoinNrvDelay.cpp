#include "Library/Nerve/CountUpCoinNrvDelay.hpp"

#include "Item/CountUpCoin.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CountUpCoinNrvCountUp.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void CountUpCoinNrvDelay::execute(al::NerveKeeper* a1)
{
    CountUpCoin* host = (CountUpCoin*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mAppearDelay)) return;
    rp::addCoin();
    al::showModel(host);
    al::setNerve(host, &sCountUpCoinNrvCountUp);
}
