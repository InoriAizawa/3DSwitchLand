#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nn/SndVoiceState.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::MultiVoice::singleVoiceCallback(s32 voice, nw::snd::internal::driver::MultiVoice* multiVoice)
{
    multiVoice->mVoices[0] = NULL;
    multiVoice->mIsPaused = false;
    multiVoice->mIsStarting = false;
    multiVoice->mVoiceNum = 0;
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->free(multiVoice);
    multiVoice->mIsActive = false;
    s32 callback = multiVoice->mCallback;
    if (callback == 0) return;
    ((void (*)(s32, s32, s32))callback)((s32)multiVoice, 3, multiVoice->mCallbackArg);
}

void nw::snd::internal::driver::MultiVoice::voiceCallback(s32 voice, nw::snd::internal::driver::MultiVoice* multiVoice)
{
    if (!multiVoice->mIsInitializing) {
        for (s32 i = 0; multiVoice->mVoiceNum > i; i++) {
            nn::snd::Voice* voices = multiVoice->mVoices[i];
            if (voices) {
                if ((u32)(s32)voices != (u32)voice) {
                    voices->setState(cSndVoiceState_Stop);
                    nn::snd::freeVoice(voices);
                }
                multiVoice->mVoices[i] = NULL;
            }
        }
    } else {
        multiVoice->mIsAllocFailed = true;
        s32 voiceNum = multiVoice->mVoiceNum;
        s32 j = 0;
        if (voiceNum > 0) {
            while ((u32)(s32)multiVoice->mVoices[j] != (u32)voice) {
                j++;
                if (voiceNum <= j) goto L2A;
            }
            multiVoice->mVoices[j] = NULL;
            return;
        }
    }
L2A:;
    multiVoice->mIsPaused = false;
    multiVoice->mIsStarting = false;
    multiVoice->mVoiceNum = 0;
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->free(multiVoice);
    multiVoice->mIsActive = false;
    s32 callback = multiVoice->mCallback;
    if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)multiVoice, 3, multiVoice->mCallbackArg);
}
