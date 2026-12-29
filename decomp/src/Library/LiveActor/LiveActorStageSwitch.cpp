#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "System/Heap.hpp"

void al::LiveActor::initStageSwitchKeeper()
{
    mStageSwitchKeeper = new al::StageSwitchKeeper();
}

al::StageSwitchKeeper* al::LiveActor::getStageSwitchKeeper()
{
    return mStageSwitchKeeper;
}
