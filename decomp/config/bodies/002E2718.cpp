sead::RomSoundArchiveImpl::~RomSoundArchiveImpl()
{
    if (isAvailable()) close();
    if (mInfoBlockBuffer) {
        deleteArray(mInfoBlockBuffer);
        mInfoBlockBuffer = NULL;
    }
    if (mStringBlockBuffer) {
        deleteArray(mStringBlockBuffer);
        mStringBlockBuffer = NULL;
    }
}
