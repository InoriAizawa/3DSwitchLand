#include "Library/Resource/SoundItemEntry.hpp"

#include "Library/Sound/SeadAudioPlayer.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

al::SoundItemEntry::SoundItemEntry()
{
    s32 cInvalidSoundId2 = cInvalidSoundId;
    mAudioPlayer = NULL;
    mLoadFlag = -1;
    mItemId = cInvalidSoundId2;
    mIsLoaded = false;
}

void al::SoundItemEntry::load()
{
    al::SeadAudioPlayer* audioPlayer = mAudioPlayer;
    mIsLoaded = audioPlayer->loadItem(mItemId, mLoadFlag);
    finishLoad();
}
