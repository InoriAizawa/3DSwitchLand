#include "Library/Audio/BgmBeatCounterUpdate.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::BgmLinePlayer::applyParam()
{
    al::BgmTrackCtrl* trackCtrl = mTrackCtrl;
    if (!mPlayParam->mIsUseHeadPhoneSwap) {
        trackCtrl->mIsUseHeadPhone = false;
    } else {
        trackCtrl->mIsUseHeadPhone = nn::snd::getHeadphoneStatus();
    }
    mTrackCtrl->mIsInWater = mIsInWater;
    mTrackCtrl->updateState(mPlayParam->mIsUseWaterSwap);
    mTrackCtrl->applyState(0);
    al::BgmPlayParam* playParam = mPlayParam;
    f32 volumeRate = mVolumeRate;
    if (playParam) mSoundHandle->setVolume(0, volumeRate * playParam->mVolume);
    f32 fxSend = mFxSend;
    nw::snd::internal::BasicSound* sound = mSoundHandle->mSound;
    if (sound) sound->setFxSend(0, fxSend);
    f32 lpfFreq = mLpfFreq;
    nw::snd::internal::BasicSound* panSound = mSoundHandle->mSound;
    if (panSound) panSound->mLpfFreq = lpfFreq;
    mIsStartFromFirstBeat = false;
}

void al::BgmLinePlayer::update()
{
    bool isAttached = mSoundHandle->isAttachedSound();
    if (isAttached) {
        al::BgmPlayParam* playParam = mPlayParam;
        if (playParam) {
            if (!playParam->mIsUseHeadPhoneSwap) {
                mTrackCtrl->mIsUseHeadPhone = false;
            } else {
                al::BgmTrackCtrl* trackCtrl = mTrackCtrl;
                trackCtrl->mIsUseHeadPhone = nn::snd::getHeadphoneStatus();
            }
        }
    }
    al::BgmPlayParam* playParam2 = mPlayParam;
    mTrackCtrl->update(playParam2 ? playParam2->mIsUseWaterSwap : 0);
}

void al::BgmLinePlayer::pause(s32 fadeFrames)
{
    nw::snd::internal::BasicSound* sound = mSoundHandle->mSound;
    if (!sound) return;
    sound->pause(true, fadeFrames);
}

void al::BgmLinePlayer::resume(s32 fadeFrames)
{
    s32 tempoMode = mTempoMode;
    nw::snd::SoundHandle* soundHandle = mSoundHandle;
    if (!mIsHurryUp) {
        if (tempoMode != 2) goto LD;
    } else if (tempoMode != 0) {
        goto LD;
    }
    soundHandle->stop(0);
    mIsStopped = true;
    startCurrent(0, 0);
    return;
LD:;
    nw::snd::internal::BasicSound* sound = soundHandle->mSound;
    if (!sound) return;
    sound->pause(false, fadeFrames);
}

bool al::BgmLinePlayer::start(const sead::SafeString& label, s32 startSample)
{
    mPlayParam = mPlayParamList->find(label.cstr());
    return startCurrent(startSample, 0);
}
