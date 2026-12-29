#include "System/CreateSdCardAccess.hpp"

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "System/GameSystem.hpp"
#include "System/RootTask.hpp"

void createSdCardAccess(bool isInit)
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    rootTask->mGameSystem->createSdCardAccess(isInit);
}
