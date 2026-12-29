enum MpfTag
{
    // of the first picture only
    cMpfTag_IndexVersion,
    cMpfTag_NumberOfImages,
    cMpfTag_MpEntry,
    cMpfTag_ImageUidList,
    cMpfTag_TotalFrames,
    cMpfTag_IndexNum,
    // of each picture
    cMpfTag_AttributeVersion = cMpfTag_IndexNum,
    cMpfTag_IndividualImageNum,
    cMpfTag_PanOrientation,
    cMpfTag_PanOverlapH,
    cMpfTag_PanOverlapV,
    cMpfTag_BaseViewpointNum,
    cMpfTag_ConvergenceAngle,
    cMpfTag_BaselineLength,
    cMpfTag_VerticalDivergence,
    cMpfTag_AxisDistanceX,
    cMpfTag_AxisDistanceY,
    cMpfTag_AxisDistanceZ,
    cMpfTag_YawAngle,
    cMpfTag_PitchAngle,
    cMpfTag_RollAngle,
    cMpfTag_Num,
};

enum { cMpEntrySize = 16, cImageUidSize = 33 };
enum { cMarker = 0xFF, cMarker_App2 = 0xE2, cMarkerSize = 2 };
// What stands before the tags: "MPF" and where they start.
enum { cSegmentLengthSize = 2, cMpfNameSize = 4, cMpfHeadSize = 12 };
enum { cSegmentSizeMax = 0xFFFF };

static bool failMpf(nn::jpeg::ExifJpegEncoder* encoder, JpegError error)
{
    if (encoder->mError == cJpegError_None) encoder->mError = error;
    return false;
}

static void setMpfTag(nn::jpeg::EncodedTag* tag, ExifTagId id, ExifType type, const void* data, u32 size)
{
    tag->mTag = id;
    tag->mType = type;
    tag->mData = (void*)data;
    tag->mSize = size;
}

// A tag without a size isn't written.
static void dropMpfTags(nn::jpeg::EncodedTag* tags, s32 first, s32 last)
{
    for (s32 i = first; i <= last; i++) tags[i].mSize = 0;
}

static void setMpIndexTags(nn::jpeg::ExifJpegEncoder* encoder)
{
    nn::jpeg::EncodedTag* tags = encoder->mMpfTags;
    setMpfTag(&tags[cMpfTag_MpEntry], cExifTagId_MpEntry, cExifType_Undefined, encoder->mMpEntries, encoder->mPictureNum * cMpEntrySize);
    if (encoder->mHasImageUids) setMpfTag(&tags[cMpfTag_ImageUidList], cExifTagId_ImageUidList, cExifType_Undefined, encoder->mImageUids, encoder->mPictureNum * cImageUidSize);
    if (encoder->mHasTotalFrameNum) setMpfTag(&tags[cMpfTag_TotalFrames], cExifTagId_TotalFrames, cExifType_Long, &encoder->mTotalFrameNum, sizeof(encoder->mTotalFrameNum));
}

static void setMpAttributeTags(nn::jpeg::ExifJpegEncoder* encoder, nn::jpeg::EncodeParam* param)
{
    nn::jpeg::EncodedTag* tags = encoder->mMpfTags;
    if (param->mHasPanOrientation) setMpfTag(&tags[cMpfTag_PanOrientation], cExifTagId_PanOrientation, cExifType_Long, &param->mPanOrientation, sizeof(param->mPanOrientation));
    if (param->mHasPanOverlapH) setMpfTag(&tags[cMpfTag_PanOverlapH], cExifTagId_PanOverlapH, cExifType_Rational, &param->mPanOverlapH, sizeof(param->mPanOverlapH));
    if (param->mHasPanOverlapV) setMpfTag(&tags[cMpfTag_PanOverlapV], cExifTagId_PanOverlapV, cExifType_Rational, &param->mPanOverlapV, sizeof(param->mPanOverlapV));
    setMpfTag(&tags[cMpfTag_BaseViewpointNum], cExifTagId_BaseViewpointNum, cExifType_Long, &encoder->mBaseViewpointNum, sizeof(encoder->mBaseViewpointNum));

    // All bits set: not known.
    if (!param->mHasConvergenceAngle) param->mConvergenceAngle.mNumerator = param->mConvergenceAngle.mDenominator = -1;
    setMpfTag(&tags[cMpfTag_ConvergenceAngle], cExifTagId_ConvergenceAngle, cExifType_SRational, &param->mConvergenceAngle, sizeof(param->mConvergenceAngle));
    if (!param->mHasBaselineLength) param->mBaselineLength.mNumerator = param->mBaselineLength.mDenominator = -1;
    setMpfTag(&tags[cMpfTag_BaselineLength], cExifTagId_BaselineLength, cExifType_Rational, &param->mBaselineLength, sizeof(param->mBaselineLength));

    if (param->mHasVerticalDivergence) setMpfTag(&tags[cMpfTag_VerticalDivergence], cExifTagId_VerticalDivergence, cExifType_SRational, &param->mVerticalDivergence, sizeof(param->mVerticalDivergence));
    if (param->mHasAxisDistanceX) setMpfTag(&tags[cMpfTag_AxisDistanceX], cExifTagId_AxisDistanceX, cExifType_SRational, &param->mAxisDistanceX, sizeof(param->mAxisDistanceX));
    if (param->mHasAxisDistanceY) setMpfTag(&tags[cMpfTag_AxisDistanceY], cExifTagId_AxisDistanceY, cExifType_SRational, &param->mAxisDistanceY, sizeof(param->mAxisDistanceY));
    if (param->mHasAxisDistanceZ) setMpfTag(&tags[cMpfTag_AxisDistanceZ], cExifTagId_AxisDistanceZ, cExifType_SRational, &param->mAxisDistanceZ, sizeof(param->mAxisDistanceZ));
    if (param->mHasYawAngle) setMpfTag(&tags[cMpfTag_YawAngle], cExifTagId_YawAngle, cExifType_SRational, &param->mYawAngle, sizeof(param->mYawAngle));
    if (param->mHasPitchAngle) setMpfTag(&tags[cMpfTag_PitchAngle], cExifTagId_PitchAngle, cExifType_SRational, &param->mPitchAngle, sizeof(param->mPitchAngle));
    if (param->mHasRollAngle) setMpfTag(&tags[cMpfTag_RollAngle], cExifTagId_RollAngle, cExifType_SRational, &param->mRollAngle, sizeof(param->mRollAngle));
}

// One picture of the file stands for all of them: the first one that is said to, or else the first one.
static void chooseRepresentative(nn::jpeg::ExifJpegEncoder* encoder, nn::jpeg::EncodeParam* param)
{
    if (encoder->mHasRepresentative) {
        encoder->mIsRepresentative = false;
        return;
    }
    if (!param->mHasRepresentativeFlag) {
        param->mHasRepresentativeFlag = true;
        param->mIsRepresentative = true;
    }
    encoder->mIsRepresentative = param->mIsRepresentative;
    if (encoder->mIsRepresentative) encoder->mHasRepresentative = true;
}

// The part of a picture's head that says how the pictures of a file belong together (Multi-Picture Format).
bool nn::jpeg::ExifJpegEncoder::writeMpf(nn::jpeg::EncodeParam* param)
{
    u8* segment = &mOutput[mSize];
    const bool isFirst = mWrittenPictureNum == 0;
    if (isFirst) {
        mMpfTags[cMpfTag_AttributeVersion].mSize = 0;
        if (param->mHasBaseViewpointNum) mBaseViewpointNum = param->mBaseViewpointNum;
        setMpIndexTags(this);
    } else {
        setMpfTag(&mMpfTags[cMpfTag_AttributeVersion], cExifTagId_MpfVersion, cExifType_Undefined, sMpfVersion, sizeof(sMpfVersion));
    }

    if (param->mHasIndividualImageNum) mIndividualImageNum = param->mIndividualImageNum;
    setMpfTag(&mMpfTags[cMpfTag_IndividualImageNum], cExifTagId_IndividualImageNum, cExifType_Long, &mIndividualImageNum, sizeof(mIndividualImageNum));
    const bool isLargeThumbnail = mMpType == cJpegMpType_LargeThumbnailVga || mMpType == cJpegMpType_LargeThumbnailFullHd;
    if (!isLargeThumbnail && mIndividualImageNum != 0) mTotalFrameNum++;

    setMpAttributeTags(this, param);
    chooseRepresentative(this, param);
    mIsDependentParent = param->mIsDependentParent;
    mIsDependentChild = param->mIsDependentChild;
    mDependentImage1 = param->mDependentImage1;
    mDependentImage2 = param->mDependentImage2;

    switch (mMpType) {
    case cJpegMpType_Undefined:
        dropMpfTags(mMpfTags, cMpfTag_PanOrientation, cMpfTag_RollAngle);
        break;
    case cJpegMpType_LargeThumbnailVga:
    case cJpegMpType_LargeThumbnailFullHd:
        return true;
    case cJpegMpType_Panorama:
        dropMpfTags(mMpfTags, cMpfTag_BaseViewpointNum, cMpfTag_RollAngle);
        break;
    case cJpegMpType_Disparity:
        dropMpfTags(mMpfTags, cMpfTag_PanOrientation, cMpfTag_PanOverlapV);
        dropMpfTags(mMpfTags, cMpfTag_AxisDistanceX, cMpfTag_RollAngle);
        break;
    case cJpegMpType_MultiAngle:
        dropMpfTags(mMpfTags, cMpfTag_PanOrientation, cMpfTag_PanOverlapV);
        dropMpfTags(mMpfTags, cMpfTag_ConvergenceAngle, cMpfTag_VerticalDivergence);
        break;
    case cJpegMpType_BaselinePrimary:
        dropMpfTags(mMpfTags, cMpfTag_AttributeVersion, cMpfTag_RollAngle);
        break;
    default:
        return failMpf(this, cJpegError_InvalidMpType);
    }

    u32 segmentSize = cSegmentLengthSize + cMpfHeadSize;
    if (isFirst) {
        segmentSize += nn::jpeg::layOutIfds(mMpfTags, mMpIndexIfds, sMpIndexIfdEnds, 2, 0, cMpfTag_Num);
        if (!mIsBaselinePrimary) mMpIndexIfds[0].mNextOffset = mMpIndexIfds[1].mOffset + 8;
    } else {
        segmentSize += nn::jpeg::layOutIfds(mMpfTags, &mMpAttributeIfd, sMpAttributeIfdEnds, 1, cMpfTag_IndexNum, cMpfTag_Num);
    }
    if (segmentSize > cSegmentSizeMax || segmentSize == 0) return failMpf(this, cJpegError_MpfTooLarge);
    const u32 writtenSize = cMarkerSize + segmentSize;
    if (mSize + writtenSize >= mOutputSize) return failMpf(this, cJpegError_OutputFull);
    mSize += writtenSize;

    segment[0] = cMarker;
    segment[1] = cMarker_App2;
    segment[2] = segmentSize >> 8;
    segment[3] = segmentSize;
    if (isFirst) {
        mMpIndexSize = segmentSize;
        mMpIndexSegment = segment;
    }
    u8* head = &segment[cMarkerSize + cSegmentLengthSize];
    memcpy(head, mIsMpfLittleEndian ? sMpfSegmentHeadLittleEndian : sMpfSegmentHeadBigEndian, cMpfHeadSize);
    u8* end = head + cMpfHeadSize;
    if (isFirst) {
        end += nn::jpeg::writeIfds(end, &head[cMpfNameSize], mIsMpfLittleEndian, mMpfTags, mMpIndexIfds, sMpIndexIfdEnds, 0, cMpfTag_Num, this);
    } else {
        end += nn::jpeg::writeIfds(end, &head[cMpfNameSize], mIsMpfLittleEndian, mMpfTags, &mMpAttributeIfd, sMpAttributeIfdEnds, cMpfTag_IndexNum, cMpfTag_Num, this);
    }
    if ((u32)(end - segment) != writtenSize) return failMpf(this, cJpegError_Internal);
    return true;
}
