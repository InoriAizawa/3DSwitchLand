#include "Sound/SeVolumeDirector.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LinearInterpolator.hpp"
#include "Library/Nerve/TitleSceneNrvFileSelect.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundPlayerCtrl.hpp"
#include "Library/Sound/SoundPlayerList.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Sound/SoundVolumeControlHolder.hpp"
#include "Raw.hpp"
#include "Sound/SeVolumePreset.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern SeVolumePreset sSeVolumePresets[18];
extern s32 sSeVolumePresetNum;

void SeVolumeDirector::init(sead::AudioPlayer* audioPlayer, s32 exceptPlayerId)
{
    al::SeDirector::init(audioPlayer, exceptPlayerId);
    al::SoundPlayerList* playerList = mPlayerList;
    SeVolumeModifierHolder* modifiers = new SeVolumeModifierHolder();
    mModifiers = modifiers;
    s32 i = 0;
    void* p2 = modifiers;
    if (field<s32>(modifiers, 0x0) > 0) {
        do {
            s32 modifier = field<s32>(field<s32>(p2, 0x8), i * 4);
            for (s32 j = 0; field<s32>(modifier, 0x0) > j; j++) {
                playerList->addVolumeControl(sSeVolumePlayerIds[j], (al::SoundVolumeControl*)field<s32>(field<s32>(modifier, 0x8), j * 4));
            }
            i++;
        } while (field<s32>(p2, 0x0) > i);
    }
}

void SeVolumeModifierHolder::hold(s32 index, const char* presetName, s32 startFrames, s32 endFrames, s32 holdFrames)
{
    SeVolumeModifier* modifier = mModifiers.unsafeAt(index);
    const char* currentPresetName = mModifiers.unsafeAt(index)->mPresetName;
    if (modifier->mHoldFrame < 0) {
        modifier->mPrevPresetName = currentPresetName;
    } else if (currentPresetName == presetName) {
        goto L15;
    }
    modifier->changePreset(presetName, startFrames);
    modifier->mEndFrame = endFrames;
L15:;
    modifier->mHoldFrame = holdFrames;
}

void SeVolumeDirector::update()
{
    al::SeDirector::update();
    SeVolumeModifierHolder* modifiers = mModifiers;
    for (s32 i = 0; modifiers->mModifiers.mPtrNum > i; i++) {
        SeVolumeModifier* modifier = modifiers->mModifiers.unsafeAt(i);
        s32 holdFrame = modifier->mHoldFrame;
        if (holdFrame >= 0) {
            if (holdFrame == 0) modifier->changePreset(modifier->mPrevPresetName, modifier->mEndFrame);
            modifier->mHoldFrame--;
        }
        for (s32 j = 0; modifier->mInterpolators.mPtrNum > j; j++) {
            al::LinearInterpolator* interpolator = modifier->mInterpolators.unsafeAt(j);
            if (interpolator->update()) {
                al::SoundVolumeControl* volumeControl = modifier->mVolumeControls.unsafeAt(j);
                al::setSeVolume(volumeControl, interpolator->getValue());
            }
        }
    }
}

SeVolumeModifierHolder::SeVolumeModifierHolder()
{
    void* modifier;
    s32 i = 0;
    mModifiers.mPtrNum = i;
    mModifiers.mPtrNumMax = i;
    mModifiers.ptrs() = (SeVolumeModifier**)i;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)this, 2, (sead::Heap*)i, 4);
    s32 v2 = i;
    while (i != 2) {
        void* p2 = operator new(0x28);
        if (!p2) {
            modifier = NULL;
        } else {
            new (p2) al::SoundVolumeControlHolder(0, "", 0xC);
            modifier = p2;
            field<s32>(p2, 0xC) = v2;
            field<s32>(modifier, 0x10) = v2;
            field<s32>(modifier, 0x14) = -1;
            field<s32>(p2, 0x18) = v2;
            field<s32>(p2, 0x1C) = v2;
            field<s32>(p2, 0x20) = v2;
            field<s32>(p2, 0x24) = v2;
            sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)((u8*)modifier + 0x1C), 0xC, NULL, 4);
            for (s32 j = 0; j < 0xC; j++) {
                al::LinearInterpolator* interpolator = new al::LinearInterpolator();
                s32 interpolatorNum = field<s32>(modifier, 0x1C);
                if (interpolatorNum < field<s32>(modifier, 0x20)) {
                    field<s32>(field<s32>(modifier, 0x24), interpolatorNum * 4) = (s32)interpolator;
                    field<s32>(modifier, 0x1C)++;
                }
            }
        }
        s32 ptrNum = mModifiers.mPtrNum;
        if (mModifiers.mPtrNumMax > ptrNum) {
            mModifiers.ptrs()[ptrNum] = (SeVolumeModifier*)modifier;
            mModifiers.mPtrNum++;
        }
        i++;
        if (i > 2) i = 2;
    }
    for (s32 k = 0; k < 2; k++) {
        mModifiers.unsafeAt(k)->changePreset("\222\312\217\355" /* 通常 */, 0);
    }
}

SeVolumeDirector::SeVolumeDirector()
{
    mModifiers = NULL;
}

void al::LinearInterpolator::reset()
{
    mRestFrame = -1;
    mValue = 0.0f;
    mTarget = 0.0f;
}

void al::LinearInterpolator::start(s32 frameNum, f32 start, f32 target)
{
    mValue = start;
    mTarget = target;
    mRestFrame = frameNum;
}

const char* SeVolumeModifier::changePreset(const char* presetName, s32 frameNum)
{
    SeVolumePreset* preset = NULL;
    const char* prevPresetName = mPresetName;
    mPresetName = presetName;
    s32 presetIndex = (s32)preset;
    if (sSeVolumePresetNum > 0) {
        while (!al::isEqualString(sead::SafeString(presetName), sead::SafeString(sSeVolumePresets[presetIndex].mName))) {
            presetIndex++;
            if (presetIndex >= sSeVolumePresetNum) goto L1D;
        }
        if (presetIndex >= 0) preset = &sSeVolumePresets[presetIndex];
    }
L1D:;
    for (s32 i = 0; mVolumeControls.mPtrNum > i; i++) {
        al::SoundVolumeControl* volumeControl = mVolumeControls.unsafeAt(i);
        al::LinearInterpolator* interpolator = mInterpolators.unsafeAt(i);
        f32* volume_ = &preset->mVolumes[i];
        if (frameNum > 0) {
            f32 currentVolume = volumeControl->getVolume();
            interpolator->start(frameNum, currentVolume, *volume_);
        } else {
            al::setSeVolume(volumeControl, *volume_);
            interpolator->reset();
        }
    }
    return prevPresetName;
}

al::SoundVolumeControlHolder::SoundVolumeControlHolder(s32 maxChildNum, const sead::SafeString& name, s32 num)
{
    mVolumeControls.mPtrNum = 0;
    mVolumeControls.mPtrNumMax = 0;
    mVolumeControls.ptrs() = NULL;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)this, num, NULL, 4);
    for (s32 i = 0; i < num; i++) {
        al::SoundVolumeControl* volumeControl = new al::SoundVolumeControl(maxChildNum);
        mVolumeControls.pushBack(volumeControl);
    }
}

void al::SoundPlayerList::addVolumeControl(s32 playerId, al::SoundVolumeControl* control)
{
    al::SoundPlayerCtrl* playerCtrl;
    for (s32 i = 0; mPlayerCtrls.mPtrNum > i; i++) {
        playerCtrl = mPlayerCtrls.unsafeAt(i);
        if (playerCtrl->getPlayerId() == playerId) goto L14;
    }
    playerCtrl = NULL;
L14:;
    ((al::Se*)playerCtrl)->addVolumeControl(control);
}

f32 al::SoundVolumeControl::getVolume()
{
    al::SoundControlParam* paramConst = getParamConst();
    return paramConst->mVolume;
}
