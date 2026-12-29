#include "Library/Nw/SoundStartable.hpp"
#include "Library/Resource/FileLoadEntry.hpp"
#include "Library/Resource/SoundItemEntry.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

void al::SoundItemEntry::clear()
{
    al::FileLoadEntry::clear();
    s32 cInvalidSoundId2 = cInvalidSoundId;
    mAudioPlayer = NULL;
    mLoadFlag = -1;
    mItemId = cInvalidSoundId2;
    mIsLoaded = false;
}

nw::snd::SoundStartInfo::SoundStartInfo()
{
    mEnableFlag = 0;
    mSequenceData = NULL;
    mStartLabel = NULL;
    mBankIds[0] = -1;
    mBankIds[1] = -1;
    mBankIds[2] = -1;
    mBankIds[3] = -1;
}
