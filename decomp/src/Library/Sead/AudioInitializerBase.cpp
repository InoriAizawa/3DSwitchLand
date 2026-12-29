#include "Library/Sead/AudioInitializer/SoundArchiveSource.hpp"
#include "Library/Sead/AudioInitializerBase.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Types.hpp"

sead::AudioInitializer::AudioInitializer()
{
    mSource = cSoundArchiveSource_None;
    mHeap = NULL;
    mSoundHeapSize = 0;
    mExtraStreamBufferSize = 0;
    mArchiveData = NULL;
    mArchivePath.mStringTop = &cEmptyString[0];
    mAudioMgr = NULL;
}
