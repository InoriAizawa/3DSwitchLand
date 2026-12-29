#include "Library/Nw/HardwareManagerUpdate.hpp"

#include "Library/Nw/Channel.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::HardwareManager::update()
{
    f32 target;
    s32 auxFrameNow;
    s32 auxCounterNow;
    s32 isAuxEndNow;
    f32 auxVolume;
    s32 fadeFrameNow;
    s32 fadeCounterNow;
    f32 volume;
    s32 isFadeOver;
    f32 fadeVolume;
    for (s32 i = 0; i < 2; i++) {
        s32 busBase = (s32)((u8*)this + i * 16);
        s32 isNeedUpdate = 0;
        s32 auxFrame = field<s32>(busBase, 0x4C);
        s32 auxCounter = field<s32>(busBase, 0x50);
        s32 isAuxEnd = auxCounter < auxFrame ? 0 : 1;
        if (isAuxEnd == 0) {
            if (auxCounter < auxFrame) field<s32>(busBase, 0x50) = auxCounter + 1;
            isNeedUpdate = 1;
        }
        s32 fadeCounter = field<s32>(busBase, 0x30);
        s32 fadeFrame = field<s32>(busBase, 0x2C);
        s32 isFadeEnd = fadeCounter < fadeFrame ? 0 : 1;
        if (isFadeEnd != 0) {
            if (isNeedUpdate == 0) goto L67;
        } else {
            if (fadeCounter < fadeFrame) field<s32>(busBase, 0x30) = fadeCounter + 1;
            s32 isFadeEndNow = field<s32>(busBase, 0x30) < fadeFrame ? 0 : 1;
            if (isFadeEndNow != 0) finalizeEffects((u8)i);
        }
        auxFrameNow = field<s32>(busBase, 0x4C);
        auxCounterNow = field<s32>(busBase, 0x50);
        isAuxEndNow = auxCounterNow < auxFrameNow ? 0 : 1;
        if (isAuxEndNow != 0) {
            auxVolume = field<f32>(busBase, 0x48);
        } else {
            f32 auxOrigin = field<f32>(busBase, 0x44);
            auxVolume = (field<f32>(busBase, 0x48) - auxOrigin) * (f32)auxCounterNow / (f32)auxFrameNow + auxOrigin;
        }
        if (auxVolume > 1.0f) {
            auxVolume = 1.0f;
        } else if (auxVolume < 0.0f) {
            auxVolume = 0.0f;
        }
        fadeFrameNow = field<s32>(busBase, 0x2C);
        fadeCounterNow = field<s32>(busBase, 0x30);
        volume = auxVolume * 1.0f;
        isFadeOver = fadeCounterNow < fadeFrameNow ? 0 : 1;
        if (isFadeOver != 0) {
            fadeVolume = field<f32>(busBase, 0x28);
        } else {
            f32 fadeOrigin = field<f32>(busBase, 0x24);
            fadeVolume = (field<f32>(busBase, 0x28) - fadeOrigin) * (f32)fadeCounterNow / (f32)fadeFrameNow + fadeOrigin;
        }
        if (fadeVolume > 1.0f) {
            fadeVolume = 1.0f;
        } else if (fadeVolume < 0.0f) {
            fadeVolume = 0.0f;
        }
        nn::snd::setAuxReturnVolume((s8)i, fadeVolume * volume);
    L67:;
    }
    s32 counter = mMasterVolume.mCounter;
    if (counter < mMasterVolume.mFrame) {
        mMasterVolume.mCounter = counter + 1;
        nw::snd::internal::driver::MultiVoiceManager::getInstance()->requestSync(64);
    }
    s32 resetCounter = mResetVolume.mCounter;
    if (resetCounter < mResetVolume.mFrame) {
        mResetVolume.mCounter = resetCounter + 1;
        nw::snd::internal::driver::MultiVoiceManager::getInstance()->requestSync(64);
    }
    s32 resetCounterNow = mResetVolume.mCounter;
    s32 frame = mResetVolume.mFrame;
    if (resetCounterNow >= frame) {
        target = mResetVolume.mTarget;
    } else {
        f32 origin = mResetVolume.mOrigin;
        target = (mResetVolume.mTarget - origin) * (f32)resetCounterNow / (f32)frame + origin;
    }
    f32 masterVolume = target * 1.0f;
    if (masterVolume > 1.0f) {
        masterVolume = 1.0f;
    } else if (masterVolume < 0.0f) {
        masterVolume = 0.0f;
    }
    nn::snd::setMasterVolume(masterVolume);
}
