#include "Layout/CounterMario.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CounterMarioNrvAppear.hpp"
#include "Library/Nerve/CounterMarioNrvEnd.hpp"
#include "Library/Nerve/CounterMarioNrvFlash.hpp"
#include "Library/Nerve/CounterMarioNrvHide.hpp"
#include "Library/Nerve/CounterMarioNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Types.hpp"

void CounterMario::appear()
{
    setPlayerLeftText(this, "TxtMario", rp::getCurrentPlayerLeftNum(), -1);
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sCounterMarioNrvAppear);
}

CounterMario::CounterMario(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\175\203\212\203\111\203\112\203\105\203\223\203\136" /* マリオカウンタ */)
{
    initNerve(&sCounterMarioNrvHide, 0);
    al::initLayoutActor(this, info, "CounterMarioD", NULL);
}

void CounterMarioNrvWait::execute(al::NerveKeeper* a1)
{
    CounterMario* host = (CounterMario*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}

void CounterMarioNrvAppear::execute(al::NerveKeeper* a1)
{
    CounterMario* host = (CounterMario*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isGreaterStep(host, 8)) return;
    al::setNerve((al::LiveActor*)host, &sCounterMarioNrvWait);
}
