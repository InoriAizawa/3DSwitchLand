#include "Library/Nerve/al__SimpleLayoutAppearWaitEndNrvEnd.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void al::SimpleLayoutAppearWaitEndNrvEnd::execute(al::NerveKeeper* a1)
{
    al::SimpleLayoutAppearWaitEnd* host = (al::SimpleLayoutAppearWaitEnd*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "End");
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}
