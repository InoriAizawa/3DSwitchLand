#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/EnvGeneratorUpdate.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/LfoTarget.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::Channel::initParam(s32 callback, s32 callbackArg)
{
    s32 v = 0;
    mCallback = callback;
    mCallbackArg = callbackArg;
    mNext = (nw::snd::internal::driver::Channel*)v;
    mIsPaused = v;
    mIsAutoSweep = true;
    mIsReleasePriorityFix = v;
    mIsIgnoreNoteOff = v;
    mIsLoop = v;
    mLoopStartFrame = v;
    mLength = v;
    mKey = 0x3C;
    mOriginalKey = 0x3C;
    mInitVolume = 1.0f;
    mInitPan = 0.0f;
    mInitSurroundPan = 0.0f;
    mTune = 1.0f;
    mCent = 0.0f;
    mCentPitch = 1.0f;
    mUserVolume = 1.0f;
    mUserPitch = 0.0f;
    mUserPitchRatio = 1.0f;
    mUserPan = 0.0f;
    mUserSurroundPan = 0.0f;
    mUserLowPassFreq = 0.0f;
    mBiquadFilterType = v;
    mBiquadFilterValue = 0.0f;
    mUserMainSend = 0.0f;
    mUserFxSends[0] = 0.0f;
    mUserFxSends[1] = 0.0f;
    mSilenceVolumeFrom = 0xFF;
    mSilenceVolumeTo = 0xFF;
    mSilenceFrames = v;
    mSilenceCounter = v;
    mSweepPitch = 0.0f;
    mSweepLength = v;
    mSweepCounter = v;
    mEnvelope.initialize(sMinEnvelopeDecibels);
    mLfo.mParam.initialize();
    mLfoTarget = (LfoTarget)v;
    mPanMode = v;
    mPanCurve = v;
    mKeyGroup = v;
    if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
    u8 interpolationType = sHardwareManager.mInterpolationType;
    if (interpolationType == 0) {
        v = 2;
    } else if (interpolationType == 1) {
        v = 1;
    }
    mInterpolationType = v;
}
