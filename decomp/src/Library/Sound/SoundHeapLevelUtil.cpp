#include "Library/Sound/SoundHeapLevelUtil.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Resource/SoundHeapLevel.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::popSoundHeapLevel(const sead::SafeString& name)
{
    al::getSoundResourceLoader()->popLevel();
}

void al::SoundResourceLoader::popLevel()
{
    s32 soundHeapCtrl = mSoundHeapCtrl;
    vcall<void>(soundHeapCtrl, 0xC, mLevel);
    mLevel--;
}

bool al::tryPushSoundHeapLevel(const sead::SafeString& name)
{
    al::SoundResourceLoader* soundResourceLoader = al::getSoundResourceLoader();
    s32 i = 0;
    if (soundResourceLoader->mLevel + 1 > 0) {
        for (;;) {
            al::SoundHeapLevel* heapLevel = soundResourceLoader->mLevels.unsafeAt(i);
            heapLevel->mName.assureTermination();
            if (al::isEqualString(sead::SafeString(heapLevel->mName.mStringTop), name)) break;
            i++;
            if (soundResourceLoader->mLevel + 1 <= i) goto L28;
        }
        return false;
    }
L28:;
    soundResourceLoader->mLevel++;
    s32 soundHeapCtrl = soundResourceLoader->mSoundHeapCtrl;
    s32 ctrlLevel = vcall<s32>(soundHeapCtrl, 0x10);
    if (ctrlLevel < soundResourceLoader->mLevel) {
        s32 soundHeapCtrl2 = soundResourceLoader->mSoundHeapCtrl;
        ctrlLevel = vcall<s32>(soundHeapCtrl2, 0x8);
    }
    if (ctrlLevel >= 0) soundResourceLoader->mLevels.unsafeAt(soundResourceLoader->mLevel)->reset(name);
    return true;
}

bool al::tryPopSoundHeapLevel(const sead::SafeString& name)
{
    al::SoundResourceLoader* soundResourceLoader = al::getSoundResourceLoader();
    s32 i = 0;
    if (soundResourceLoader->mLevel + 1 > 0) {
        for (;;) {
            al::SoundHeapLevel* heapLevel = soundResourceLoader->mLevels.unsafeAt(i);
            heapLevel->mName.assureTermination();
            if (al::isEqualString(sead::SafeString(heapLevel->mName.mStringTop), name)) break;
            i++;
            if (soundResourceLoader->mLevel + 1 <= i) return false;
        }
        s32 soundHeapCtrl = soundResourceLoader->mSoundHeapCtrl;
        vcall<void>(soundHeapCtrl, 0xC, soundResourceLoader->mLevel);
        soundResourceLoader->mLevel--;
        return true;
    }
    return false;
}
