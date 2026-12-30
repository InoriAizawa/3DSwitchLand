#include "Library/Nerve/CoinCollectNrvBound.hpp"

#include "Item/CoinCollect.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CoinCollectNrvBound::execute(al::NerveKeeper* a1)
{
    ((CoinCollect*)a1->mHost)->exeBound();
}
