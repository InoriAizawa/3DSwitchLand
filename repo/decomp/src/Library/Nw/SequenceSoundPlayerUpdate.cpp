#include "Library/Nw/SequenceSoundPlayerUpdate.hpp"

#include "Library/Crt/CppInitialize.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/EnvStatus.hpp"
#include "Library/Nw/MmlSequenceTrackAllocator.hpp"
#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Library/Nw/SoundThreadPlayerCallback.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 func_003A0B24(s32, s32, s32);

// Moves the track's fades on by one tick and carries out what is due; gives -1 when the track has ended.
s32 nw::snd::internal::driver::SequenceTrack::parseNextTick(bool isNoteOn)
{
    s32 isOpened = mIsOpened;
    if (isOpened != 0) {
        s16 volumeCounter = mVolumeCounter;
        if (volumeCounter < mVolumeFrame) mVolumeCounter = volumeCounter + 1;
        s16 panCounter = mPanCounter;
        if (panCounter < mPanFrame) mPanCounter = panCounter + 1;
        s16 surroundPanCounter = mSurroundPanCounter;
        if (surroundPanCounter < mSurroundPanFrame) mSurroundPanCounter = surroundPanCounter + 1;
        s16 pitchBendCounter = mPitchBendCounter;
        if (pitchBendCounter < mPitchBendFrame) mPitchBendCounter = pitchBendCounter + 1;
        if (mIsNoteFinishWait) {
            if (mChannelList) return 1;
            mIsNoteFinishWait = false;
        }
        s32 wait = mWait;
        if (wait > 0) {
            mWait = wait - 1;
            if (wait - 1 > 0) return 1;
        }
        if (mCurrentAddress) {
            do {
                if (mWait != 0 || mIsNoteFinishWait) return 1;
            } while (parse(isNoteOn) != 1);
            isOpened = -1;
            return isOpened;
        }
        return 1;
    }
    return isOpened;
}

void nw::snd::internal::driver::SequenceTrack::freeAllChannels()
{
    nw::snd::internal::driver::Channel* channelList = mChannelList;
    while (channelList) {
        channelList->clearCallback();
        channelList = channelList->mNext;
    }
    mChannelList = NULL;
}

void nw::snd::internal::driver::SequenceTrack::updateChannelLength()
{
    s32 isOpened = mIsOpened;
    if (isOpened != 0) {
        nw::snd::internal::driver::Channel* channelList = mChannelList;
        while (channelList) {
            s32 length = channelList->mLength;
            if (length > 0) {
                length--;
                channelList->mLength = length;
            }
            if (length == 0 && channelList->mEnvelope.mStatus != cEnvStatus_Release && !mIsDamper) channelList->release();
            isOpened = channelList->mIsAutoSweep;
            if (isOpened != 0) isOpened = 1;
            if (isOpened == 0) {
                isOpened = (s32)channelList;
                ((nw::snd::internal::driver::Channel*)isOpened)->updateSweep(1);
            }
            channelList = channelList->mNext;
        }
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::updateTick()
{
    s64 q1;
    s64 q2;
    u16 tempo = mTempo;
    f32 ticksPerMsec = (f32)(u32)(mTimebase * tempo) * mTempoRatio * 0.000016666667f;
    if (ticksPerMsec != 0.0f) {
        s32 restTimeLow = 0x4E200000;
        s32 restTimeHigh = 0;
        q1 = _ll_ufrom_f(bits(mTickFraction * 268111856.0f / ticksPerMsec), tempo);
        u64 v3 = (s32)q1;
        s32 v4 = (s32)(q1 >> 32);
        u64 tickTimeLow = v3;
        s32 tickTimeHigh = v4;
        for (;;) {
            if ((s32)((join(tickTimeHigh, 0) + join(~restTimeHigh, 0) + join((tickTimeLow >= (u32)restTimeLow), 0)) >> 32) != 0) {
                mTickFraction = flt(__aeabi_ul2f(join(tickTimeLow - restTimeLow, tickTimeHigh - restTimeHigh - ((tickTimeLow >= (u32)restTimeLow) ^ 1)))) * ticksPerMsec * 3.7297867e-9f;
                return;
            }
            s32 v7 = restTimeLow;
            restTimeLow -= tickTimeLow;
            restTimeHigh = restTimeHigh - tickTimeHigh - (((u32)v7 >= tickTimeLow) ^ 1);
            s32 isAnyOpened = 0;
            s32 trackNo = isAnyOpened;
            do {
                nw::snd::internal::driver::SequenceTrack* track = trackNo <= 0xF ? mTracks[trackNo] : NULL;
                if (track) {
                    track->updateChannelLength();
                    s32 tickResult = track->parseNextTick(true);
                    if (tickResult < 0) {
                        nw::snd::internal::driver::SequenceTrack* endedTrack = trackNo <= 0xF ? mTracks[trackNo] : NULL;
                        if (endedTrack) {
                            endedTrack->close();
                            nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator = mTrackAllocator;
                            s32 v16 = (s32)((u8*)this + trackNo * 4);
                            trackAllocator->freeTrack((nw::snd::internal::driver::SequenceTrack*)field<s32>(v16, 0x88));
                            field<s32>(v16, 0x88) = 0;
                        }
                    }
                    if (track->mIsOpened) isAnyOpened = 1;
                }
                trackNo++;
            } while (trackNo < 16);
            s32 isAllClosed = 1 >= (u32)isAnyOpened ? 1 - isAnyOpened : 0;
            if (isAllClosed != 0) break;
            mTickCounter = (s32)mTickCounter + 1;
            u16 tempo2 = mTempo;
            ticksPerMsec = (f32)(u32)(mTimebase * tempo2) * 0.000016666667f * mTempoRatio;
            if (ticksPerMsec == 0.0f) return;
            q2 = _ll_ufrom_f(bits(268111856.0f / ticksPerMsec), tempo2);
            u64 v20 = (s32)q2;
            s32 v21 = (s32)(q2 >> 32);
            tickTimeLow = v20;
            tickTimeHigh = v21;
        }
        if (mIsStarted) {
            nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
            mIsStarted = false;
        }
        for (s32 i = 0; i < 16; i++) {
            nw::snd::internal::driver::SequenceTrack* closedTrack = i <= 0xF ? mTracks[i] : NULL;
            if (closedTrack) {
                closedTrack->close();
                nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator2 = mTrackAllocator;
                s32 v26 = (s32)((u8*)this + i * 4);
                trackAllocator2->freeTrack((nw::snd::internal::driver::SequenceTrack*)field<s32>(v26, 0x88));
                field<s32>(v26, 0x88) = 0;
            }
        }
        mIsFinished = true;
    }
}

// Runs up to 768 ticks per frame without sound, until the skipped part is over.
void nw::snd::internal::driver::SequenceSoundPlayer::skipTick()
{
    for (s32 i = 0; i < 16; i++) {
        nw::snd::internal::driver::SequenceTrack* track = i <= 0xF ? mTracks[i] : NULL;
        if (track) {
            track->releaseAllChannels(0x7F);
            track->freeAllChannels();
        }
    }
    s32 tickCount = 0;
    s32 v5 = tickCount;
    for (;;) {
        s32 skipTickCounter = mSkipTickCounter;
        if (skipTickCounter == 0 && (f32)(u32)(mTimebase * mTempo) * mTempoRatio * 0.000016666667f * mSkipTimeCounter < 1.0f) {
            mSkipTimeCounter = 0.0f;
        } else if (tickCount < 0x300) {
            if (skipTickCounter != 0) {
                mSkipTickCounter = skipTickCounter - 1;
            } else {
                mSkipTimeCounter = mSkipTimeCounter - 1.0f / ((f32)(u32)(mTimebase * mTempo) * 0.000016666667f * mTempoRatio);
            }
            s32 isAnyOpened = 0;
            s32 trackNo = isAnyOpened;
            do {
                nw::snd::internal::driver::SequenceTrack* playedTrack = trackNo <= 0xF ? mTracks[trackNo] : NULL;
                if (playedTrack) {
                    playedTrack->updateChannelLength();
                    s32 tickResult = playedTrack->parseNextTick(false);
                    if (tickResult < 0) {
                        nw::snd::internal::driver::SequenceTrack* endedTrack = trackNo <= 0xF ? mTracks[trackNo] : NULL;
                        if (endedTrack) {
                            endedTrack->close();
                            nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator = mTrackAllocator;
                            s32 v14 = (s32)((u8*)this + trackNo * 4);
                            trackAllocator->freeTrack((nw::snd::internal::driver::SequenceTrack*)field<s32>(v14, 0x88));
                            field<s32>(v14, 0x88) = v5;
                        }
                    }
                    if (playedTrack->mIsOpened) isAnyOpened = 1;
                }
                trackNo++;
            } while (trackNo < 16);
            if (isAnyOpened == 0) break;
            tickCount++;
            mTickCounter = (s32)mTickCounter + 1;
            continue;
        }
        return;
    }
    if (mIsStarted) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
        mIsStarted = v5;
    }
    for (s32 k = 0; k < 16; k++) {
        nw::snd::internal::driver::SequenceTrack* closedTrack = k <= 0xF ? mTracks[k] : NULL;
        if (closedTrack) {
            closedTrack->close();
            nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator2 = mTrackAllocator;
            s32 v21 = (s32)((u8*)this + k * 4);
            trackAllocator2->freeTrack((nw::snd::internal::driver::SequenceTrack*)field<s32>(v21, 0x88));
            field<s32>(v21, 0x88) = v5;
        }
    }
    mIsFinished = true;
}

void nw::snd::internal::driver::Channel::updateSweep(s32 count)
{
    s32 counter = count + mSweepCounter;
    mSweepCounter = counter;
    s32 sweepLength = mSweepLength;
    if (counter > sweepLength) counter = sweepLength;
    mSweepCounter = counter;
}

void nw::snd::internal::driver::Channel::release()
{
    if (!mIsIgnoreNoteOff) {
        if (mEnvelope.mStatus != cEnvStatus_Release) {
            nw::snd::internal::driver::MultiVoice* voice = mVoice;
            if (voice && !mIsReleasePriorityFix) voice->setPriority(1);
            mEnvelope.mStatus = cEnvStatus_Release;
        }
        mIsPaused = false;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::onShutdown()
{
    stop();
}

void nw::snd::internal::driver::SequenceSoundPlayer::onUpdateFrame()
{
    if (mIsActive && mIsStarted) {
        if (mSkipTickCounter == 0 && !(mSkipTimeCounter > 0.0f)) {
            if (!mIsPaused) updateTick();
        } else {
            skipTick();
        }
        s32 i = 0;
        for (;;) {
            nw::snd::internal::driver::SequenceTrack* tracks = mTracks[i];
            for (;;) {
                if (tracks) tracks->updateChannelParam();
                i++;
                if (i >= 16) return;
                if (i <= 0xF) break;
                tracks = NULL;
            }
        }
    }
}

s32 _ll_uto_f(s32 low, s32 high)
{
    return func_003A0B24(low, high, 0x3F800000);
}

s32 _ll_sto_f(s32 low, s32 high)
{
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v = high & (s32)0x80000000;
    if (v >= 0) {
        v3 = high;
        v2 = (1 != 0);
        v4 = v3;
        v5 = (v | 0x3F800000) + 0xF000000;
        if (v4 == 0) goto L8_1;
    } else {
        s32 v6 = low;
        low = -low;
        high = -high - ((0 >= (u32)v6) ^ 1);
        v3 = high;
        v2 = (0 >= (u32)v6);
        v4 = v3;
        v5 = (v | 0x3F800000) + 0xF000000;
        if (v4 == 0) goto L8_1;
    }
    v3 = 32;
    goto LA;
L8_1:;
    high = low;
    if (high == 0) return low;
LA:;
    s32 v7 = v3 - clz(high);
    s32 v8 = lsl(high, clz(high)) | lsr(low, v7);
    s32 v9 = (u32)v8 >> 7 & 1;
    s32 v10 = lsl(low, 32 - v7) | v8 << 0x19;
    s32 v11 = v5 + (v7 << 0x17) + ((u32)v8 >> 8) + (v9 != 0);
    if (v10 != 0) {
        v9 = 0;
        v10 = 0x4000000;
    }
    if (v9 != 0) v11 &= ~1;
    return v11;
}

s32 _frem(s32 x, s32 y)
{
    const u32 cInfinity = 0xFF000000, cNan = 0x7FC00000, cOne = 0x10000;
    u32 sizeX = x << 1, sizeY = y << 1;
    if (sizeX >= cInfinity || sizeY >= cInfinity) {
        if (sizeX >= cInfinity || sizeY > cInfinity) return cNan;
        return sizeX != 0 && sizeX < 0x1000000 ? 0 : x;                  // what is left of dividing by infinity
    }
    s32 exponentY = (u32)y >> 7 & 0xFF0000, exponentX = (u32)x >> 7 & 0xFF0000;
    if (exponentX == 0 || exponentY == 0) {                              // a zero, or too small for a normal number
        if (exponentY == 0) return cNan;
        return sizeX == 0 ? x : 0;
    }
    bool isNegative = x < 0, wasNegative = x < 0, wasSubtracted = false;
    u32 rest = 0x80000000 | x << 8, divisor = 0x80000000 | y << 8;
    exponentY -= cOne;
    while (exponentX > exponentY) {
        wasSubtracted = false;
        if (rest >= 0x80000000) {
            wasSubtracted = true;
            if (rest < divisor) {
                rest = divisor - rest;
                isNegative = !isNegative;
            } else {
                rest -= divisor;
            }
        }
        rest <<= 1;
        exponentX -= cOne;
    }
    if (exponentX >> 16 >= exponentY >> 16 && (rest > divisor || (rest == divisor && wasSubtracted))) {
        rest = divisor * 2 - rest;
        isNegative = !isNegative;
    }
    bool isWhole = rest >> 31;
    rest <<= 1;
    if (!isWhole) {
        if (rest == 0) return wasNegative ? 0x80000000 : 0;
        s32 shift = clz(rest) + 1;
        rest = rest << (shift - 1) << 1;
        exponentX -= shift << 16;
    }
    if (exponentX <= 0) return 0;
    return exponentX << 7 | rest >> 9 | isNegative << 31;
}

u64 _ll_ufrom_f(s32 value, s32 unused)
{
    const u32 cInfinity = 0xFF000000, cOne = 0x7F000000;
    u32 size = value << 1;                                               // without the sign
    s32 shift = 0xBE - (s32)(size >> 24);                                // how far the mantissa is below the highest digit
    if (value < 0 ? size >= cOne : shift < 0) {
        if (size > cInfinity) return 0;                                  // not a number
        return _ll_ufrom_f_saturate(value);
    }
    if (value < 0) return 0;
    u64 mantissa = (u64)(0x80000000 | value << 8) << 32;
    return shift < 64 ? mantissa >> shift : 0;
}
