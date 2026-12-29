#include "Library/Nerve/CoinChargerNrvEnd.hpp"

#include "Item/CoinCollect.hpp"
#include "Item/CoinCollectParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Nerve/CoinCollectNrvMove.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CoinCollect::startMove()
{
    al::setNerve(this, &sCoinCollectNrvMove);
}

void CoinChargerNrvEnd::execute(al::NerveKeeper* a1)
{

}
