#include "Library/Resource/SoundItemEntryList.hpp"

#include "Library/FileLoadState.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Resource/SoundHeapLevel.hpp"
#include "Library/Resource/SoundItemEntry.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Raw.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::loadSoundItem(s32 itemId, s32 loadFlag, al::SeadAudioPlayer* player)
{
    return alProjectInterface::getSystemKit()->mFileLoader->loadSoundItem(itemId, loadFlag, player);
}

void al::SoundItemEntry::request(s32 itemId, s32 loadFlag, al::SeadAudioPlayer* player)
{
    mItemId = itemId;
    mLoadFlag = loadFlag;
    mAudioPlayer = player;
    setRequested();
}

bool al::SoundHeapLevel::loadItem(s32 itemId, s32 loadFlag)
{
    s32 isLoaded = al::loadSoundItem(itemId, loadFlag, mAudioPlayer);
    if (isLoaded != 0) {
        s32 itemNum = mItemNum;
        s32 maxItemNum = mMaxItemNum;
        if (maxItemNum > itemNum) {
            mItemNum = itemNum + 1;
            s32 index = itemNum + mHeadIndex;
            if (maxItemNum <= index) index -= maxItemNum;
            mItemIds[index] = itemId;
        }
    }
    return isLoaded;
}

void al::SoundHeapLevel::reset(const sead::SafeString& name)
{
    mName.mStringTop = name.mStringTop;
    mItemNum = 0;
    mHeadIndex = 0;
}

al::SoundHeapLevel::SoundHeapLevel(al::SeadAudioPlayer* audioPlayer, s32 maxItemNum)
    : mName(&cEmptyString[0])
{
    mItemIds = NULL;
    mMaxItemNum = 0;
    mHeadIndex = 0;
    mAudioPlayer = audioPlayer;
    mItemNum = 0;
    if (maxItemNum > 0) {
        void* p = allocFromHeap(maxItemNum << 2, NULL, 4);
        if (p) {
            mItemNum = 0;
            mItemIds = (s32*)p;
            mMaxItemNum = maxItemNum;
            mHeadIndex = 0;
        }
    }
}

al::SoundItemEntry* al::SoundItemEntryList::add(s32 itemId, s32 loadFlag, al::SeadAudioPlayer* player)
{
    s32 entryNum = mEntryNum;
    al::SoundItemEntry* soundItemEntry = (u32)mMaxEntryNum > (u32)entryNum ? &mEntries[entryNum] : NULL;
    soundItemEntry->request(itemId, loadFlag, player);
    mEntryNum++;
    return soundItemEntry;
}

bool al::FileLoader::loadSoundItem(s32 itemId, s32 loadFlag, al::SeadAudioPlayer* player)
{
    al::SoundItemEntry* soundItemEntry2;
    al::SoundItemEntry* soundItemEntry = mSoundItemEntries->find(itemId);
    if (!soundItemEntry) {
        soundItemEntry = mSoundItemEntries->add(itemId, loadFlag, player);
        mThread->request(soundItemEntry);
    } else if (soundItemEntry->mState == cFileLoadState_Done) {
        soundItemEntry2 = soundItemEntry;
        return soundItemEntry2->mIsLoaded;
    }
    soundItemEntry->waitLoadDone();
    soundItemEntry2 = soundItemEntry;
    return soundItemEntry2->mIsLoaded;
}

al::SoundItemEntry* al::SoundItemEntryList::find(s32 itemId)
{
    al::SoundItemEntry* soundItemEntry;
    s32 i = 0;
    if (mEntryNum > 0) {
        for (;;) {
            soundItemEntry = (u32)mMaxEntryNum > (u32)i ? &mEntries[i] : NULL;
            if (soundItemEntry->mItemId == itemId) break;
            i++;
            if (mEntryNum <= i) return NULL;
        }
        return soundItemEntry;
    }
    return NULL;
}
