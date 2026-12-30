#include "Library/Nerve/DokanGuideNrvWait.hpp"

#include "Layout/DokanGuide.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void DokanGuideNrvWait::execute(al::NerveKeeper* a1)
{
    DokanGuide* host = (DokanGuide*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}
