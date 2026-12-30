#include "Item/CoinRingState.hpp"

#include "Item/CoinRing.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/CoinRingNrvChargeCoin.hpp"
#include "Library/Nerve/CoinRingNrvGot.hpp"
#include "Library/Nerve/CoinRingNrvTimeUp.hpp"
#include "Library/Nerve/NerveTypes.hpp"

bool CoinRing::isTimeUp()
{
    return al::isNerve(this, &sCoinRingNrvTimeUp);
}

bool CoinRing::isGot()
{
    bool isCharge;
    if (!al::isNerve(this, &sCoinRingNrvGot)) {
        isCharge = al::isNerve(this, &sCoinRingNrvChargeCoin);
        if (!isCharge) return isCharge;
    }
    isCharge = true;
    return isCharge;
}
