#include "Library/Nerve/PhotoLayoutNrvEnd.hpp"

#include "Layout/PhotoLayout.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PhotoLayoutNrvEnd::execute(al::NerveKeeper* a1)
{
    PhotoLayout* host = (PhotoLayout*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "End");
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}
