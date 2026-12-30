#include "Library/Sead/AudioSystemArg.hpp"

#include "Types.hpp"

sead::AudioSystemArg::AudioSystemArg()
{
    mAudioSystem = NULL;
    mAudioStopper = NULL;
    mAudioPlayer = NULL;
    mInitializer = NULL;
    mModuleList.mNext = &mModuleList;
    mModuleNum = 0;
    mModuleList.mPrev = &mModuleList;
    mModuleListOffset = 4;
}
