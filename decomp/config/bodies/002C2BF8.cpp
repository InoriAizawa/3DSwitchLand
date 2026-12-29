nw::snd::internal::driver::Channel* nw::snd::internal::driver::SequenceTrack::noteOn(s32 key, s32 velocity, s32 length, bool isTie)
{
    nw::snd::internal::driver::NoteOnInfo noteOnInfo;
    s32 currentVolume;
    nw::snd::internal::driver::Channel* newChannel;
    u8 playerPriority;
    u8 priority;
    nw::snd::internal::driver::Channel* channelList = NULL;
    u8* p = &mPlayer->mMainVolume;
    nw::snd::internal::driver::Channel* channel = (nw::snd::internal::driver::Channel*)isTie;
    s32 v = 0;
    nw::snd::internal::driver::Channel* channel2 = channelList;
    s32 scaledVelocity = mVelocityRange * velocity;
    s32 v3 = (s32)((join((s32)channelList, scaledVelocity) + (s64)(s32)(s32)0x81020409 * scaledVelocity) >> 32);
    if ((u32)(s32)channel != (u32)v) {
        channelList = mChannelList;
        channel = channelList;
        v = 0;
    }
    s32 noteVelocity = (v3 >> 6) - (v3 >> 0x1F);
    if ((u32)(s32)channel != (u32)v) {
        channelList->mKey = key;
        f32 volume = (f32)noteVelocity * 0.007874016f;
        channelList->mInitVolume = volume * volume;
    }
    if (!mIsMonophonic) {
        if (channelList) goto L63;
    } else {
        channelList = mChannelList;
        if (channelList) {
            if (channelList->mEnvelope.mStatus != cEnvStatus_Release) {
                channelList->mKey = key;
                f32 volume2 = (f32)noteVelocity * 0.007874016f;
                channelList->mInitVolume = volume2 * volume2;
                channelList->mLength = length;
                goto L63;
            }
            channelList->stop();
        }
    }
    copy<5>(&noteOnInfo, (void*)&sSequenceTrackNoteOnInfo);
    copy<3>(&noteOnInfo.mPriority, (void*)data_003B0904);
    noteOnInfo.mProgramNo = mProgramNo;
    noteOnInfo.mKey = key;
    noteOnInfo.mVelocity = noteVelocity;
    noteOnInfo.mLength = !isTie ? length : -1;
    noteOnInfo.mInitPan = mInitPan;
    playerPriority = p[1];
    priority = mPriority;
    noteOnInfo.mChannelCallbackArg = this;
    noteOnInfo.mPriority = playerPriority + priority;
    newChannel = mPlayer->noteOn(mBankIndex, &noteOnInfo);
    channelList = newChannel;
    if (!channelList) return newChannel;
    if (channelList->mKeyGroup != 0) {
        nw::snd::internal::driver::Channel* channelList2 = mChannelList;
        while (channelList2) {
            if (channelList2->mKeyGroup == channelList->mKeyGroup) {
                channelList2->mEnvelope.setRelease(0x7E);
                channelList2->noteOff();
            }
            channelList2 = channelList2->mNext;
        }
    }
    channelList->mNext = mChannelList;
    mChannelList = channelList;
L63:;
    u8 attack = mAttack;
    if (attack <= 0x7F) channelList->mEnvelope.setAttack(attack);
    u8 decay = mDecay;
    if (decay <= 0x7F) channelList->mEnvelope.setDecay(decay);
    u8 sustain = mSustain;
    if (sustain <= 0x7F) channelList->mEnvelope.mSustain = sustain;
    u8 release = mRelease;
    if (release <= 0x7F) channelList->mEnvelope.setRelease(release);
    s16 envelopeHold = mEnvelopeHold;
    if (envelopeHold <= 0x7F) channelList->mEnvelope.setHold(envelopeHold);
    f32 sweepPitch = mSweepPitch;
    if (mIsPortamento) sweepPitch = (f32)(mPortamentoKey - key) + sweepPitch;
    u8 portamentoTime = mPortamentoTime;
    if (portamentoTime != 0) {
        s32 portamentoFrame = toInt((!(sweepPitch >= 0.0f) ? -sweepPitch : sweepPitch) * (f32)(portamentoTime * portamentoTime)) >> 5;
        channelList->setSweepParam(sweepPitch, portamentoFrame * 5, true);
    } else {
        channelList->setSweepParam(sweepPitch, length, false);
    }
    mPortamentoKey = key;
    bool isSilence = mIsSilence;
    u8* silenceVolume = &channelList->mSilenceVolumeFrom;
    if (isSilence) isSilence = true;
    u16 silenceCounter = field<u16>(silenceVolume, 0x4);
    u16 silenceFrame = field<u16>(silenceVolume, 0x2);
    s32 targetVolume = !isSilence ? 0xFF : 0;
    if (silenceCounter >= silenceFrame) {
        currentVolume = silenceVolume[1];
    } else {
        u8 originVolume = *silenceVolume;
        currentVolume = (u8)((silenceVolume[1] - originVolume) * silenceCounter / silenceFrame + originVolume);
    }
    *silenceVolume = currentVolume;
    silenceVolume[1] = targetVolume;
    field<u16>(silenceVolume, 0x2) = 0;
    field<u16>(silenceVolume, 0x4) = (s32)channel2;
    channelList->mIsReleasePriorityFix = mPlayer->mIsReleasePriorityFix;
    channelList->mPanMode = mPlayer->mPanMode;
    channelList->mPanCurve = mPlayer->mPanCurve;
    channelList->mVoice->setFrontBypass(mIsFrontBypass);
    newChannel = channelList;
    return newChannel;
}
