#include "Library/Nerve/CourseSelectFrameNrvAppear.hpp"

#include "Layout/CourseSelectFrame.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/EntranceCameraObj.hpp"

void CourseSelectFrameNrvAppear::execute(al::NerveKeeper* a1)
{
    CourseSelectFrame* host = (CourseSelectFrame*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "CourseFrame", "Appear", 0);
        al::startPaneGroupAnim(host, "CCoinTotal", "Appear", 0);
        al::LiveActor* stockItem = host->mStockItem;
        if (stockItem && al::isAlive(stockItem) == 0) {
            al::LiveActor* stockItem2 = host->mStockItem;
            stockItem2->appear();
        }
    }
}
