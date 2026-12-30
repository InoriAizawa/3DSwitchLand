#include "Library/Nw/SequenceSoundPlayerTrack.hpp"

#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sSetSilenceFunc;
extern s32 sSetSilenceAdjust;
extern s32 sSetSurroundPanFunc;
extern s32 sSetSurroundPanAdjust;
extern s32 sSetLpfFreqFunc;
extern s32 sSetLpfFreqAdjust;
extern s32 sSetBiquadFilterFunc;
extern s32 sSetBiquadFilterAdjust;
extern s32 sSetPanRangeFunc;
extern s32 sSetPanRangeAdjust;
extern s32 sSetModDepthFunc;
extern s32 sSetModDepthAdjust;
extern s32 sSetModSpeedFunc;
extern s32 sSetModSpeedAdjust;
extern s32 sSetBankIndexFunc;
extern s32 sSetBankIndexAdjust;
extern s32 sSetTransposeFunc;
extern s32 sSetTransposeAdjust;
extern s32 sSetVelocityRangeFunc;
extern s32 sSetVelocityRangeAdjust;

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackLpfFreq(u32 trackFlags, f32 freq)
{
    setTrackParam(trackFlags, sSetLpfFreqFunc, sSetLpfFreqAdjust, freq);
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackSilence(u32 trackFlags, bool isSilence, s32 fadeTime)
{
    s64 q1;
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 func = sSetSilenceFunc;
    s32 adjust = sSetSilenceAdjust;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0) {
            nw::snd::internal::driver::SequenceTrack* track = i <= 0xF ? mTracks[i] : NULL;
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (adjust >> 1));
                if ((adjust & 1) != 0) trackFlags = field<s32>(adjustedTrack, 0x0);
                q1 = ((s64 (*)(s32, s32, s32))((adjust & 1) == 0 ? func : field<s32>(trackFlags, func)))(adjustedTrack, isSilence, fadeTime);
                trackFlags = (s32)(q1 >> 32);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setLocalVariable(s32 varNo, s16 value)
{
    mLocalVariables[varNo] = value;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackModDepth(u32 trackFlags, f32 depth)
{
    setTrackParam(trackFlags, sSetModDepthFunc, sSetModDepthAdjust, depth);
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackModSpeed(u32 trackFlags, f32 speed)
{
    setTrackParam(trackFlags, sSetModSpeedFunc, sSetModSpeedAdjust, speed);
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackPanRange(u32 trackFlags, f32 range)
{
    setTrackParam(trackFlags, sSetPanRangeFunc, sSetPanRangeAdjust, range);
}

void nw::snd::internal::driver::SequenceSoundPlayer::setGlobalVariable(s32 varNo, s16 value)
{
    sGlobalVariables[varNo] = value;
}

// Does nothing when the player has no such bank.
bool nw::snd::internal::driver::SequenceSoundPlayer::setTrackBankIndex(u32 trackFlags, s32 bankIndex)
{
    s32 bankFiles = (s32)mBankFiles[bankIndex];
    if (bankFiles != 0) {
        u32 restFlags = trackFlags;
        s32 i = 0;
        s32 func = sSetBankIndexFunc;
        s32 adjust = sSetBankIndexAdjust;
        while ((s32)restFlags != 0) {
            if ((s32)(restFlags & 1) != 0) {
                nw::snd::internal::driver::SequenceTrack* track = i <= 0xF ? mTracks[i] : NULL;
                if (track) {
                    s32 adjustedTrack = (s32)((u8*)track + (adjust >> 1));
                    ((void (*)(s32, s32))((adjust & 1) != 0 ? field<s32>(field<s32>(adjustedTrack, 0x0), func) : func))(adjustedTrack, bankIndex);
                }
            }
            i++;
            restFlags >>= 1;
            if (i >= 16) break;
        }
        bankFiles = 1;
    }
    return bankFiles;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackTranspose(u32 trackFlags, s8 transpose)
{
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 func = sSetTransposeFunc;
    s32 adjust = sSetTransposeAdjust;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0) {
            nw::snd::internal::driver::SequenceTrack* track = i <= 0xF ? mTracks[i] : NULL;
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (adjust >> 1));
                ((void (*)(s32, s32))((adjust & 1) != 0 ? field<s32>(field<s32>(adjustedTrack, 0x0), func) : func))(adjustedTrack, transpose);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackSurroundPan(u32 trackFlags, f32 pan)
{
    setTrackParam(trackFlags, sSetSurroundPanFunc, sSetSurroundPanAdjust, pan);
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackBiquadFilter(u32 trackFlags, s32 type, f32 value)
{
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 func = sSetBiquadFilterFunc;
    s32 adjust = sSetBiquadFilterAdjust;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0) {
            nw::snd::internal::driver::SequenceTrack* track = i <= 0xF ? mTracks[i] : NULL;
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (adjust >> 1));
                ((void (*)(s32, s32, f32))((adjust & 1) != 0 ? field<s32>(field<s32>(adjustedTrack, 0x0), func) : func))(adjustedTrack, type, value);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackVelocityRange(u32 trackFlags, f32 range)
{
    setTrackParam(trackFlags, sSetVelocityRangeFunc, sSetVelocityRangeAdjust, range);
}
