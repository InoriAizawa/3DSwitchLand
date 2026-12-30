#include "Library/Sead/AudioDataMgr.hpp"

#include "Types.hpp"

sead::AudioDataMgr::AudioDataMgr()
{
    mSoundArchive = NULL;
    mBuffer = NULL;
    mSoundHeap = NULL;
    mIsInitialized = false;
}
