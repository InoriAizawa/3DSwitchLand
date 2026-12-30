#include "Library/Sound/SoundResourceLoaderParts.hpp"

#include "Library/Resource/SoundHeapLevel.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool al::SoundHeapLevel::isLoaded(s32 itemId)
{
    s32 itemNum = mItemNum;
    s32 i = 0;
    if (itemNum > 0) {
        s32* itemIds = mItemIds;
        s32 maxItemNum = mMaxItemNum;
        s32 headIndex = mHeadIndex;
        for (;;) {
            s32 v = headIndex + i;
            if (maxItemNum <= v) v -= maxItemNum;
            if (itemIds[v] == itemId) break;
            i++;
            if (itemNum <= i) return false;
        }
        return true;
    }
    return false;
}

bool al::SoundResourceLoader::loadItem(s32 itemId, s32 loadFlag)
{
    s32 i = 0;
    if (mLevel + 1 > 0) {
        while (!mLevels.unsafeAt(i)->isLoaded(itemId)) {
            i++;
            if (mLevel + 1 <= i) goto L17;
        }
        return true;
    }
L17:;
    al::SoundHeapLevel* p = mLevels.unsafeAt(mLevel);
    return p->loadItem(itemId, loadFlag);
}

al::SoundResourceLoader::SoundResourceLoader(s32 maxLevelNum, s32 maxItemNum, al::SeadAudioPlayer* audioPlayer, s32 soundHeapCtrl)
{
    al::SoundHeapLevel* p3;
    mLevels.mPtrNum = 0;
    mLevels.mPtrNumMax = 0;
    mLevels.ptrs() = NULL;
    mLevel = -1;
    mSoundHeapCtrl = soundHeapCtrl;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mLevels, maxLevelNum, NULL, 4);
    for (s32 i = 0; i < maxLevelNum; i++) {
        p3 = new al::SoundHeapLevel(audioPlayer, maxItemNum);
        mLevels.pushBack(p3);
    }
}
