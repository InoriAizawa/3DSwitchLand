#include "Item/ItemAppear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__LayoutAppearWaitNrvAppear.hpp"
#include "Library/Nerve/al__LayoutAppearWaitNrvWait.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"

void al::LayoutAppearWait::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sLayoutAppearWaitNrvAppear);
}

void al::LayoutAppearWaitNrvWait::execute(al::NerveKeeper* a1)
{
    al::LayoutAppearWait* host = (al::LayoutAppearWait*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}

void al::LayoutAppearWaitNrvAppear::execute(al::NerveKeeper* a1)
{
    al::LayoutAppearWait* host = (al::LayoutAppearWait*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sLayoutAppearWaitNrvWait);
}
