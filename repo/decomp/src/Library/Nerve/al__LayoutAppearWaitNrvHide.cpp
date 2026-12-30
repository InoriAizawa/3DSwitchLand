#include "Library/Nerve/al__LayoutAppearWaitNrvHide.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void al::LayoutAppearWaitNrvHide::execute(al::NerveKeeper* a1)
{
    al::LayoutAppearWait* host = (al::LayoutAppearWait*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Hide");
}
