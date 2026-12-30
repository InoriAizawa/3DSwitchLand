#include "Library/Nerve/WipeCurtainNrvClose.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeCurtainNrvCloseWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"

void WipeCurtainNrvClose::execute(al::NerveKeeper* a1)
{
    WipeCurtain* host = (WipeCurtain*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "WipeCurtain", "Appear", 0);
        al::startPaneGroupAnim(host, "CourseInfo", "Appear", 0);
        al::startPaneGroupAnim(host, "BestTime", "Appear", 0);
    }
    if (al::isStep(host, 4)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyStageWipeDrewIn");
    if (!al::isPaneGroupAnimEnd(host, "WipeCurtain", 0)) return;
    al::setNerve((al::LiveActor*)host, &sWipeCurtainNrvCloseWait);
}
