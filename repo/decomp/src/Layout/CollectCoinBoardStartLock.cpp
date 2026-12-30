#include "Item/ItemAppear.hpp"
#include "Layout/CollectCoinBoard.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CollectCoinBoardNrvLock.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void CollectCoinBoard::startLock()
{
    if (al::isNerve((al::LiveActor*)this, &sCollectCoinBoardNrvLock)) return;
    al::setNerve((al::LiveActor*)this, &sCollectCoinBoardNrvLock);
}
