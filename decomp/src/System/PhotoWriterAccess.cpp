#include "System/PhotoWriterAccess.hpp"

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "System/GameSystem.hpp"
#include "System/PhotoWriterWrite.hpp"
#include "System/RootTask.hpp"

PhotoWriter* getPhotoWriter()
{
    return rp::getPhotoWriter();
}

PhotoWriter* rp::getPhotoWriter()
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    return rootTask->mGameSystem->mPhotoWriter;
}
