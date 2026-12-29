#include "Library/Resource/FileLoadEntry.hpp"

#include "Library/FileLoadState.hpp"
#include "Types.hpp"

void al::FileLoadEntry::finishLoad()
{
    mMessageQueue.push(1, 1);
    mState = cFileLoadState_Loaded;
}

al::FileLoadEntry::FileLoadEntry()
{
    mState = cFileLoadState_None;
    mMessageQueue.allocate(1, NULL);
}
