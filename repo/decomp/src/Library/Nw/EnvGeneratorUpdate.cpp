#include "Library/Nw/EnvGeneratorUpdate.hpp"

#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/EnvStatus.hpp"
#include "Types.hpp"

extern s16 sSustainDecibelTable[128];

void nw::snd::internal::BasicSound::setVolume(s32 fadeFrames, f32 volume)
{
    s32 volumeCounter = mVolumeCounter;
    s32 volumeFrame = mVolumeFrame;
    if (volume < 0.0f) volume = 0.0f;
    f32 volumeTarget = mVolumeTarget;
    if (volumeCounter < volumeFrame) {
        f32 volumeOrigin = mVolumeOrigin;
        volumeTarget = (volumeTarget - volumeOrigin) * (f32)volumeCounter / (f32)volumeFrame + volumeOrigin;
    }
    mVolumeOrigin = volumeTarget;
    mVolumeTarget = volume;
    mVolumeFrame = fadeFrames;
    mVolumeCounter = 0;
}

void nw::snd::internal::EnvGenerator::initialize(f32 decibels)
{
    mAttack = sAttackTable[127];
    mHold = 0;
    mDecay = 65535.0f;
    mSustain = 0x7F;
    mRelease = 65535.0f;
    mValue = decibels * 10.0f;
    mStatus = cEnvStatus_Attack;
}

void nw::snd::internal::EnvGenerator::reset(f32 decibels)
{
    mValue = decibels * 10.0f;
    mStatus = cEnvStatus_Attack;
}

void nw::snd::internal::EnvGenerator::update(s32 msec)
{
    f32 attack;
    s32 hold;
    s32 i;
    u16 holdCounter;
    s32 loopEnd;
    switch (mStatus) {
    case cEnvStatus_Attack:
        loopEnd = msec + 1;
        i = 1;
        if (loopEnd <= 1) return;
        attack = mAttack;
        do {
            f32 newValue = mValue * attack;
            mValue = newValue;
            if (newValue > -0.03125f) {
                mValue = 0.0f;
                mStatus = cEnvStatus_Hold;
                hold = mHold;
                goto L22;
            }
            i++;
        } while (i < loopEnd);
        return;
    case cEnvStatus_Hold:
        holdCounter = mHoldCounter;
        if (holdCounter <= msec) {
            msec -= holdCounter;
            mHoldCounter = 0;
            mStatus = cEnvStatus_Decay;
            goto L29;
        }
        hold = holdCounter - msec;
        break;
    case cEnvStatus_Decay:
        goto L29;
    case cEnvStatus_Release:
        mValue = mValue - mRelease * (f32)msec;
        return;
    case cEnvStatus_Sustain: default:
        return;
    }
L22:;
    mHoldCounter = hold;
    return;
L29:;
    f32 sustainValue = (f32)sSustainDecibelTable[mSustain];
    f32 decayedValue = mValue - mDecay * (f32)msec;
    mValue = decayedValue;
    if (decayedValue < sustainValue) {
        mValue = sustainValue;
        mStatus = cEnvStatus_Sustain;
    }
    return;
}

nw::snd::internal::EnvGenerator* nw::snd::internal::EnvGenerator::construct()
{
    initialize(sMinEnvelopeDecibels);
    return this;
}
