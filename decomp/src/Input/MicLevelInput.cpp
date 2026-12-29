#include "Input/MicLevelInputParts.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Input/MicLevelInput.hpp"
#include "Library/Sound/MicInput.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003A2A90;

void MicLevelInput::update()
{
    if (mIsActive && mIsSampling) {
        al::MicInput::update();
        f32 x5 = calcLevel();
        mLevel = x5;
        if (x5 < 0.06f) mLevel = 0.0f;
    }
}

void rp::startMicLevelInput()
{
    getMicLevelInput()->mIsActive = true;
}

MicLevelInput::MicLevelInput()
    : al::MicInput(data_003A2A90)
{
    mIsActive = false;
    mLevel = 0.0f;
}

s32 MicLevelInput::sumAmplitude(s16* samples, s32 sampleNum)
{
    s32 sum = 0;
    if (sampleNum != 0) {
        s16* sample = &samples[-1];
        if ((sampleNum & 1) != 0) {
            s16 p2 = sample[1];
            sample = &sample[1];
            f32 x = (f32)p2;
            if (x < 0.0f) x = -x;
            sum = toInt(x);
        }
        s32 pairNum = (u32)sampleNum >> 1;
        s32 sum2 = 0;
        if (pairNum != 0) {
            do {
                s16 p3 = sample[1];
                s16 p4 = sample[2];
                sample = &sample[2];
                f32 x2 = (f32)p3;
                if (x2 < 0.0f) x2 = -x2;
                sum += toInt(x2);
                f32 x3 = (f32)p4;
                if (x3 < 0.0f) x3 = -x3;
                pairNum--;
                sum2 += toInt(x3);
            } while (pairNum != 0);
        }
        sum += sum2;
    }
    return sum;
}

f32 MicLevelInput::calcLevel()
{
    s32 amplitudeSum;
    s32 sampleNum;
    s32 average;
    s32 prevAddress = mPrevAddress;
    s32 currentAddress = mCurrentAddress;
    if ((u32)prevAddress >= (u32)currentAddress) {
        if ((u32)prevAddress <= (u32)currentAddress) goto L27;
        s32 firstNum = mSampleNum - ((u32)(prevAddress - (s32)mBuffer) >> 1);
        s32 firstSum = sumAmplitude((s16*)prevAddress, firstNum);
        u8* buffer = mBuffer;
        s32 v4 = firstSum;
        s32 secondNum = (u32)(mCurrentAddress - (s32)buffer) >> 1;
        amplitudeSum = sumAmplitude((s16*)buffer, secondNum) + v4;
        sampleNum = firstNum + secondNum;
    } else {
        sampleNum = (u32)(currentAddress - prevAddress) >> 1;
        amplitudeSum = sumAmplitude((s16*)prevAddress, sampleNum);
    }
    average = amplitudeSum / sampleNum;
    if (mNoiseMin > average || average > mNoiseMax) goto L28;
L27:;
    average = 0;
L28:;
    s32 noiseMax = mNoiseMax;
    return noiseMax >= average ? 0.0f : (average >= 0x50A7 ? 1.0f : (f32)(average - noiseMax) / (f32)(0x50A7 - noiseMax));
}
