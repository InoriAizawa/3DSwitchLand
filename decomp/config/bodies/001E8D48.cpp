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
