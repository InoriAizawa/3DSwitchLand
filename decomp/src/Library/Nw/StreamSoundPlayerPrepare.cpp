#include "Library/Nw/StreamSoundPlayerPrepare.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/DspAdpcmParam.hpp"
#include "Library/Nw/AdshrCurve.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/StreamChannel.hpp"
#include "Library/Nw/StreamHeaderLoadTask.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/StreamSoundPlayerParts.hpp"
#include "Library/Nw/StreamStartOffsetState.hpp"
#include "Library/Sead/AudioInitializer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The stream's header is there: sets up channels and tracks, asks for the first blocks and allocates the voices.
bool nw::snd::internal::driver::StreamSoundPlayer::onHeaderLoaded(nw::snd::internal::StreamDataInfo* dataInfo, nw::snd::internal::driver::StreamTrackInfo* trackInfos, nn::snd::DspAdpcmParam* adpcmParams, nn::snd::AdpcmContext* loopContexts, s32 dataBlockOffset, s32 trackCount, s32 channelCount, s32 requestIndex)
{
    s32 coefs[8];
    if (mIsSetup && mRequestIndex == requestIndex) {
        copy<6>(&mDataInfo, dataInfo);
        copy<6>(&mDataInfo.mBlockSampleCount, &dataInfo->mBlockSampleCount);
        copy<2>((u8*)this + 0x7C, (u8*)dataInfo + 0x30);
        mFilePosition = mDataInfo.mDataOffset + dataBlockOffset + 8;
        for (s32 i = 0; mTrackCount > i; i++) {
            nw::snd::internal::driver::StreamTrackInfo* streamTrackInfo = &trackInfos[i];
            s32 trackBase = (s32)((u8*)this + i * 32);
            ((nw::snd::internal::AdshrCurve*)(trackBase + 0x1F34))->copy(*(nw::snd::internal::AdshrCurve*)streamTrackInfo);
            s32 trackChannelIndex = streamTrackInfo->mChannelCount;
            if (trackChannelIndex != 0) trackChannelIndex &= 1;
            if (trackChannelIndex == 1) {
                u8 channelIndices = streamTrackInfo->mChannelIndices[0];
                field<s32>(trackBase, 0x1F2C) = (s32)&mChannels[channelIndices];
            }
            while (streamTrackInfo->mChannelCount > trackChannelIndex) {
                u8 channelNo = streamTrackInfo->mChannelIndices[trackChannelIndex];
                s32 trackChannels = trackBase + (trackChannelIndex << 2) + 0x1000;
                field<s32>(trackChannels, 0xF2C) = (s32)&mChannels[channelNo];
                u8 nextChannelNo = streamTrackInfo->mChannelIndices[trackChannelIndex + 1];
                trackChannelIndex += 2;
                field<s32>(trackChannels, 0xF30) = (s32)&mChannels[nextChannelNo];
            }
        }
        if (nw::snd::internal::driver::getSampleFormat(mDataInfo.mFormat) == 3) {
            for (s32 j = 0; mChannelCount > j; j++) {
                s32 channelBase = (s32)((u8*)this + j * 544);
                memcpy((void*)(channelBase + 0xE2C), &adpcmParams[j], 0x26);
                ((nn::snd::AdpcmContext*)(channelBase + 0xE52))->copy(loopContexts[j]);
                field<u16>(channelBase, 0x103C) = field<u16>(channelBase, 0xE4C);
                field<u16>(channelBase, 0x103E) = field<u16>(channelBase, 0xE4E);
                field<u16>(channelBase, 0x1040) = field<u16>(channelBase, 0xE50);
                if (mDataInfo.mIsLoop) {
                    field<u16>(channelBase, 0x1042) = field<u16>(channelBase, 0xE52);
                    field<u16>(channelBase, 0x1044) = field<u16>(channelBase, 0xE54);
                    field<u16>(channelBase, 0x1046) = field<u16>(channelBase, 0xE56);
                }
            }
        }
        if (setupBlocks()) {
            mPrepareCount = 0;
            for (s32 loadedNum = 0; mLoadAheadBlockCount > loadedNum; loadedNum++) {
                requestLoadBlock();
                mPrepareCount++;
                if (mIsLoadFinished) break;
            }
            s32 k = 0;
            if (mChannelCount > 0) {
                for (;;) {
                    nw::snd::internal::driver::StreamChannel* streamChannel = &mChannels[k];
                    nw::snd::internal::driver::MultiVoiceManager* instance = nw::snd::internal::driver::MultiVoiceManager::getInstance();
                    field<s32>(coefs, 0x0) = (s32)streamChannel;
                    nw::snd::internal::driver::MultiVoice* multiVoice = instance->alloc(1, 0x7FFF, (s32)&nw::snd::internal::driver::StreamSoundPlayer::voiceCallback, field<s32>(coefs, 0x0));
                    if (!multiVoice) break;
                    multiVoice->setFrontBypass(mIsFrontBypass);
                    streamChannel->mVoice = multiVoice;
                    if (nw::snd::internal::driver::getSampleFormat(mDataInfo.mFormat) == 3) {
                        u16 adpcmCoefficients = streamChannel->mAdpcmCoefficients[0];
                        s32 srcCoefs = (s32)((u8*)streamChannel + 0x2);
                        s32 dstCoefs = (s32)coefs - 2;
                        s32 restNum = 8;
                        do {
                            u16 nextCoef = field<u16>(srcCoefs, 0x4);
                            srcCoefs += 4;
                            field<u16>(dstCoefs, 0x2) = adpcmCoefficients;
                            adpcmCoefficients = field<u16>(srcCoefs, 0x2);
                            restNum--;
                            field<u16>(dstCoefs, 0x4) = nextCoef;
                            dstCoefs += 4;
                        } while (restNum != 0);
                        streamChannel->mVoice->setAdpcmCoefs(0, (s16*)coefs);
                    }
                    k++;
                    if (mChannelCount <= k) return true;
                }
                for (s32 n = 0; n < k; n++) {
                    s32 voiceChannelBase = (s32)((u8*)this + n * 544);
                    nw::snd::internal::driver::MultiVoice* allocatedVoice = (nw::snd::internal::driver::MultiVoice*)field<s32>(voiceChannelBase, 0xE58);
                    if (allocatedVoice) {
                        allocatedVoice->free();
                        field<s32>(voiceChannelBase, 0xE58) = 0;
                    }
                }
                s32 freeIndex = 0;
                if (mChannelCount <= 0) return false;
                for (;;) {
                    s32 freeChannelBase = (s32)((u8*)this + freeIndex * 544);
                    void* buffer = (void*)field<s32>(freeChannelBase, 0xE28);
                    if (buffer) {
                        mBufferPool->free(buffer);
                        field<s32>(freeChannelBase, 0xE28) = 0;
                    }
                    freeIndex++;
                    if (mChannelCount <= freeIndex) return false;
                }
            }
            return true;
        }
    }
    return false;
}

void nw::snd::internal::driver::StreamSoundPlayer::setTrackPan(u32 trackFlags, f32 pan)
{
    s32 i = 0;
    for (;;) {
        s32 trackCount = mTrackCount;
        if (trackCount <= i || (s32)trackFlags == 0) break;
        s32 isTarget = trackFlags & 1;
        if (isTarget != 0) trackCount = (s32)((u8*)this + i * 32);
        i++;
        if (isTarget != 0) field<f32>(trackCount, 0x1F40) = pan;
        trackFlags >>= 1;
    }
}

// Works out how many blocks fit into the buffers and where to start.
bool nw::snd::internal::driver::StreamSoundPlayer::setupBlocks()
{
    s32 loopCount;
    s32 startOffsetInBlock;
    s32 startBlockIndex;
    u32 blockSize = mBufferPool->mBlockSize;
    startBlockIndex = 0;
    startOffsetInBlock = 0;
    loopCount = 0;
    if (calcStartOffset(&startBlockIndex, &startOffsetInBlock, &loopCount)) {
        s32 offsetInBlock = startOffsetInBlock;
        if (offsetInBlock != 0) {
            mStartOffsetInBlock = offsetInBlock;
            mStartOffsetState = cStreamStartOffsetState_Waiting;
        }
        mLoopStartBlock = (u32)mDataInfo.mLoopStart / (u32)mDataInfo.mBlockSampleCount;
        s32 blockCount = mDataInfo.mBlockCount;
        mLastBlock = blockCount - 1;
        s32 streamBlockSize = mDataInfo.mBlockSize;
        mBufferBlockSize = streamBlockSize;
        if ((u32)streamBlockSize <= 0x2000) {
            s32 bufferBlockCount = blockSize / (u32)streamBlockSize;
            mBufferBlockCount = bufferBlockCount;
            if ((u32)bufferBlockCount >= 4) {
                if ((u32)bufferBlockCount > 32) bufferBlockCount = 32;
                mBufferBlockCount = bufferBlockCount;
                mLoadAheadBlockCount = bufferBlockCount - 1;
                field<s32>(this, 0x98) = bufferBlockCount - 1;
                s32 playBlockIndex = startBlockIndex;
                mPlayBlockIndex = playBlockIndex;
                mLoadBlockIndex = playBlockIndex;
                mLoadBufferBlockIndex = 0;
                mPlayBufferBlockIndex = 0;
                if (unk8A == 0) {
                    mLoadBufferBlockCount = bufferBlockCount;
                } else {
                    bufferBlockCount = blockCount;
                    mLoadBufferBlockCount = blockCount;
                }
                mPlayBufferBlockCount = bufferBlockCount;
                return true;
            }
        }
    }
    return false;
}
