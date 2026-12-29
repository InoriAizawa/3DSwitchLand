#include "Library/Nerve/CourseSelectFrameNrvEnd.hpp"

#include "Layout/CourseSelectFrame.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CourseSelectFrameNrvEnd::execute(al::NerveKeeper* a1)
{
    CourseSelectFrame* host = (CourseSelectFrame*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "CourseFrame", "End", 0);
        al::startPaneGroupAnim(host, "CCoinTotal", "End", 0);
        al::LiveActor* stockItem = host->mStockItem;
        if (stockItem && !stockItem->mFlags.mIsDead) {
            al::LiveActor* stockItem2 = host->mStockItem;
            stockItem2->kill();
        }
    }
    if (!al::isPaneGroupAnimEnd(host, "CourseFrame", 0)) return;
    host->kill();
}
