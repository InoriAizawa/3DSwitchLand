al::AudioKeeper::AudioKeeper(const sead::SafeString& name, s32 maxSeNum)
    : mIsValid(false), mActionHolder(NULL), mEmitterHolder(NULL), mSeList(NULL),
      mName(sead::HeapSafeString::allocBuffer(name.calcLength() + 1), name.calcLength() + 1)
{
    *(s32*)&mName = (s32)data_003DA190;
    mName.copy(name);
    unk2C = 0;
    mJointMtxFinder = NULL;
    mMapSoundCode = NULL;
    unk38 = 0;
    mVolumeControl = NULL;
    mSeList = new al::SeList(al::getSoundDirector(), maxSeNum);
    mVolumeControl = new al::SoundVolumeControl(1);
    al::splitStringAtColon(&mUserName, &mActionGroupName, mName);
}
