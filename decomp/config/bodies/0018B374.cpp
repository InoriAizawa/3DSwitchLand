al::SceneAudio::SceneAudio()
    : mListenerUpdater(NULL), mStageSe(NULL), mSoundModifier(NULL), mBgmDirector(NULL)
{
    mBgmDirector = new al::BgmDirector(rp::isMuteBgm());
}
