#include "Library/Nw/ChannelDisposer.hpp"

#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::snd::internal::Util::getByteBySample(s32 sampleCount, s32 format)
{
    s32 byteCount = 0;
    if (format == 0) return sampleCount;
    if (format == 1) return sampleCount << 1;
    if (format == 3) {
        byteCount = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)sampleCount * (u32)0x49249249)) >> 32) >> 2 << 3;
        s32 v2 = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)sampleCount * (u32)0x49249249)) >> 32) >> 2;
        s32 v3 = v2 - (v2 << 3);
        if (sampleCount + (v3 << 1) != 0) byteCount = (s32)(byteCount + ((u32)(sampleCount + (v3 << 1) + 1) >> 1)) + 1;
    }
    return byteCount;
}

void nw::snd::internal::driver::ChannelDisposer::invalidateData(s32 start, s32 end)
{
    nw::snd::internal::driver::MultiVoice* voice = mChannel->mVoice;
    if (voice) {
        s32 isPlaying = 0;
        s32 voiceNum = voice->mVoiceNum;
        s32 voiceIndex = 0;
        if (voiceNum > 0) {
            do {
                s32 voiceOffset = voiceIndex * 0x30;
                for (s32 i = 0; i < 2; i++) {
                    nw::snd::internal::driver::Channel* channel = mChannel;
                    s32 waveBuffer = (s32)((u8*)channel + voiceOffset + i * 24);
                    u8 bufferStatus = field<u8>(waveBuffer, 0x11);
                    if (bufferStatus != 0 && bufferStatus != 3) {
                        s32 bufferAddress = field<s32>(waveBuffer, 0x0);
                        if ((u32)start <= (u32)(nw::snd::internal::Util::getByteBySample(field<s32>(waveBuffer, 0x4), channel->mVoice->getSampleFormat()) + bufferAddress) && (u32)field<s32>(waveBuffer, 0x0) <= (u32)end) {
                            isPlaying = 1;
                            break;
                        }
                    }
                }
                voiceIndex++;
            } while (voiceIndex < voiceNum);
            if (isPlaying != 0) {
                nw::snd::internal::driver::Channel* channel2 = mChannel;
                s32 callback = channel2->mCallback;
                if (callback != 0) {
                    ((void (*)(s32, s32, s32))callback)((s32)channel2, 3, channel2->mCallbackArg);
                    mChannel->mCallback = 0;
                }
                nw::snd::internal::driver::Channel* channel3 = mChannel;
                nw::snd::internal::driver::MultiVoice* voice2 = channel3->mVoice;
                if (voice2) {
                    voice2->stop();
                    channel3->mVoice->free();
                    channel3->mVoice = NULL;
                    channel3->mIsPaused = false;
                    channel3->mIsActive = false;
                    s32 callback2 = channel3->mCallback;
                    if (callback2 != 0) ((void (*)(s32, s32, s32))callback2)((s32)channel3, 0, channel3->mCallbackArg);
                    if (channel3->mIsAllocated) {
                        channel3->mIsAllocated = false;
                        nw::snd::internal::driver::ChannelManager::getInstance()->free(channel3);
                    }
                }
            }
        }
    }
}

s32 nw::snd::internal::driver::MultiVoice::getSampleFormat()
{
    return mVoices[0] ? mSampleFormat : 1;
}
