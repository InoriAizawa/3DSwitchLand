#include "Library/Nw/BasicSoundPlayer.hpp"

#include "Library/Nn/DspComponent.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Types.hpp"

bool isExistGameDataHolder()
{
    s32 rootTask = (s32)al::getApplication();
    Application* application = (Application*)rootTask;
    if (application) {
        rootTask = ((Application*)rootTask)->isExistRootTask();
        if (rootTask != 0) {
            rootTask = (s32)application->getRootTask();
            if (rootTask != 0) {
                rootTask = field<s32>(rootTask, 0x1B0);
                if (rootTask != 0) {
                    rootTask = field<s32>(rootTask, 0x20);
                    if (rootTask != 0) rootTask = 1;
                }
            }
        }
    }
    return rootTask;
}

bool Application::isExistRootTask()
{
    s32 framework = (s32)mFramework;
    if (framework != 0) {
        framework = field<s32>(framework, 0x1C);
        if (framework != 0) {
            framework = field<s32>(framework, 0x90);
            if (framework != 0) framework = 1;
        }
    }
    return framework;
}

nw::snd::internal::driver::BasicSoundPlayer::BasicSoundPlayer()
{
    s32 v2;
    mFinalizedEvent.mState = 0;
    do {
        s32 v = ldrex((s32)&mFinalizedEvent);
        v2 = strex(-2, (s32)&mFinalizedEvent);
    } while (v2 != 0);
    mIsActive = false;
    mIsStarted = false;
    mIsPaused = false;
    mIsFinished = false;
    unkC = 0;
    mVolume = 1.0f;
    mPitch = 1.0f;
    mPan = 0.0f;
    mSurroundPan = 0.0f;
    mLpfFreq = 0.0f;
    mIsFrontBypass = false;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    mMainSend = 0.0f;
    mPanMode = 0;
    mPanCurve = 0;
    mFxSend[0] = 0.0f;
    mFxSend[1] = 0.0f;
    mFinalizedEvent.signal();
}

void nw::snd::internal::driver::SoundThread::registerPlayerCallback(nw::snd::internal::driver::PlayerCallback* callback)
{
    mPlayerCallbacks.insert(&mPlayerCallbacks.mNode, &callback->mCallbackLink);
}

void nw::snd::internal::driver::BasicSoundPlayer::initialize()
{
    mFinalizedEvent.clearSignal();
    mIsActive = false;
    mIsStarted = false;
    mIsPaused = false;
    mIsFinished = false;
    unkC = 0;
    mVolume = 1.0f;
    mPitch = 1.0f;
    mPan = 0.0f;
    mSurroundPan = 0.0f;
    mLpfFreq = 0.0f;
    mIsFrontBypass = false;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    mMainSend = 0.0f;
    mPanMode = 0;
    mPanCurve = 0;
    mFxSend[0] = 0.0f;
    mFxSend[1] = 0.0f;
    mPlayerHeapDataManager = NULL;
}

void nn::os::LightEvent::clearSignal()
{
    s32 v2;
    s32 v4;
    if (mState != 1) {
        if (mState == 0) {
            do {
                s32 v = ldrex((s32)this);
                v2 = strex(-1, (s32)this);
            } while (v2 != 0);
        }
    } else {
        do {
            s32 v3 = ldrex((s32)this);
            v4 = strex(-2, (s32)this);
        } while (v4 != 0);
    }
}

void updateGameDataDate()
{
    if (!isExistGameDataHolder()) return;
    GameDataHolder* gameDataHolder = getGameDataHolder();
    gameDataHolder->mCommonData->mDate.setNow();
}

void nw::snd::internal::driver::BasicSoundPlayer::finalize()
{
    mFinalizedEvent.signal();
}

void nn::os::LightEvent::signal()
{
    s32 v2;
    s32 v6;
    if (mState == -1) {
        do {
            s32 v5 = ldrex((s32)this);
            v6 = strex(0, (s32)this);
        } while (v6 != 0);
        nn::os::arbitrateAddress(sAddressArbiter, this, 0, 1);
        return;
    }
    if (mState != -2) return;
    do {
        s32 v = ldrex((s32)this);
        v2 = strex(1, (s32)this);
    } while (v2 != 0);
    nn::os::arbitrateAddress(sAddressArbiter, this, 0, -1);
}
