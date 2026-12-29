void nn::snd::VoiceImpl::sendSyncCount()
{
    if ((mDirtyFlags & 0x8000) != 0) {
        sDspInterface.setVoiceSyncCount((u8)mId, mSyncCount);
        mDirtyFlags &= ~0x8000;
    }
}
