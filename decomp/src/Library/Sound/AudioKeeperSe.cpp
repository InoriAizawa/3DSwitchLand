#include "Library/Sound/AudioKeeperSe.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/MapSoundCode.hpp"
#include "Library/Sound/MapSoundCodeItem.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeEmitterFind.hpp"
#include "Library/Sound/SeEmitterName.hpp"
#include "Library/Sound/SeList.hpp"
#include "Library/Sound/SePositionReset.hpp"
#include "Library/Sound/SoundActionInfo.hpp"
#include "Library/Sound/SoundHandle.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003E2AC0;

const char* strrchr(const char* string, s32 character)
{
    char current;
    const char* found = NULL;
    do {
        current = *string;
        string = &string[1];
        if (current == (u8)character) found = &string[-1];
    } while (current != 0);
    return found;
}

al::Se* al::AudioKeeper::startSeCore(s32 seId, al::SoundProperty* property, s32 param, const char* emitterName, s32 a5)
{
    sead::PtrArrayImpl soundControls;
    s32 b2c[4];
    s32 soundId;
    al::Se* se;
    field<s32>(b2c, 0xC) = (s32)this;
    soundId = seId;
    al::SoundProperty* soundProperty = property;
    s32 converter = unk38;
    if (converter == 0) {
        al::MapSoundCode* mapSoundCode = mMapSoundCode;
        if (mapSoundCode && mapSoundCode->tryConvertSeId(&soundId)) soundProperty = mActionHolder->tryFindSeProperty(soundId);
    } else {
        s32 convertedId = vcall<s32>(converter, 0x8, soundId);
        soundId = convertedId;
        soundProperty = mActionHolder->tryFindSeProperty(convertedId);
    }
    if (data_003E2AC0 != 0) {
        al::SoundProperty* soundProperty2 = soundProperty;
        if (soundProperty2 && (soundProperty2->mBitFlag & 16) != 0) {
            se = mSeList->mDummySe;
            return se;
        }
    }
    soundControls.mPtrNum = 0;
    soundControls.mPtrNumMax = 0;
    soundControls.mPtrs = NULL;
    soundControls.setBuffer(1, b2c);
    al::SoundVolumeControl* volumeControl = mVolumeControl;
    if (soundControls.mPtrNum < soundControls.mPtrNumMax) {
        soundControls.mPtrs[soundControls.mPtrNum] = volumeControl;
        soundControls.mPtrNum++;
    }
    al::SeEmitter* seEmitter = al::tryFindSeEmitter(&mEmitterHolder->mEmitters, emitterName);
    se = mSeList->start(seEmitter->mSource, soundId, soundProperty, param, &soundControls);
    return se;
}

al::Se* al::SeList::tryFindPlayingSe(s32 seId)
{
    s32 se;
    sead::ListNode* node = mPlayingList.mNext;
    if (node != &mPlayingList) {
        for (;;) {
            se = field<s32>(node, 0x8);
            if (vcall<s32>(se, 0x58) == seId && vcall<s32>(se, 0x20) == 0) break;
            node = node->mNext;
            if (node == &mPlayingList) return NULL;
        }
        return (al::Se*)se;
    }
    return NULL;
}

bool al::MapSoundCode::tryConvertSeId(s32* seId)
{
    al::MapSoundCodeItem** item = mItems.ptrs();
    al::MapSoundCodeItem** itemsEnd = &item[mItems.mPtrNum];
    if (item != itemsEnd) {
        while ((*item)->mBaseSoundId != *seId) {
            item = &item[1];
            if (item == itemsEnd) return false;
        }
        *seId = (*item)->mSoundId;
        return true;
    }
    return false;
}

al::SoundProperty* al::SeActionHolder::tryFindSeProperty(s32 seId)
{
    al::SoundPlayInfo* soundPlayInfo;
    s32 i = 0;
    if (mActionInfos.mPtrNum > 0) {
        for (;;) {
            soundPlayInfo = mActionInfos.unsafeAt(i)->tryFindPlayInfo(seId);
            if (soundPlayInfo) break;
            i++;
            if (mActionInfos.mPtrNum <= i) return NULL;
        }
        return soundPlayInfo->mProperty;
    }
    return NULL;
}

void al::AudioKeeper::stopSe(const sead::SafeString& seName, s32 fadeFrames)
{
    s32 seId = al::getSoundId(seName);
    mSeList->stopSe(seId, fadeFrames);
}

void al::SeList::stopSe(s32 seId, s32 fadeFrames)
{
    al::SeList* self = this;
    sead::ListNode* listNode = &self->mPlayingList;
    sead::ListNode* next = self->mPlayingList.mNext;
    while (next != listNode) {
        al::Se* se = (al::Se*)field<s32>(next, 0x8);
        self = (al::SeList*)se->isFree();
        if (!self) {
            sead::SoundHandle* soundHandle = se->getSoundHandle();
            nw::snd::internal::BasicSound* sound = soundHandle->mHandle.mSound;
            self = sound ? (al::SeList*)sound->mSoundId : (al::SeList*)-1;
            if ((u32)(s32)self == (u32)seId) se->stop(fadeFrames);
        }
        next = next->mNext;
    }
}

al::SoundPlayInfo* al::SoundActionInfo::getPlayInfo(s32 index)
{
    return mPlayInfos.unsafeAt(index);
}

al::SoundActionInfo* al::SeActionHolder::tryFindActionInfo(const sead::SafeString& actionName)
{
    al::SoundActionInfo* actionInfo;
    s32 i = 0;
    if (mActionInfos.mPtrNum > 0) {
        for (;;) {
            actionInfo = mActionInfos.unsafeAt(i);
            if (al::isEqualString(sead::SafeString(actionInfo->mActionName), actionName)) break;
            i++;
            if (mActionInfos.mPtrNum <= i) return NULL;
        }
        return actionInfo;
    }
    return NULL;
}
