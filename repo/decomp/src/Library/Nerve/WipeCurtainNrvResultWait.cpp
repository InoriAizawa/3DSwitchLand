#include "Library/Nerve/WipeCurtainNrvResultWait.hpp"

#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void WipeCurtainNrvResultWait::execute(al::NerveKeeper* a1)
{
    WipeCurtain* host = (WipeCurtain*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startPaneGroupAnim(host, "WipeCurtain", "Wait", 0);
    if (!host->mIsClearTimeNew) {
        al::startPaneGroupAnim(host, "BestTime", "Wait", 0);
        return;
    }
    al::startPaneGroupAnim(host, "BestTime", "Blink", 0);
}
