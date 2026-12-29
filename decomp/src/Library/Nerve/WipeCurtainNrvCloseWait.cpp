#include "Library/Nerve/WipeCurtainNrvCloseWait.hpp"

#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void WipeCurtainNrvCloseWait::execute(al::NerveKeeper* a1)
{
    WipeCurtain* host = (WipeCurtain*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startPaneGroupAnim(host, "WipeCurtain", "Wait", 0);
    al::startPaneGroupAnim(host, "CourseInfo", "Wait", 0);
    al::startPaneGroupAnim(host, "BestTime", "Wait", 0);
}
