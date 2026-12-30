#include "Library/Nerve/CounterMarioNrvFlash.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/CounterMario.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterMarioNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"

void CounterMarioNrvFlash::execute(al::NerveKeeper* a1)
{
    CounterMario* host = (CounterMario*)a1->mHost;
    if (al::isFirstStep(host)) {
        setPlayerLeftText(host, "TxtMario", rp::getCurrentPlayerLeftNum(), -1);
        al::startLayoutAnim(host, "Flash");
    }
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sCounterMarioNrvWait);
}
