#include "Library/Audio/BgmBeatCounterUpdate.hpp"

#include "Library/Audio/BgmBeatCounter.hpp"
#include "Types.hpp"

void al::BgmBeatCounter::update(s32 sample)
{
    s32 sample2 = mSample;
    mSample = sample;
    mPrevSample = sample2;
}

// How often that beat of the measure came since the last update.
s32 al::BgmBeatCounter::calcBeatNum(bool isHurryUp, s32 beat)
{
    s32 beatNumHurry;
    s32 startSampleHurry;
    s32 sample;
    al::BgmPlayParam* playParam = *mPlayParam;
    if (playParam) {
        s32 prevSample = mPrevSample;
        s32 i = 0;
        for (;;) {
            if (isHurryUp) {
                beatNumHurry = playParam->mBeatNumHurry;
                startSampleHurry = playParam->mStartSampleHurry;
            } else {
                beatNumHurry = playParam->mBeatNum;
                startSampleHurry = playParam->mStartSample;
            }
            s32 beatSample = (i * beatNumHurry + beat - 1) * (isHurryUp ? playParam->mOneMeasureSampleHurry : playParam->mOneMeasureSample) + startSampleHurry - 0x834;
            if (beatSample < 1) {
                beatSample = 1;
            } else if (0x927C00 < beatSample) {
                beatSample = 0x927C00;
            }
            if (prevSample < beatSample) {
                sample = mSample;
                if (sample >= beatSample) break;
            }
            i++;
            if (beatSample >= 0x927C00) return 0;
        }
        return (sample - prevSample) / (isHurryUp ? playParam->mOneMeasureSampleHurry : playParam->mOneMeasureSample) + 1;
    }
    return 0;
}
