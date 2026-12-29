#include "Library/Nerve/CoinChargerNrvStart.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/CoinCharger.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CoinChargerNrvAdd.hpp"
#include "Library/Nerve/CoinChargerNrvEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersPackunFire.hpp"

void CoinChargerNrvStart::execute(al::NerveKeeper* a1)
{
    CoinCharger* host = (CoinCharger*)a1->mHost;
    if (al::isNerve((al::LiveActor*)host, &sCoinChargerNrvAdd) && al::isFirstStep((al::IUseNerve*)host)) {
        rp::addCoin();
        host->mAddedCoinNum++;
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 1)) return;
    if (host->mCoinNum > host->mAddedCoinNum) {
        al::setNerve((al::LiveActor*)host, &sCoinChargerNrvAdd);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sCoinChargerNrvEnd);
}
