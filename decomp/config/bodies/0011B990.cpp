PhotoWriter::PhotoWriter()
{
    s32 isFailed;
    field<s32>(this, 0x0) = (s32)data_003C4880; // al::ISceneObj's table: it has none of its own
    mThread = NULL;
    mState = cPhotoWriteState_None;
    mPhotoIndex = -1;
    mPhotoNum = 0;
    mPhotos = NULL;
    mIsErrorShown = false;
    mIsSleepDisabled = false;
    mWorkBuffer = (u8*)operator new[](0x200000);
    void* event = operator new(4);
    if (event) field<s32>(event, 0x0) = 0;
    mSdCardEvent = (s32*)event;
    do {
        s32 v3 = ldrex((s32)event);
        isFailed = strex(-1, (s32)event);
    } while (isFailed != 0);
    setSdCardNotificationEvent(mSdCardEvent);
}
