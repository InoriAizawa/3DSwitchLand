#include "Library/Nerve/CounterMarioNrvEnd.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CounterMario.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterMarioNrvHide.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CounterMarioNrvEnd::execute(al::NerveKeeper* a1)
{
    CounterMario* host = (CounterMario*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "End");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sCounterMarioNrvHide);
}
