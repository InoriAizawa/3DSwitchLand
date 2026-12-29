bool PhotoFileProperty::readMpo(void* data, u32 dataSize, s64 fileSize)
{
    PhotoMpoReader reader(data, dataSize);
    mIsValid = false;
    mHasThumbnail = reader.readHeader(true);
    if (mHasThumbnail) {
        if (reader.mShrinkShift > reader.mThumbnailMaxShrinkShift) return false;
        if (reader.mThumbnailMinWidth > reader.getWidth() || reader.getWidth() > reader.mThumbnailMaxWidth) return false;
        if (reader.mThumbnailMinHeight > reader.getHeight() || reader.getHeight() > reader.mThumbnailMaxHeight) return false;
    } else if (fileSize > 0x64000) {
        return false;
    }

    if (!reader.readHeader(false) || reader.mShrinkShift > reader.mMaxShrinkShift) return false;
    if (reader.mMinWidth > reader.getWidth() || reader.getWidth() > reader.mMaxWidth) return false;
    if (reader.mMinHeight > reader.getHeight() || reader.getHeight() > reader.mMaxHeight) return false;
    if (!mHasThumbnail) {
        s32 width = reader.getOriginalWidth();
        s32 height = reader.getOriginalHeight();
        if (width < 160 || width > 1024 || height < 120 || height > 768) return false;
    }

    nn::fnd::DateTime dateTime;
    if (((PhotoJpegReader*)&reader)->getDateTime(&dateTime)) {
        mTakenTime.setByDateTime(&dateTime);
    } else {
        PhotoTime::getMin(&mTakenTime);
    }
    mFileSize = fileSize;
    mIsValid = true;
    return true;
}
