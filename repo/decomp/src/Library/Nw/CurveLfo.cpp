#include "Library/Nw/SoundUtil.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::CurveLfo::reset()
{
    mCounter = 0.0f;
    mDelayCounter = 0;
}

void nw::snd::internal::CurveLfo::update(s32 msec)
{
    u32 delay = mParam.mDelay;
    u32 delayCounter = mDelayCounter;
    if (delayCounter < delay) {
        s32 nextCounter = delayCounter + msec;
        if ((u32)nextCounter <= delay) {
            mDelayCounter = nextCounter;
            return;
        }
        msec = msec - (delay - delayCounter);
        mDelayCounter = delay;
    }
    f32 phase = mCounter + mParam.mSpeed * ((f32)msec * 0.001f);
    mCounter = phase - (f32)toInt(phase);
}
