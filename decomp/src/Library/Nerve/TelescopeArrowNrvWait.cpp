#include "Library/Nerve/TelescopeArrowNrvWait.hpp"

#include "Layout/TelescopeArrow.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void TelescopeArrowNrvWait::execute(al::NerveKeeper* a1)
{
    TelescopeArrow* host = (TelescopeArrow*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}
