#include "Library/Nerve/CollectCoinBoardNrvLock.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CollectCoinBoard.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CollectCoinBoardNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void CollectCoinBoardNrvLock::execute(al::NerveKeeper* a1)
{
    CollectCoinBoard* host = (CollectCoinBoard*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Lock");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sCollectCoinBoardNrvWait);
}
