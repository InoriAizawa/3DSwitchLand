void MysteryBoxData::read(sead::RamReadStream* stream)
{
    s32 b20[2];
    s32 b18[2];
    __aeabi_memclr(this, 0x60);
    mStageType = 0xFF;
    mStarNum = 0;
    mIsAssistBlockUnused = false;
    mIsEmpty = true;
    mIsReceived = false;
    mIsOpened = false;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
    stream->readMemBlock(this, 0x60);
    stream->readS8(&mStageType);
    stream->readS8(&mStarNum);
    stream->readU8((u8*)b20);
    s32 v11 = field<u8>(b20, 0x0);
    if (v11 != 0) v11 = 1;
    mIsEmpty = v11;
    stream->readU64((u64*)b18);
    ::copy<2>(&mTime, b18);
    mIsReceived = isMiiFilled(&mMii);
}
