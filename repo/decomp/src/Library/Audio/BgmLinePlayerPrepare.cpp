#include "Library/Audio/BgmBeatCounter.hpp"
#include "Library/Audio/BgmBeatCounterUpdate.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLinePlayer.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nw/BasicSound.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundHandle.hpp"
#include "Library/Nw/SoundStartable.hpp"
#include "Library/Nw/StreamSound.hpp"
#include "Library/Nw/StreamSoundHandle.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::BgmLinePlayer::prepare(const sead::SafeString& label)
{
    al::BgmPlayParam* playParam = mPlayParamList->find(label.cstr());
    mPlayParam = playParam;
    mIsStopped = false;
    const char* soundLabel;
    if (mTempoMode == 2) {
        soundLabel = playParam->mLabelHurry;
        mIsHurryUp = true;
    } else {
        soundLabel = playParam->mLabel;
        mIsHurryUp = false;
    }
    sead::AudioPlayer* audioPlayer = al::getAudioPlayer();
    nw::snd::SoundArchivePlayer* archivePlayer = audioPlayer;
    if ((u8)nw::snd::prepareSoundByLabel(archivePlayer, mSoundHandle, soundLabel, NULL) != 0) return false;
    mIsPrepared = true;
    return true;
}

void al::BgmLinePlayer::setInWater(bool isInWater)
{
    mIsInWater = isInWater;
    mTrackCtrl->mIsInWater = isInWater;
}

// 0 is the normal tempo, 2 the one for hurrying up.
void al::BgmLine::setTempoMode(s32 mode)
{
    al::BgmLinePlayer* player = mPlayer;
    s32 tempoMode = player->mTempoMode;
    player->mTempoMode = mode;
    if (player->mSoundHandle->isAttachedSound() && tempoMode == 2 && player->mTempoMode == 0) {
        nw::snd::internal::BasicSound* sound = player->mSoundHandle->mSound;
        if (!sound || !sound->isPause()) player->restartInTempo();
    }
}

void al::BgmLinePlayer::updateBeat()
{
    s32 streamSoundHandle[1];
    if (mSoundHandle->isAttachedSound()) {
        new (streamSoundHandle) nw::snd::StreamSoundHandle(mSoundHandle);
        nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamSoundHandle, 0x0);
        if (streamSound) {
            s32 playSamplePosition = streamSound->getPlaySamplePosition();
            mBeatCounter->update(playSamplePosition);
        }
        ((nw::snd::StreamSoundHandle*)streamSoundHandle)->detachSound();
    }
}
