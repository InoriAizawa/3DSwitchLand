#include "Library/Nn/JpegExif.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/EncodedTag.hpp"
#include "Library/Nn/ExifTagId.hpp"
#include "Library/Nn/ExifType.hpp"
#include "Library/Nn/GpsInfo.hpp"
#include "Library/Nn/GpsTagSource.hpp"
#include "Library/Nn/JpegDecodeMcuRgb888.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/JpegEncoderMcu.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegMpType.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

extern u8 sTiffHeaderBigEndian[4];
extern nn::jpeg::KnownTag sKnownMpIndexTags[5];
extern nn::jpeg::KnownTag sKnownMpAttributeTags[15];
extern u8 sMpAttributeIfdEnds[2];
extern u8 sExifIfdEnds[6];
extern u8 sEmptyDsiSignature[28];
extern u8 sExifSegmentHeadLittleEndian[20];
extern u8 sExifSegmentHeadBigEndian[20];
extern nn::jpeg::GpsTagSource sGpsTagSources[31];
extern u8 sMpfSegmentHeadLittleEndian[12];
extern u8 sMpfSegmentHeadBigEndian[12];

bool nn::jpeg::ExifJpegEncoder::writeExif()
{
    s32 error;
    s32 segmentSize;
    s32 writtenSize;
    u8* segment = &mOutput[mSize];
    if (!mHasThumbnail) {
        segmentSize = nn::jpeg::layOutIfds(&mExifTags[0], &mExifIfds[0], &sExifIfdEnds[0], 6, 0, 0x3F) + 16;
        if (segmentSize == 16) {
            writtenSize = 2;
            if ((s32)mSize + 2 >= mOutputSize) goto L7D;
            *segment = 0xFF;
            segment[1] = 0xD8;
            goto L73;
        }
    } else {
        s32 thumbnailPosition = mThumbnailPosition;
        s32 thumbnailSize = mThumbnailSize;
        mThumbnailOffset = thumbnailPosition - 8;
        segmentSize = thumbnailPosition + thumbnailSize;
        mExifIfds[0].mNextOffset = mExifIfds[5].mOffset + 8;
    }
    mExifTags[15].mSize = mExifIfds[2].mSize;
    mExifIfdOffset = mExifIfds[1].mOffset + 8;
    mInteroperabilityIfdOffset = mExifIfds[3].mOffset + 8;
    mGpsIfdOffset = mExifIfds[4].mOffset + 8;
    mExifWidth = mWidth;
    mExifHeight = mHeight;
    if ((u32)segmentSize >= 0x10000) {
        if (mError != cJpegError_None) return false;
        mError = (JpegError)252;
        return false;
    }
    writtenSize = segmentSize + 4;
    if (mSize + writtenSize < mOutputSize) {
        memcpy(segment, !mIsExifLittleEndian ? (void*)sExifSegmentHeadBigEndian : (void*)sExifSegmentHeadLittleEndian, 0x14);
        u8* end = &segment[nn::jpeg::writeIfds(&segment[20], &segment[12], mIsExifLittleEndian, &mExifTags[0], &mExifIfds[0], &sExifIfdEnds[0], 0, !mHasThumbnail ? 0x3F : 0x45, this) + 20];
        if (mHasThumbnail) end = &end[mThumbnailSize];
        if ((u32)(s32)&end[(s32)segment * -1] == (u32)writtenSize) {
            segment[4] = (u16)segmentSize >> 8;
            segment[5] = (u16)segmentSize;
            goto L73;
        }
        if (mError != cJpegError_None) return false;
        error = -0x7F;
        goto L81;
    }
L7D:;
    if (mError != cJpegError_None) return false;
    error = -9;
    goto L81;
L73:;
    mSize = (s32)&segment[writtenSize + (s32)mOutput * -1];
    return true;
L81:;
    mError = (JpegError)error;
    return false;
}

s32 nn::jpeg::copyDateTime(const char* dateTime, nn::jpeg::JpegDecoder* decoder, s32 a2, s32 a3)
{
    if (!decoder->mHasExif || !decoder->mExifTags[2].mIsFound || (s32)decoder->mExifTags[2].mSize != 0x14) return 0;
    memcpy((void*)dateTime, decoder->mExifTags[2].mData, 0x14);
    ((char*)dateTime)[19] = 0;
    return 0x14;
}

// The first picture of a file has an index of all pictures; the others only have attributes of their own.
bool nn::jpeg::JpegDecoder::readMpf(s32 size)
{
    nn::jpeg::DecodedTag decodedTag2;
    nn::jpeg::DecodedTag decodedTag;
    u8* attributeIfd;
    s32 ifdOffset;
    u32 position = mPosition;
    s32 isLittleEndian = 0;
    u8* segment = &mData[position];
    if (position + size <= mDataSize) {
        __aeabi_memclr((void*)mMpfTags, 0xB4);
        __aeabi_memclr((void*)mMpInfo, 0x78);
        if (&segment[6] < &segment[size] && memcmp(&segment[2], (void*)"MPF", 4) == 0) {
            if (mHasMpIndex || mHasMpAttributes) goto L1D5;
            if (!mMpfSegment) mMpfSegment = &mData[mPosition - 2];
            if (&segment[14] >= &segment[size]) goto L1D5;
            s32 v6 = memcmp(&segment[6], (void*)"II*", 4);
            if (v6 != 0) {
                s32 v8 = memcmp(&segment[6], (void*)sTiffHeaderBigEndian, 4);
                if (v8 != 0) goto L1D5;
                ifdOffset = segment[13] | rev(field<s32>(segment, 0xA)) & ~0xFF;
            } else {
                isLittleEndian = 1;
                ifdOffset = field<s32>(segment, 0xA) & 0xFFFFFF | segment[13] << 0x18;
            }
            if ((u32)(ifdOffset - 8) >= 0xFFF8) goto L1D5;
            u8* indexIfd = &segment[ifdOffset + 6];
            u8* p3 = &indexIfd[2];
            if (p3 >= &segment[size]) goto L1D5;
            s32 v11 = isLittleEndian;
            if (v11 == 0) p3 = (u8*)field<u16>(indexIfd, 0x0);
            u8* entry = &indexIfd[2];
            s32 entryNum = v11 != 0 ? field<u16>(indexIfd, 0x0) : rev16((s32)p3);
            if (&entry[entryNum * 12 + 4] > &segment[size]) goto L1D5;
            if (entryNum != 0) {
                do {
                    bool v13 = nn::jpeg::readIfdEntry(&decodedTag, (nn::jpeg::IfdEntry*)entry, &segment[6], &segment[size], isLittleEndian);
                    if (!v13 || !nn::jpeg::keepTag(&mMpfTags[0], &decodedTag, &sKnownMpIndexTags[0], 5)) goto L1D5;
                    entryNum--;
                    entry = &entry[12];
                } while (entryNum != 0);
            }
            bool isFound = mMpfTags[1].mIsFound;
            if (!isFound && !mMpfTags[2].mIsFound && !mMpfTags[3].mIsFound && !mMpfTags[4].mIsFound) {
                attributeIfd = indexIfd;
            } else {
                if (!mMpfTags[0].mIsFound || (s32)mMpfTags[0].mSize != 4 || !isFound || !mMpfTags[2].mIsFound) goto L1D5;
                mHasMpIndex = true;
                if (field<u8>(this, 0x31) == 0) {
                    u8* data8 = mData;
                    field<s32>(this, 0x22F8) = (s32)data8;
                    field<s32>(this, 0x22FC) = mDataSize;
                    field<s32>(this, 0x2314) = (s32)&segment[(s32)data8 * -1 + 6];
                    field<s32>(this, 0x2310) = (s32)&indexIfd[(s32)data8 * -1];
                    mMpInfo[32] = isLittleEndian;
                    mMpInfo[33] = 1;
                    u8* data9 = mMpfTags[0].mData;
                    mMpInfo[36] = *data9;
                    mMpInfo[37] = data9[1];
                    mMpInfo[38] = data9[2];
                    mMpInfo[39] = data9[3];
                    mMpInfo[34] = 1;
                    u8* data10 = mMpfTags[1].mData;
                    s32 v41 = field<s32>(data10, 0x0);
                    field<s32>(this, 0x2320) = isLittleEndian != 0 ? v41 & 0xFFFFFF | data10[3] << 0x18 : data10[3] | rev(v41) & ~0xFF;
                    field<s32>(this, 0x2308) = (s32)&mMpfTags[2].mData[(s32)data8 * -1];
                    field<s32>(this, 0x2300) = mMpfTags[2].mSize;
                    if (mMpfTags[3].mIsFound) {
                        field<s32>(this, 0x230C) = (s32)&mMpfTags[3].mData[(s32)data8 * -1];
                        field<s32>(this, 0x2304) = mMpfTags[3].mSize;
                    }
                    if (!mMpfTags[4].mIsFound) return true;
                    mMpInfo[35] = 1;
                    u8* data11 = mMpfTags[4].mData;
                    s32 v42 = field<s32>(data11, 0x0);
                    field<s32>(this, 0x2324) = isLittleEndian != 0 ? v42 & 0xFFFFFF | data11[3] << 0x18 : data11[3] | rev(v42) & ~0xFF;
                    return true;
                }
                s32 v15 = field<s32>(entry, 0x0);
                s32 nextIfdOffset = isLittleEndian != 0 ? v15 & 0xFFFFFF | entry[3] << 0x18 : rev(v15) & ~0xFF | entry[3];
                if (nextIfdOffset == 0) return true;
                attributeIfd = &segment[nextIfdOffset + 6];
            }
            __aeabi_memclr((void*)mMpfTags, 0xB4);
            __aeabi_memclr((void*)mMpInfo, 0x78);
            u8* p6 = &attributeIfd[2];
            if (p6 >= &segment[size]) goto L1D5;
            s32 v21 = isLittleEndian;
            if (v21 == 0) {
                p6 = (u8*)field<u16>(attributeIfd, 0x0);
            } else {
                entry = (u8*)field<u16>(attributeIfd, 0x0);
            }
            u8* attributeEntry = &attributeIfd[2];
            if (v21 == 0) entry = (u8*)rev16((s32)p6);
            if (&attributeEntry[(s32)entry * 12 + 4] > &segment[size]) goto L1D5;
            if (entry) {
                do {
                    bool v22 = nn::jpeg::readIfdEntry(&decodedTag2, (nn::jpeg::IfdEntry*)attributeEntry, &segment[6], &segment[size], isLittleEndian);
                    if (!v22 || !nn::jpeg::keepTag(&mMpfTags[0], &decodedTag2, &sKnownMpAttributeTags[0], 0xF)) goto L1D5;
                    entry = &entry[-1];
                    attributeEntry = &attributeEntry[12];
                } while ((u32)(s32)&entry[1] != (u32)1);
            }
            mHasMpAttributes = true;
            if (mMpfTags[0].mIsFound && (s32)mMpfTags[0].mSize == 4) {
                mMpInfo[0] = 1;
                u8* data = mMpfTags[0].mData;
                mMpInfo[16] = *data;
                mMpInfo[17] = data[1];
                mMpInfo[18] = data[2];
                mMpInfo[19] = data[3];
            }
            if (mMpfTags[1].mIsFound) {
                mMpInfo[1] = 1;
                u8* data2 = mMpfTags[1].mData;
                s32 v24 = field<s32>(data2, 0x0);
                field<s32>(this, 0x230C) = isLittleEndian != 0 ? v24 & 0xFFFFFF | data2[3] << 0x18 : data2[3] | rev(v24) & ~0xFF;
            }
            if (mMpfTags[2].mIsFound) {
                mMpInfo[2] = 1;
                u8* data3 = mMpfTags[2].mData;
                s32 v25 = field<s32>(data3, 0x0);
                field<s32>(this, 0x2310) = isLittleEndian != 0 ? v25 & 0xFFFFFF | data3[3] << 0x18 : data3[3] | rev(v25) & ~0xFF;
            }
            if (mMpfTags[3].mIsFound) {
                mMpInfo[3] = 1;
                u8* data4 = mMpfTags[3].mData;
                s32 v26 = field<s32>(data4, 0x0);
                field<s32>(this, 0x2314) = isLittleEndian != 0 ? v26 & 0xFFFFFF | data4[3] << 0x18 : rev(v26) & ~0xFF | data4[3];
                s32 v27 = field<s32>(data4, 0x4);
                field<s32>(this, 0x2318) = isLittleEndian != 0 ? v27 & 0xFFFFFF | data4[7] << 0x18 : data4[7] | rev(v27) & ~0xFF;
            }
            if (mMpfTags[4].mIsFound) {
                mMpInfo[4] = 1;
                u8* data5 = mMpfTags[4].mData;
                s32 v28 = field<s32>(data5, 0x0);
                field<s32>(this, 0x231C) = isLittleEndian != 0 ? v28 & 0xFFFFFF | data5[3] << 0x18 : rev(v28) & ~0xFF | data5[3];
                s32 v29 = field<s32>(data5, 0x4);
                field<s32>(this, 0x2320) = isLittleEndian != 0 ? v29 & 0xFFFFFF | data5[7] << 0x18 : data5[7] | rev(v29) & ~0xFF;
            }
            if (mMpfTags[5].mIsFound) {
                mMpInfo[5] = 1;
                u8* data6 = mMpfTags[5].mData;
                s32 v30 = field<s32>(data6, 0x0);
                field<s32>(this, 0x2324) = isLittleEndian != 0 ? v30 & 0xFFFFFF | data6[3] << 0x18 : data6[3] | rev(v30) & ~0xFF;
            }
            if (mMpfTags[6].mIsFound) {
                mMpInfo[6] = 1;
                nn::jpeg::readRational((nn::jpeg::Rational*)&mMpInfo[48], (nn::jpeg::Rational*)mMpfTags[6].mData, isLittleEndian);
            }
            if (mMpfTags[7].mIsFound) {
                mMpInfo[7] = 1;
                u8* data7 = mMpfTags[7].mData;
                s32 v32 = field<s32>(data7, 0x0);
                field<s32>(this, 0x2330) = isLittleEndian != 0 ? v32 & 0xFFFFFF | data7[3] << 0x18 : rev(v32) & ~0xFF | data7[3];
                s32 v33 = field<s32>(data7, 0x4);
                field<s32>(this, 0x2334) = isLittleEndian != 0 ? v33 & 0xFFFFFF | data7[7] << 0x18 : data7[7] | rev(v33) & ~0xFF;
            }
            if (mMpfTags[8].mIsFound) {
                mMpInfo[8] = 1;
                nn::jpeg::readRational((nn::jpeg::Rational*)&mMpInfo[64], (nn::jpeg::Rational*)mMpfTags[8].mData, isLittleEndian);
            }
            if (mMpfTags[9].mIsFound) {
                mMpInfo[9] = 1;
                nn::jpeg::readRational((nn::jpeg::Rational*)&mMpInfo[72], (nn::jpeg::Rational*)mMpfTags[9].mData, isLittleEndian);
            }
            if (mMpfTags[10].mIsFound) {
                mMpInfo[10] = 1;
                nn::jpeg::readRational((nn::jpeg::Rational*)&mMpInfo[80], (nn::jpeg::Rational*)mMpfTags[10].mData, isLittleEndian);
            }
            if (mMpfTags[11].mIsFound) {
                mMpInfo[11] = 1;
                nn::jpeg::readRational((nn::jpeg::Rational*)&mMpInfo[88], (nn::jpeg::Rational*)mMpfTags[11].mData, isLittleEndian);
            }
            if (mMpfTags[12].mIsFound) {
                mMpInfo[12] = 1;
                nn::jpeg::readRational((nn::jpeg::Rational*)&mMpInfo[96], (nn::jpeg::Rational*)mMpfTags[12].mData, isLittleEndian);
            }
            if (mMpfTags[13].mIsFound) {
                mMpInfo[13] = 1;
                nn::jpeg::readRational((nn::jpeg::Rational*)&mMpInfo[104], (nn::jpeg::Rational*)mMpfTags[13].mData, isLittleEndian);
            }
            if (mMpfTags[14].mIsFound) {
                mMpInfo[14] = 1;
                nn::jpeg::readRational((nn::jpeg::Rational*)&mMpInfo[112], (nn::jpeg::Rational*)mMpfTags[14].mData, isLittleEndian);
            }
        }
        return true;
    }
L1D5:;
    if (mError == cJpegError_None) mError = (JpegError)224;
    return false;
}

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

// With an MPO picture that is only a large preview, all tags are left out that it doesn't need.
void nn::jpeg::ExifJpegEncoder::setExifTags(nn::jpeg::EncodeParam* param, bool hasThumbnail)
{
    s32 hasMakerNote = 0;
    s32 needsExifIfd = hasMakerNote;
    if (!hasThumbnail && (s32)(param->mFlags & (s32)0x80000000) != 0) {
        __aeabi_memclr((void*)mExifTags, 0x33C);
        return;
    }
    if (!param->mHasDateTime) {
        nn::jpeg::writeDateTime(&param->mDateTime[0]);
        param->mHasDateTime = true;
    }
    mExifTags[7].mTag = cExifTagId_DateTime;
    mExifTags[7].mType = cExifType_Ascii;
    mExifTags[7].mData = (void*)param->mDateTime;
    mExifTags[7].mSize = 0x14;
    mExifTags[12].mTag = cExifTagId_DateTimeOriginal;
    mExifTags[12].mType = cExifType_Ascii;
    mExifTags[12].mData = (void*)param->mDateTime;
    mExifTags[12].mSize = 0x14;
    mExifTags[13].mTag = (ExifTagId)((0x14 >> 4) + 0x9003);
    mExifTags[13].mType = cExifType_Ascii;
    mExifTags[13].mData = (void*)param->mDateTime;
    mExifTags[13].mSize = 0x14;
    if (!param->mDsiData) {
        const char* software = param->mSoftware;
        if (software) {
            u32 softwareLength = strlen(software);
            u32 v9 = softwareLength;
            s32 v10 = 0;
            if ((s32)v9 != v10) {
                v9 = softwareLength;
                v10 = 0x10000;
            }
            if (v9 < (u32)v10) {
                const char* software2 = param->mSoftware;
                mExifTags[6].mTag = cExifTagId_Software;
                mExifTags[6].mType = cExifType_Ascii;
                mExifTags[6].mSize = (s32)softwareLength + 1;
                mExifTags[6].mData = (void*)software2;
            }
        }
    } else {
        mExifTags[1].mTag = cExifTagId_Model;
        mExifTags[1].mType = cExifType_Ascii;
        mExifTags[1].mSize = 0xB;
        hasMakerNote = 1;
        mExifTags[1].mData = (void*)"NintendoDS";
        mExifTags[6].mTag = cExifTagId_Software;
        mExifTags[6].mType = cExifType_Ascii;
        mExifTags[6].mSize = 5;
        mExifTags[6].mData = (void*)"JANH";
        mExifTags[22].mTag = cExifTagId_DsiSignature;
        mExifTags[22].mType = cExifType_Undefined;
        mExifTags[22].mSize = 0x1C;
        mExifTags[22].mData = (void*)sEmptyDsiSignature;
        void* dsiData = param->mDsiData;
        mExifTags[23].mTag = (ExifTagId)(hasMakerNote | hasMakerNote << 0xC);
        mExifTags[23].mType = cExifType_Undefined;
        mExifTags[23].mData = dsiData;
        mExifTags[23].mSize = 8;
    }
    for (s32 i = 0; (u32)i < 4; i++) {
        s32 userDataEntry = (s32)((u8*)param + i * 8);
        s32 userDataSize = field<s32>(userDataEntry, 0x1C);
        if (userDataSize != 0) {
            s32 userData = field<s32>(userDataEntry, 0x18);
            nn::jpeg::EncodedTag* encodedTag = &mExifTags[i + 25];
            encodedTag->mTag = (ExifTagId)(i + 0x1100);
            encodedTag->mType = cExifType_Undefined;
            encodedTag->mSize = userDataSize;
            encodedTag->mData = (void*)userData;
            hasMakerNote = 1;
        }
    }
    if (hasMakerNote != 0) {
        mExifTags[15].mTag = cExifTagId_MakerNote;
        mExifTags[15].mType = cExifType_Undefined;
        mExifTags[15].mSize = 1;
        mExifTags[15].mData = NULL;
        mExifTags[15].mIsDataSeparate = true;
    }
    if (param->mHasImageUid) {
        mExifTags[21].mTag = cExifTagId_ImageUniqueId;
        mExifTags[21].mType = cExifType_Ascii;
        mExifTags[21].mData = (void*)param->mImageUid;
        mExifTags[21].mSize = 0x21;
    }
    if (param->mHasOrientation) {
        mExifTags[2].mTag = cExifTagId_Orientation;
        mExifTags[2].mType = cExifType_Short;
        mExifTags[2].mData = &param->mOrientation;
        mExifTags[2].mSize = 2;
    }
    nn::jpeg::GpsInfo* gpsInfo = param->mGpsInfo;
    if (gpsInfo && nn::jpeg::setGpsTags(&mExifTags[0], gpsInfo)) {
        mExifTags[10].mTag = cExifTagId_GpsIfd;
        mExifTags[10].mType = cExifType_Long;
        mExifTags[10].mData = &mGpsIfdOffset;
        mExifTags[10].mSize = 4;
    }
    if (mIsMpo) {
        JpegMpType mpType = mMpType;
        if (mpType - 0x10000 == 1 || mpType - 0x10000 == 2) {
            for (s32 j = 0; (u32)j < 0x45; j++) {
                if ((u32)(j - 0x16) >= 7 && j != 0xF && j != 0x15) {
                    if (j == 9) goto LC4;
                    if (j != 0x43 && j != 0x44) {
                        if ((j != 0x12 && j != 0x13) || mHasLargeThumbnailSize) {
                            mExifTags[j].mSize = 0;
                            goto LC4;
                        }
                    } else if (!mHasThumbnail) {
                        goto LC4;
                    }
                } else if ((s32)mExifTags[j].mSize == 0) {
                    goto LC4;
                }
                needsExifIfd = 1;
            LC4:;
            }
            if (needsExifIfd == 0) mExifTags[9].mSize = 0;
        }
    }
}

// Fills in the picture's entry in the index of the MPO file, which was only reserved until now.
bool nn::jpeg::ExifJpegEncoder::finishMpoPicture(s32 index)
{
    u32 writtenPictureNum = mWrittenPictureNum;
    bool isMpfLittleEndian = mIsMpfLittleEndian;
    if (mPictureNum > writtenPictureNum) {
        if (index == 0) {
            JpegMpType mpType = mMpType;
            u8* tiffHeader = &mMpIndexSegment[8];
            s32 isDependentParent = mIsDependentParent;
            u8* mpEntries = mMpEntries;
            if (isDependentParent != 0) isDependentParent = (s32)(s32)0x80000000;
            s32 v = mpType | isDependentParent;
            s32 isDependentChild = mIsDependentChild;
            s32 isRepresentative = mIsRepresentative;
            u8* entry = &mpEntries[writtenPictureNum * 16];
            if (isDependentChild != 0) isDependentChild = 0x40000000;
            if (isRepresentative != 0) isRepresentative = 0x20000000;
            s32 attribute = isDependentChild | isRepresentative | v;
            if (!isMpfLittleEndian) {
                *entry = (u32)attribute >> 0x18;
                entry[1] = (u32)attribute >> 16;
                entry[2] = (u32)attribute >> 8;
            } else {
                *entry = attribute;
                entry[1] = (u32)attribute >> 8;
                s32 v3 = (u32)attribute >> 16;
                attribute = (u32)attribute >> 0x18;
                entry[2] = v3;
            }
            entry[3] = attribute;
            u32 size = mSize;
            if (!isMpfLittleEndian) {
                entry[4] = size >> 0x18;
                entry[5] = size >> 16;
                entry[6] = size >> 8;
            } else {
                entry[4] = size;
                entry[5] = size >> 8;
                s32 v4 = size >> 16;
                size >>= 0x18;
                entry[6] = v4;
            }
            entry[7] = size;
            u8* pictureOffset = (s32)writtenPictureNum != 0 ? &mOutput[(s32)tiffHeader * -1] : (u8*)writtenPictureNum;
            if (!isMpfLittleEndian) {
                entry[8] = (s32)pictureOffset >> 0x18;
                entry[9] = (s32)pictureOffset >> 16;
                entry[10] = (s32)pictureOffset >> 8;
            } else {
                entry[8] = (s32)pictureOffset;
                entry[9] = (s32)pictureOffset >> 8;
                s32 v5 = (s32)pictureOffset >> 16;
                pictureOffset = (u8*)((s32)pictureOffset >> 0x18);
                entry[10] = v5;
            }
            entry[11] = (s32)pictureOffset;
            s32 dependentImage1 = mDependentImage1;
            if (!isMpfLittleEndian) {
                entry[12] = (u32)dependentImage1 >> 8;
            } else {
                entry[12] = dependentImage1;
                dependentImage1 = (u32)dependentImage1 >> 8;
            }
            entry[13] = dependentImage1;
            s32 dependentImage2 = mDependentImage2;
            if (!isMpfLittleEndian) {
                entry[14] = (u32)dependentImage2 >> 8;
            } else {
                entry[14] = dependentImage2;
                dependentImage2 = (u32)dependentImage2 >> 8;
            }
            entry[15] = dependentImage2;
            if (mHasImageUids && (s32)writtenPictureNum != 0) {
                const char* imageUid = &mImageUids[writtenPictureNum * 33];
                if ((s32)mExifTags[21].mSize != 0x21) {
                    __aeabi_memclr((void*)imageUid, 0x21);
                } else {
                    memcpy((void*)imageUid, mExifTags[21].mData, 0x21);
                }
            }
            mWrittenPictureNum = (s32)mWrittenPictureNum + 1;
            __aeabi_memclr(&mMpfTags[5], 0xB4);
            u32 writtenPictureNum2 = mWrittenPictureNum;
            mIndividualImageNum = (s32)writtenPictureNum2 + 1;
            u32 pictureNum = mPictureNum;
            if (writtenPictureNum2 < pictureNum) return true;
            mNumberOfImages = pictureNum;
            u8* mpIndexSegment = mMpIndexSegment;
            s32 indexSize = nn::jpeg::writeIfds(&mpIndexSegment[16], &mpIndexSegment[8], mIsMpfLittleEndian, &mMpfTags[0], &mMpIndexIfds[0], &sMpIndexIfdEnds[0], 0, 5, this);
            if ((u32)mMpIndexSize >= (u32)indexSize) {
                JpegMpType mpType2 = mMpType;
                __aeabi_memclr(&mMpType, 0x158);
                mBaseViewpointNum = 1;
                mMpType = mpType2;
                mMpfTags[0].mTag = cExifTagId_MpfVersion;
                mMpfTags[0].mType = cExifType_Undefined;
                mMpfTags[0].mData = (void*)sMpfVersion;
                mMpfTags[0].mSize = 4;
                mMpfTags[1].mTag = cExifTagId_NumberOfImages;
                mMpfTags[1].mType = cExifType_Long;
                mMpfTags[1].mSize = 4;
                mMpfTags[1].mData = &mNumberOfImages;
                return true;
            }
        }
        if (mError == cJpegError_None) mError = (JpegError)129;
        return false;
    }
    return true;
}

bool nn::jpeg::getSoftware(nn::jpeg::TagData* software, nn::jpeg::JpegDecoder* decoder)
{
    if (decoder->mHasExif && decoder->mExifTags[1].mIsFound) {
        u32 size = decoder->mExifTags[1].mSize;
        u8* data = decoder->mExifTags[1].mData;
        if (size > 1 && data[size - 1] == 0) {
            software->mSize = (s32)size - 1;
            software->mData = data;
            return true;
        }
    }
    return false;
}

// Which value of GpsInfo belongs to which tag is in a table.
bool nn::jpeg::setGpsTags(nn::jpeg::EncodedTag* tags, nn::jpeg::GpsInfo* gpsInfo)
{
    u8 index5;
    nn::jpeg::EncodedTag* encodedTag4;
    s32 data;
    nn::jpeg::EncodedTag* encodedTag2;
    u8 dataOffset2;
    const char* text;
    u32 length;
    u32 v8;
    s32 v9;
    u8 count2;
    u8 index4;
    nn::jpeg::EncodedTag* encodedTag3;
    s32 undefinedData;
    s32 undefinedSize;
    s32 i = 0x1F;
    s32 hasTag = 0;
    nn::jpeg::GpsTagSource* gpsTagSource = &sGpsTagSources[0];
    for (;;) {
        ExifType type = gpsTagSource->mType;
        switch (type) {
        case cExifType_Byte: case cExifType_Short: case cExifType_Rational:
            if (field<u8>(gpsInfo, gpsTagSource->mFlagOffset) == 0) goto L74;
            if (type == cExifType_Byte) {
                u8 index = gpsTagSource->mIndex;
                u8 count = gpsTagSource->mCount;
                s32 byteData = (s32)((u8*)gpsInfo + gpsTagSource->mDataOffset);
                nn::jpeg::EncodedTag* encodedTag = &tags[index];
                encodedTag->mTag = (ExifTagId)gpsTagSource->mTag;
                encodedTag->mType = cExifType_Byte;
                encodedTag->mSize = count;
                encodedTag->mData = (void*)byteData;
            } else {
                if (type == cExifType_Short) {
                    u8 index2 = gpsTagSource->mIndex;
                    u8 dataOffset = gpsTagSource->mDataOffset;
                    encodedTag2 = &tags[index2];
                    s32 shortSize = gpsTagSource->mCount << 1;
                    encodedTag2->mTag = (ExifTagId)gpsTagSource->mTag;
                    encodedTag2->mType = cExifType_Short;
                    data = (s32)((u8*)gpsInfo + dataOffset);
                    encodedTag2->mSize = shortSize;
                } else {
                    if (type != cExifType_Rational) return false;
                    u8 index3 = gpsTagSource->mIndex;
                    data = (s32)((u8*)gpsInfo + gpsTagSource->mDataOffset);
                    encodedTag2 = &tags[index3];
                    s32 rationalSize = gpsTagSource->mCount << 3;
                    encodedTag2->mTag = (ExifTagId)gpsTagSource->mTag;
                    encodedTag2->mType = cExifType_Rational;
                    encodedTag2->mSize = rationalSize;
                }
                encodedTag2->mData = (void*)data;
            }
            break;
        case cExifType_Ascii:
            dataOffset2 = gpsTagSource->mDataOffset;
            if (dataOffset2 == 0) {
                text = (const char*)field<s32>(gpsInfo, gpsTagSource->mFlagOffset);
                if (!text) goto L74;
            } else {
                text = (const char*)((u8*)gpsInfo + dataOffset2);
                if (*text == 0) goto L74;
            }
            length = strlen(text);
            v8 = length;
            v9 = 0;
            if ((s32)v8 != v9) {
                v8 = length;
                v9 = 0x10000;
            }
            if (v8 >= (u32)v9) goto L74;
            count2 = gpsTagSource->mCount;
            if (count2 != 0 && count2 != (s32)((s32)length + 1)) goto L74;
            index4 = gpsTagSource->mIndex;
            encodedTag3 = &tags[index4];
            encodedTag3->mTag = (ExifTagId)gpsTagSource->mTag;
            encodedTag3->mType = cExifType_Ascii;
            encodedTag3->mSize = (s32)length + 1;
            encodedTag3->mData = (void*)text;
            break;
        case cExifType_Undefined:
            undefinedData = field<s32>(gpsInfo, gpsTagSource->mFlagOffset);
            undefinedSize = field<s32>(gpsInfo, gpsTagSource->mDataOffset);
            if (undefinedData == 0 || undefinedSize == 0) goto L74;
            index5 = gpsTagSource->mIndex;
            encodedTag4 = &tags[index5];
            encodedTag4->mTag = (ExifTagId)gpsTagSource->mTag;
            encodedTag4->mType = cExifType_Undefined;
            encodedTag4->mData = (void*)undefinedData;
            encodedTag4->mSize = undefinedSize;
            break;
        case 0: case cExifType_Long: case 6: default:
            return false;
        }
        hasTag = 1;
    L74:;
        i--;
        gpsTagSource = (nn::jpeg::GpsTagSource*)((u8*)gpsTagSource + 0x8);
        if (i == 0) return hasTag;
    }
    return false;
}

// The size of everything in front of the thumbnail, which depends on the tags that are set.
s32 nn::jpeg::ExifJpegEncoder::calcExifSize()
{
    return nn::jpeg::layOutIfds(&mExifTags[0], &mExifIfds[0], &sExifIfdEnds[0], 6, 0, !mHasThumbnail ? 0x3F : 0x45) + 16;
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu444Clipped(s32 x, s32 y)
{
    s32 i = 0;
    s32 start = y * mStride + x;
    u8* output = &mOutput[start * 3];
    while (y + i < mHeight) {
        s32 lumaIndex = i << 3;
        s32 j = 0;
        s32 pixelIndex = mStride * i;
        while (x + j < mWidth) {
            u8 cb = mCb[lumaIndex];
            u8 luma = mLuma[0][lumaIndex];
            u8 cr = mCr[lumaIndex];
            j++;
            lumaIndex++;
            s32 offset = pixelIndex * 3;
            pixelIndex++;
            output[offset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
            output[offset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
            output[offset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
            if (j >= 8) break;
        }
        i++;
        if (i >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeRgb888Mcu444Clipped(s32 x, s32 y)
{
    s32 i = 0;
    s32 start = y * mStride + x;
    u8* output = &mOutput[start * 3];
    while (y + i < mHeight) {
        s32 lumaIndex = i << 3;
        s32 j = 0;
        s32 pixelIndex = mStride * i;
        while (x + j < mWidth) {
            u8 luma = mLuma[0][lumaIndex];
            u8 cb = mCb[lumaIndex];
            u8 cr = mCr[lumaIndex];
            j++;
            lumaIndex++;
            s32 offset = pixelIndex * 3;
            pixelIndex++;
            output[offset] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
            output[offset + 1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
            output[offset + 2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
            if (j >= 8) break;
        }
        i++;
        if (i >= 8) break;
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu440Clipped(s32 x, s32 y)
{
    s32 start = y * mStride + x;
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockY = y + (i << 3);
        s32 blockTop = blockY;
        while (blockY + j < mHeight) {
            s32 mcuRow = j + (i << 3);
            s32 k = 0;
            s32 lumaIndex = mcuRow << 3;
            s32 pixelIndex = mcuRow * mStride;
            s32 chromaRow = j >> 1;
            while (x + k < mWidth) {
                s32 chroma = (s32)((u8*)this + k + chromaRow * 8 + i * 32);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                k++;
                lumaIndex++;
                s32 offset = pixelIndex * 3;
                pixelIndex++;
                output[offset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                output[offset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                output[offset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
            blockY = blockTop;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb888Mcu440Clipped(s32 x, s32 y)
{
    s32 start = y * mStride + x;
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 row = 0;
        s32 blockY = y + (i << 3);
        s32 blockTop = blockY;
        while (blockY + row < mHeight) {
            s32 mcuRow = row + (i << 3);
            s32 j = 0;
            s32 pixelIndex = mcuRow * mStride;
            s32 lumaIndex = mcuRow << 3;
            s32 chromaRow = row >> 1;
            while (x + j < mWidth) {
                s32 chroma = (s32)((u8*)this + j + chromaRow * 8 + i * 32);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                j++;
                lumaIndex++;
                s32 offset = pixelIndex * 3;
                pixelIndex++;
                output[offset] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                output[offset + 1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                output[offset + 2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                if (j >= 8) break;
            }
            s32 nextRow = row + 1;
            row++;
            if (nextRow >= 8) break;
            blockY = blockTop;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu422Clipped(s32 x, s32 y)
{
    s32 start = y * mStride + x;
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 k = 0;
            s32 pixelIndex = mStride * j + (i << 3);
            while (blockX + k < mWidth) {
                s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                k++;
                lumaIndex++;
                s32 offset = pixelIndex * 3;
                pixelIndex++;
                output[offset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                output[offset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                output[offset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb888Mcu422Clipped(s32 x, s32 y)
{
    s32 start = y * mStride + x;
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 j = 0;
        s32 blockX = x + (i << 3);
        while (y + j < mHeight) {
            s32 lumaIndex = (j + (i << 3)) * 8;
            s32 k = 0;
            s32 pixelIndex = mStride * j + (i << 3);
            while (blockX + k < mWidth) {
                s32 chroma = (s32)((u8*)this + (k >> 1) + i * 4 + j * 8);
                u8 cb = field<u8>(chroma, 0x380);
                u8 cr = field<u8>(chroma, 0x3C0);
                u8 luma = mLuma[0][lumaIndex];
                k++;
                lumaIndex++;
                s32 offset = pixelIndex * 3;
                pixelIndex++;
                output[offset] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                output[offset + 1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                output[offset + 2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                if (k >= 8) break;
            }
            j++;
            if (j >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu420Clipped(s32 x, s32 y)
{
    s32 start = y * mStride + x;
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
            s32 row = 0;
            s32 lumaBlock = j + (i << 1);
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 pixelIndex = (row + (i << 3)) * mStride + (j << 3);
                s32 lumaIndex = (row + (lumaBlock << 3)) * 8;
                s32 k = 0;
                s32 chromaRow = row >> 1;
                while (blockX + k < mWidth) {
                    s32 chroma = (s32)((u8*)this + (k >> 1) + j * 4 + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    k++;
                    lumaIndex++;
                    s32 offset = pixelIndex * 3;
                    pixelIndex++;
                    output[offset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    output[offset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                    output[offset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    if (k >= 8) break;
                }
                s32 nextRow = row + 1;
                row++;
                if (nextRow >= 8) break;
            }
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb888Mcu420Clipped(s32 x, s32 y)
{
    s32 start = y * mStride + x;
    u8* output = &mOutput[start * 3];
    for (s32 i = 0; i < 2; i++) {
        s32 blockY = y + (i << 3);
        for (s32 j = 0; j < 2; j++) {
            s32 row = 0;
            s32 lumaBlock = j + (i << 1);
            s32 blockX = x + (j << 3);
            while (blockY + row < mHeight) {
                s32 pixelIndex = (row + (i << 3)) * mStride + (j << 3);
                s32 lumaIndex = (row + (lumaBlock << 3)) * 8;
                s32 k = 0;
                s32 chromaRow = row >> 1;
                while (blockX + k < mWidth) {
                    s32 chroma = (s32)((u8*)this + (k >> 1) + j * 4 + chromaRow * 8 + i * 32);
                    u8 cb = field<u8>(chroma, 0x380);
                    u8 cr = field<u8>(chroma, 0x3C0);
                    u8 luma = mLuma[0][lumaIndex];
                    k++;
                    lumaIndex++;
                    s32 offset = pixelIndex * 3;
                    pixelIndex++;
                    output[offset] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                    output[offset + 1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                    output[offset + 2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                    if (k >= 8) break;
                }
                s32 nextRow = row + 1;
                row++;
                if (nextRow >= 8) break;
            }
        }
    }
}

void nn::jpeg::JpegDecoder::writeBgr888Mcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 row = 0;
        s32 start = asr(y, shrinkShift) * mStride + asr(x, shrinkShift);
        u8* output = &mOutput[start * 3];
        while (y + row < mHeight) {
            s32 lumaIndex = row << 3;
            s32 pixelIndex = asr(row, shrinkShift) * mStride;
            s32 column = 0;
            while (x + column < mWidth) {
                u8 cb = mCb[lumaIndex];
                u8 luma = mLuma[0][lumaIndex];
                u8 cr = mCr[lumaIndex];
                column += lsl(1, shrinkShift);
                lumaIndex += lsl(1, shrinkShift);
                s32 offset = pixelIndex * 3;
                pixelIndex++;
                output[offset] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                output[offset + 1] = usat<8>(luma + ((s16)cb * (s16)-0x2C0D + (s16)cr * (s16)0xA497 + 0x43FB00 >> 0xF));
                output[offset + 2] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                if (column >= 8) break;
            }
            row += lsl(1, shrinkShift);
            if (row >= 8) break;
        }
    }
}

void nn::jpeg::JpegDecoder::writeRgb888Mcu444Shrunk(s32 x, s32 y)
{
    u8 shrinkShift = mShrinkShift;
    if (lsl(asr(y, shrinkShift), shrinkShift) == y && lsl(asr(x, shrinkShift), shrinkShift) == x) {
        s32 row = 0;
        s32 start = asr(y, shrinkShift) * mStride + asr(x, shrinkShift);
        u8* output = &mOutput[start * 3];
        while (y + row < mHeight) {
            s32 lumaIndex = row << 3;
            s32 pixelIndex = asr(row, shrinkShift) * mStride;
            s32 column = 0;
            while (x + column < mWidth) {
                u8 luma = mLuma[0][lumaIndex];
                u8 cb = mCb[lumaIndex];
                u8 cr = mCr[lumaIndex];
                column += lsl(1, shrinkShift);
                lumaIndex += lsl(1, shrinkShift);
                s32 offset = pixelIndex * 3;
                pixelIndex++;
                output[offset] = usat<8>(luma + ((s16)cr * (s16)0x59BB + (s32)(s32)0xFFD34280 >> 0xE));
                output[offset + 1] = usat<8>(luma + ((s16)cr * (s16)0xA497 + (s16)cb * (s16)-0x2C0D + 0x43FB00 >> 0xF));
                output[offset + 2] = usat<8>(luma + ((s16)cb * (s16)0x7169 + (s32)(s32)0xFFC76B80 >> 0xE));
                if (column >= 8) break;
            }
            row += lsl(1, shrinkShift);
            if (row >= 8) break;
        }
    }
}
