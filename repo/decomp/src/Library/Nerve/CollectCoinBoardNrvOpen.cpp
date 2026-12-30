#include "Library/Nerve/CollectCoinBoardNrvOpen.hpp"

#include "Layout/CollectCoinBoard.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CollectCoinBoardNrvOpen::execute(al::NerveKeeper* a1)
{
    CollectCoinBoard* host = (CollectCoinBoard*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Open");
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}
