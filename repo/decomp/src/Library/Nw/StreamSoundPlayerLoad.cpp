#include "Library/Nw/StreamSoundPlayerLoad.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nw/ChannelDisposer.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/StreamChannel.hpp"
#include "Library/Nw/StreamSoundPlayer.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/StreamSoundPlayerParts.hpp"
#include "Library/Nw/StreamStartOffsetState.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// A block is in the buffers: hands it to the voices.
bool nw::snd::internal::driver::StreamSoundPlayer::onBlockLoaded(s32 bufferBlockIndex, s32 blockIndex, s32 sampleNum, bool isLoopStart, bool isLastBlock)
{
    s16 coefs[16];
    s32 b48[5];
    bool isSetup = mIsSetup;
    if (isSetup) {
        s32 startOffsetInBlock = mStartOffsetInBlock;
        s32 sampleFormat = nw::snd::internal::driver::getSampleFormat(mDataInfo.mFormat);
        if (sampleFormat == 3 && mStartOffsetState == cStreamStartOffsetState_Waiting && startOffsetInBlock > 0) {
            s32 quotient = (s32)((join(0, startOffsetInBlock) + (s64)(s32)(s32)0x92492493 * startOffsetInBlock) >> 32);
            startOffsetInBlock = ((quotient >> 3) - (quotient >> 0x1F)) * 7 << 1;
        }
        s32 i = 0;
        if (mChannelCount > 0) {
            field<s32>(b48, 0x10) = bufferBlockIndex * 3;
            field<s32>(b48, 0xC) = sampleNum - startOffsetInBlock;
            do {
                field<s32>(b48, 0x8) = 2;
                s32 channelCount = mChannelCount;
                s32 j = 0;
                if (i + 2 > channelCount) field<s32>(b48, 0x8) = channelCount - i;
                if (field<s32>(b48, 0x8) > 0) {
                    do {
                        s32 channelBase = (s32)((u8*)this + i * 544);
                        u8* blockData = (u8*)(mBufferBlockSize * bufferBlockIndex + field<s32>(channelBase, 0xE28));
                        u8* startData = blockData;
                        if (mStartOffsetState == cStreamStartOffsetState_Waiting && startOffsetInBlock > 0) startData = &blockData[nw::snd::internal::getByteBySample(startOffsetInBlock, nw::snd::internal::driver::getSampleFormat(mDataInfo.mFormat))];
                        nn::snd::WaveBuffer* waveBuffer = (nn::snd::WaveBuffer*)(channelBase + (field<s32>(b48, 0x10) << 3) + 0xE5C);
                        nn::snd::initializeWaveBuffer(waveBuffer);
                        waveBuffer->mData = (s32)startData;
                        waveBuffer->mSampleNum = mStartOffsetState == cStreamStartOffsetState_Waiting && startOffsetInBlock > 0 ? field<s32>(b48, 0xC) : sampleNum;
                        s32 sampleFormatNow = nw::snd::internal::driver::getSampleFormat(mDataInfo.mFormat);
                        if (sampleFormatNow == 3) {
                            if (mStartOffsetState != cStreamStartOffsetState_Waiting) {
                                if (blockIndex == 0) {
                                    waveBuffer->mAdpcmContext = (nn::snd::AdpcmContext*)(channelBase + 0x103C);
                                } else {
                                    s32 loopContext = isLoopStart;
                                    if (loopContext != 0) loopContext = channelBase + 0x1042;
                                    waveBuffer->mAdpcmContext = (nn::snd::AdpcmContext*)loopContext;
                                }
                            } else {
                                s32 k = 8;
                                field<u16>(b48, 0x2) = field<u16>(channelBase, 0xE4E);
                                s32 srcCoefs = channelBase + 0xE2A;
                                field<u16>(b48, 0x4) = field<u16>(channelBase, 0xE50);
                                field<u16>(b48, 0x0) = field<u16>(blockData, 0x0);
                                u16 coef = field<u16>(srcCoefs, 0x2);
                                s32 dstCoefs = (s32)coefs - 2;
                                do {
                                    u16 nextCoef = field<u16>(srcCoefs, 0x4);
                                    srcCoefs += 4;
                                    field<u16>(dstCoefs, 0x2) = coef;
                                    coef = field<u16>(srcCoefs, 0x2);
                                    k--;
                                    field<u16>(dstCoefs, 0x4) = nextCoef;
                                    dstCoefs += 4;
                                } while (k != 0);
                                nw::snd::internal::driver::MultiVoice::calcAdpcmContext((nn::snd::AdpcmContext*)b48, coefs, startOffsetInBlock, blockData);
                                field<u16>(channelBase, 0x103C) = field<u16>(b48, 0x0);
                                field<u16>(channelBase, 0x103E) = field<u16>(b48, 0x2);
                                field<u16>(channelBase, 0x1040) = field<u16>(b48, 0x4);
                                waveBuffer->mAdpcmContext = (nn::snd::AdpcmContext*)(channelBase + 0x103C);
                            }
                        }
                        ((nw::snd::internal::driver::StreamChannel*)(channelBase + 0xE28))->appendWaveBuffer(waveBuffer, isLastBlock);
                        j++;
                        i++;
                    } while (j < field<s32>(b48, 0x8));
                }
            } while (mChannelCount > i);
        }
        if (mStartOffsetState == cStreamStartOffsetState_Waiting) mStartOffsetState = cStreamStartOffsetState_Applied;
        if (!mIsPrepared) {
            s32 prepareCount = mPrepareCount - 1;
            mPrepareCount = prepareCount;
            if (prepareCount == 0) mIsPrepared = true;
        }
        mLoadTaskCount--;
        isSetup = true;
    }
    return isSetup;
}

void nw::snd::internal::driver::StreamSoundPlayer::setTrackVolume(u32 trackFlags, f32 volume)
{
    s32 i = 0;
    for (;;) {
        s32 trackCount = mTrackCount;
        if (trackCount <= i || (s32)trackFlags == 0) break;
        s32 isTarget = trackFlags & 1;
        if (isTarget != 0) trackCount = (s32)((u8*)this + i * 32);
        i++;
        if (isTarget != 0) field<f32>(trackCount, 0x1F3C) = volume;
        trackFlags >>= 1;
    }
}
