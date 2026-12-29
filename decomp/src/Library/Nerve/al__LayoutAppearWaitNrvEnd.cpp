#include "Library/Nerve/al__LayoutAppearWaitNrvEnd.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void al::LayoutAppearWaitNrvEnd::execute(al::NerveKeeper* a1)
{
    al::LayoutAppearWait* host = (al::LayoutAppearWait*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "End");
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}
