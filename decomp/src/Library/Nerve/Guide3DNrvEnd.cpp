#include "Library/Nerve/Guide3DNrvEnd.hpp"

#include "Layout/Guide3D.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void Guide3DNrvEnd::execute(al::NerveKeeper* a1)
{
    Guide3D* host = (Guide3D*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "End");
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}
