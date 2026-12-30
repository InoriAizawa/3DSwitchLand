#include "Library/Nerve/CourseSelectFrameNrvEndCourseFrame.hpp"

#include "Layout/CourseSelectFrame.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void CourseSelectFrameNrvEndCourseFrame::execute(al::NerveKeeper* a1)
{
    CourseSelectFrame* host = (CourseSelectFrame*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "CourseFrame", "End", 0);
        al::LiveActor* stockItem = host->mStockItem;
        if (stockItem && !stockItem->mFlags.mIsDead) {
            al::LiveActor* stockItem2 = host->mStockItem;
            stockItem2->kill();
        }
    }
}
