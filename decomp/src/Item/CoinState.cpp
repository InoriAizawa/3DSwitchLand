#include "Item/Coin.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/ClockMapPartsNrvWait.hpp"
#include "Library/Nerve/CoinNrvGot.hpp"
#include "Library/Nerve/CoinNrvTimeUp.hpp"
#include "Library/Nerve/NerveTypes.hpp"

bool Coin::isTimeUp()
{
    if (!mLifeTimer) return false;
    return al::isNerve(this, &sCoinNrvTimeUp);
}
