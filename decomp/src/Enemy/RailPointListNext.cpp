#include "Enemy/Kameck.hpp"
#include "Enemy/RailPointList.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

void RailPointList::next()
{
    mIsReturn = false;
    bool isClosed = al::isClosedRail(mHost);
    al::LiveActor* host = mHost;
    if (!isClosed) {
        bool isGoingToEnd = al::isLoopRail(host);
        s32 pointIndex = mPointIndex;
        s32 nextIndex = isGoingToEnd ? pointIndex + 1 : pointIndex - 1;
        mPointIndex = nextIndex;
        if (nextIndex > 0) {
            s32 pointNum = al::getRailPointNum(mHost);
            if (pointNum - 1 > mPointIndex) return;
        }
        al::reverseRail(mHost);
        return;
    }
    s32 closedPointNum = al::getRailPointNum(host);
    mPointIndex = (mPointIndex + 1) % closedPointNum;
}
