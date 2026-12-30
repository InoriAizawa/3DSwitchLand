#include "Library/Nerve/WipeCurtainNrvOpen.hpp"

#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"

void WipeCurtainNrvOpen::execute(al::NerveKeeper* a1)
{
    WipeCurtain* host = (WipeCurtain*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "WipeCurtain", "End", 0);
        al::startPaneGroupAnim(host, "CourseInfo", "End", 0);
        al::startPaneGroupAnim(host, "BestTime", "End", 0);
    }
    if (al::isStep(host, 4)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyStageWipeDrewOut");
    if (!al::isPaneGroupAnimEnd(host, "WipeCurtain", 0)) return;
    host->kill();
}
