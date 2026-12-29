#include "Library/Nerve/CourseClearNrvWait.hpp"

#include "Layout/CourseClear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CourseClearNrvWait::execute(al::NerveKeeper* a1)
{
    CourseClear* host = (CourseClear*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
}
