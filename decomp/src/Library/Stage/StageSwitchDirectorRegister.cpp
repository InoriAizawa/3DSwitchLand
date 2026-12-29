#include "Library/Stage/StageSwitchDirectorRegister.hpp"

#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/System/StreetPassSystemRead.hpp"
#include "System/Heap.hpp"

void al::StageSwitchDirector::registerListener(al::StageSwitchListener* listener, al::StageSwitchAccesser* accesser)
{
    void* watcher = operator new(0xC);
    if (watcher) ((al::StageSwitchWatcher*)watcher)->init(listener, accesser);
    al::StageSwitchWatcherHolder* watcherHolder = mWatcherHolder;
    watcherHolder->mWatchers[watcherHolder->mWatcherNum] = (al::StageSwitchWatcher*)watcher;
    watcherHolder->mWatcherNum++;
}
