#include "Library/Nw/SoundUtil.hpp"

#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndOutputMode.hpp"
#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nn/SndWaveBufferStatus.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/EnvGeneratorUpdate.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/InternalPoolImpl.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/SoundHeap.hpp"
#include "Library/Sound/SeadAudioPlayerHeapCtrl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern void* sPreRepeatFuncs[3];
extern void* sPostRepeatFuncs[3];
extern u8 data_003B695C[];
extern s8 data_003B699C[];
extern s8 data_003B69DC[];
extern u8 data_003B6A1C[];
extern f32* sPanTables[3];
extern f32* sSurroundModePanTables[3];

f32 nw::anim::ResFloatCurve::evaluate(f32 frame)
{
    s32 lastSegmentOffset;
    s32* lastOffset;
    s32 segment;
    f32 wrappedFrame = wrapFrame(frame);
    u32 flags = mFlags;
    if ((s32)(flags & 1) != 0) return evaluateSum(wrappedFrame);
    if ((s32)(flags & 2) != 0) return flt(mSegmentNum);
    f32 searchFrame = wrappedFrame;
    if ((s32)(flags & 4) == 0) {
        s32* offset = &mSegmentOffsets[0];
        s32* offsetEnd = &offset[mSegmentNum];
        while (offsetEnd > offset) {
            s32 segmentOffset = *offset;
            segment = (s32)(segmentOffset == 0 ? NULL : (u8*)offset + segmentOffset);
            if (field<f32>(segment, 0x4) > searchFrame) goto L2C;
            offset = &offset[1];
        }
        lastSegmentOffset = offsetEnd[-1];
        lastOffset = &offsetEnd[-1];
        if (lastSegmentOffset != 0) goto L29;
    } else {
        lastSegmentOffset = mSegmentOffsets[0];
        lastOffset = &mSegmentOffsets[0];
        if (lastSegmentOffset != 0) goto L29;
    }
    segment = 0;
    goto L2C;
L29:;
    segment = (s32)((u8*)lastOffset + lastSegmentOffset);
L2C:;
    f32 segmentStart = field<f32>(segment, 0x0);
    s32 segmentFlags = field<s32>(segment, 0x8);
    if (segmentStart > wrappedFrame) wrappedFrame = segmentStart;
    if ((segmentFlags & 1) == 0) return ((f32 (*)(s32, s32, f32))sSegmentFuncs[((u32)(segmentFlags & 0x1C) >> 2) * 8 + ((u32)(segmentFlags & 0xE0) >> 5)])(segment + 0xC, segment, wrappedFrame - segmentStart);
    return field<f32>(segment, 0xC);
}

f32 nw::anim::ResFloatCurve::wrapFrame(f32 frame)
{
    typedef f32 (*RepeatFunc)(f32 frame, f32 startFrame, f32 endFrame);

    if (frame < mStartFrame) return ((RepeatFunc)sPreRepeatFuncs[mPreRepeatMethod])(frame, mStartFrame, mEndFrame);
    if (frame >= mEndFrame) return ((RepeatFunc)sPostRepeatFuncs[mPostRepeatMethod])(frame, mStartFrame, mEndFrame);
    return frame;
}

f32 floorF(f32 x)
{
    s32 valueBits = bits(x);
    s32 exponent = (s32)((u32)(valueBits << 1) >> 0x18) - 0x7F;
    if (exponent >= 0x17) return x;
    f32 inexactCheck = x + 1e30f;
    if (exponent >= 0) {
        if ((valueBits & lsr(0x7FFFFF, exponent)) == 0) return x;
        if (0.0f < inexactCheck) {
            if (valueBits < 0) valueBits += lsr(0x800000, exponent);
            valueBits &= ~lsr(0x7FFFFF, exponent);
        }
    } else if (0.0f < inexactCheck) {
        if (valueBits >= 0) {
            valueBits = 0;
        } else if (valueBits != (s32)(s32)0x80000000) {
            valueBits = (s32)(s32)0xBF800000;
        }
    }
    return flt(valueBits);
}

void* nw::ut::FrameHeap::destroy()
{
    finalizeBase();
    return this;
}

void nw::snd::internal::FrameHeap::clear()
{
    clearSection();
    mHeap->free(3);
    newSection();
}

bool nw::snd::internal::FrameHeap::newSection()
{
    s32 section = (s32)mHeap->alloc(0x14, 4);
    if (section != 0) {
        field<s32>(section, 0x0) = 0;
        field<s32>(section, 0x4) = 0;
        field<s32>(section, 0x8) = 0;
        field<s32>(section, 0xC) = 0;
        field<s32>(section, 0x10) = 0;
        field<s32>(section, 0x0) = 0;
        field<s32>(section, 0x4) = 0;
        field<s32>(section, 0x8) = 0;
        field<s32>(section, 0xC) = section + 0xC;
        field<s32>(section, 0x10) = section + 0xC;
        mSections.insert(&mSections.mNode, (nw::ut::internal::LinkListNode*)section);
        section = 1;
    }
    return section;
}

void nw::snd::internal::FrameHeap::clearSection()
{
    while ((s32)mSections.mCount != 0) {
        nw::ut::internal::LinkListNode* section = mSections.mNode.mPrev;
        s32 link = (s32)((u8*)section + 0xC);
        for (;;) {
            s32 isEnd = link != field<s32>(section, 0xC) ? 0 : 1;
            if ((isEnd ^ 1) == 0) break;
            link = field<s32>(link, 0x4);
            s32 disposeCallback = field<s32>(link, 0x10);
            if (disposeCallback != 0) ((void (*)(s32, s32, s32))disposeCallback)(field<s32>(link, 0x8), field<s32>(link, 0xC), field<s32>(link, 0x14));
        }
        ((nw::ut::internal::LinkListImpl*)((u8*)section + 0x8))->eraseRange((nw::ut::internal::LinkListNode*)field<s32>(section, 0xC), (nw::ut::internal::LinkListNode*)((u8*)section + 0xC));
        mSections.erase(section);
    }
}

f32 nw::snd::internal::CurveLfo::getValue()
{
    s32 sineValue;
    f32 depth = mParam.mDepth;
    f32 value = 0.0f;
    if (depth != value && mDelayCounter >= mParam.mDelay) {
        s32 phase = toInt(mCounter * 128.0f);
        if (phase < 32) {
            sineValue = data_003B699C[phase];
        } else {
            sineValue = phase < 64 ? data_003B69DC[phase * -1] : (phase >= 0x60 ? (s8)-data_003B6A1C[phase * -1] : (s8)-data_003B695C[phase]);
        }
        value = (f32)(u32)mParam.mRange * (depth * ((f32)sineValue * 0.007874016f));
    }
    return value;
}

void nw::snd::internal::driver::Channel::voiceCallback(nw::snd::internal::driver::MultiVoice* voice, s32 status, nw::snd::internal::driver::Channel* channel)
{
    s32 channelStatus = 2;
    if (status == 0) {
        voice->free();
    } else if (status == 1) {
        channelStatus = 3;
        voice->free();
    } else if (status == 2 || status == 3) {
        channelStatus = 1;
    }
    s32 callback = channel->mCallback;
    if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)channel, channelStatus, channel->mCallbackArg);
    channel->mVoice = NULL;
    channel->mIsPaused = false;
    channel->mIsActive = false;
    channel->mIsAllocated = false;
    nw::snd::internal::driver::ChannelManager::getInstance()->free(channel);
}

void nw::snd::internal::driver::ChannelManager::free(nw::snd::internal::driver::Channel* channel)
{
    mChannels.erase(&channel->mLink);
    if (!channel) return;
    channel->destruct();
    ((nw::snd::internal::PoolImpl*)this)->free(channel);
}

void nn::snd::freeVoice(nn::snd::Voice* voice)
{
    sVoiceManager.free(voice);
}

f32 nw::snd::internal::calcSurroundPanRatio(const nw::snd::internal::PanInfo& panInfo, f32 surroundPan)
{
    if (surroundPan > 2.0f) {
        surroundPan = 2.0f;
    } else if (surroundPan < 0.0f) {
        surroundPan = 0.0f;
    }
    f32 sPanTables2 = sPanTables[panInfo.mCurve][toInt(0.5f + surroundPan * 0.5f * 256.0f)];
    if (sPanTables2 > 2.0f) return 2.0f;
    if (sPanTables2 < 0.0f) sPanTables2 = 0.0f;
    return sPanTables2;
}

f32 nw::snd::internal::calcPanRatio(const nw::snd::internal::PanInfo& panInfo, f32 pan)
{
    if (pan > 1.0f) {
        pan = 1.0f;
    } else if (pan < -1.0f) {
        pan = -1.0f;
    }
    f32 panRate = (pan + 1.0f) * 0.5f;
    if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
    s32 panTable = field<s32>(sHardwareManager.mOutputMode != cSndOutputMode_Surround ? (void*)sPanTables : (void*)sSurroundModePanTables, panInfo.mCurve * 4);
    f32 ratio = field<f32>(panTable, toInt(0.5f + panRate * 256.0f) * 4);
    if (panInfo.mIsCenterZeroDecibel) ratio = ratio / field<f32>(panTable, 0x200);
    if (!panInfo.mIsZeroDecibelClamp) {
        if (ratio > 2.0f) return 2.0f;
        if (!(ratio < 0.0f)) return ratio;
    } else {
        if (ratio > 1.0f) {
            ratio = 1.0f;
            return ratio;
        }
        if (!(ratio < 0.0f)) return ratio;
    }
    return 0.0f;
}

s16* nw::snd::internal::driver::SequenceTrack::getVariablePtr(s32 varNo)
{
    return varNo < 16 ? &mVariables[varNo] : NULL;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackParam(u32 trackFlags, s32 func, s32 adjust, f32 value)
{
    u32 flags = trackFlags;
    s32 i = 0;
    while ((s32)flags != 0) {
        if ((s32)(flags & 1) != 0) {
            nw::snd::internal::driver::SequenceTrack* track = i <= 0xF ? mTracks[i] : NULL;
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (adjust >> 1));
                ((void (*)(s32, f32))((adjust & 1) != 0 ? field<s32>(field<s32>(adjustedTrack, 0x0), func) : func))(adjustedTrack, value);
            }
        }
        i++;
        flags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceTrack::close()
{
    updateChannelParam();
    nw::snd::internal::driver::Channel* channelList = mChannelList;
    while (channelList) {
        bool isActive = channelList->mIsActive;
        if (isActive) isActive = true;
        if (isActive) channelList->noteOff();
        channelList = channelList->mNext;
    }
    nw::snd::internal::driver::Channel* channelList2 = mChannelList;
    while (channelList2) {
        channelList2->clearCallback();
        channelList2 = channelList2->mNext;
    }
    mChannelList = NULL;
    mIsOpened = false;
}

void nw::snd::internal::driver::MultiVoice::setPan(f32 pan)
{
    if (mPan != pan) {
        mPan = pan;
        mSyncFlags |= 8;
    }
}

void nn::snd::initializeWaveBuffer(nn::snd::WaveBuffer* buffer)
{
    buffer->mData = 0;
    buffer->mSampleNum = 0;
    buffer->mAdpcmContext = NULL;
    buffer->mUserParam = 0;
    field<s32>(buffer, 0x10) = 0;
    buffer->mNext = NULL;
    buffer->mStatus = cSndWaveBufferStatus_Free;
}

u32 nw::snd::internal::getByteBySample(u32 sampleNum, s32 format)
{
    u32 byteNum = 0;
    if (format == 0) {
        byteNum = sampleNum;
    } else if (format == 1) {
        byteNum = sampleNum << 1;
    } else if (format == 3) {
        s32 frameNum = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)sampleNum * (u32)0x49249249)) >> 32) >> 2;
        s32 minusFrameSamples = frameNum - (frameNum << 3);
        s32 nibbleNum = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)sampleNum * (u32)0x49249249)) >> 32) >> 2 << 4;
        if ((s32)(sampleNum + (minusFrameSamples << 1)) != 0) nibbleNum = (s32)(nibbleNum + (sampleNum + (minusFrameSamples << 1))) + 2;
        byteNum = (u32)nibbleNum >> 1;
    }
    return byteNum;
}
