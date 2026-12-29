#include "Library/Nn/JpegMpoEncoder.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Crt/Memory.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/HuffmanCodes.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/JpegEncoder.hpp"
#include "Library/Nn/JpegEncoderMcu.hpp"
#include "Library/Nn/JpegError.hpp"
#include "Library/Nn/JpegExif.hpp"
#include "Library/Nn/JpegMpType.hpp"
#include "Library/Nn/JpegMpoDecoderTag.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "Library/Nn/JpegWriteMcu.hpp"
#include "Library/Nn/ListEntry.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "System/HiddenMiiReaderDestructor.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "Types.hpp"

extern nn::jpeg::HuffmanCodes sLumaDcCodes;
extern nn::jpeg::HuffmanCodes sChromaDcCodes;
extern nn::jpeg::HuffmanCodes sLumaAcCodes;
extern nn::jpeg::HuffmanCodes sChromaAcCodes;
extern u32 sQuantScaleNumerators[64];
extern u8 sStandardLumaQuantTable[64];
extern void* sReadMcuFunctions[28];
extern void* sReadShrunkMcuFunctions[9];
extern u8 sBlock8PixelOrder[64];
extern nn::jpeg::KnownTag sKnownThumbnailTags[2];
extern u8 sExifHeaderLittleEndian[14];
extern nn::jpeg::KnownTag sKnownBaseTags[5];
extern nn::jpeg::KnownTag sKnownExifTags[3];
extern nn::jpeg::KnownTag sKnownMakerNoteTags[7];
extern nn::jpeg::KnownTag sKnownGpsTags[31];
extern const char* sUblGlobalArchiveName;

void al::MiiSystem::destroy()
{
    if (mIconDrawer) mIconDrawer = NULL;
    HiddenMiiReader* hiddenMiiReader = mHiddenMiiReader;
    if (hiddenMiiReader) {
        hiddenMiiReader->~HiddenMiiReader();
        operator delete(hiddenMiiReader);
        mHiddenMiiReader = NULL;
    }
    if (mTextureHolder) mTextureHolder = NULL;
    mIsPartsCreated = false;
    cfl::finalize();
    void* workBuffer = mWorkBuffer;
    if (workBuffer) {
        deleteArray(workBuffer);
        mWorkBuffer = NULL;
    }
    void* resource = mResource;
    if (resource) {
        deleteArray(resource);
        mResource = NULL;
    }
    void* p = (void*)field<s32>(this, 0x14);
    if (p) {
        deleteArray(p);
        field<s32>(this, 0x14) = 0;
    }
    if (sIsUblInitialized) {
        nn::fs::Unmount(sUblArchiveName);
        nn::fs::Unmount(sUblGlobalArchiveName);
        nn::fnd::IAllocator* iAllocator = nn::init::getAllocator();
        nn::ubl::ListEntry* sUblGlobalFirstEntries2 = sUblGlobalFirstEntries;
        if (sUblGlobalFirstEntries2) vcall<void>(iAllocator, 0x4, (s32)sUblGlobalFirstEntries2);
        nn::ubl::ListEntry* sUblGlobalSecondEntries2 = sUblGlobalSecondEntries;
        if (sUblGlobalSecondEntries2) vcall<void>(iAllocator, 0x4, (s32)sUblGlobalSecondEntries2);
        sIsUblInitialized = false;
    }
}

bool nn::jpeg::JpegMpoDecoder::initialize(void* workBuffer, u32 size)
{
    mIsInitialized = false;
    mParam.mStride = 0;
    mParam.mFlags = 0;
    if (((s32)workBuffer & 3) != 0 || size < 0x2370) return false;
    __aeabi_memclr(workBuffer, 0x2370);
    mDecoder = (nn::jpeg::JpegDecoder*)workBuffer;
    mIsInitialized = true;
    return true;
}

// Returns the size of the decoded picture in bytes, or 0 if it failed.
s32 nn::jpeg::JpegMpoDecoder::startJpegDecoder(void* output, u32 outputSize, void* data, u32 dataSize, s32 maxWidth, s32 maxHeight, JpegPixelFormat format, bool isThumbnail)
{
    s32 isInitialized = mIsInitialized;
    if (isInitialized != 0) {
        nn::jpeg::JpegDecoder* decoder = mDecoder;
        isInitialized = decoder->setUp(output, outputSize, data, dataSize, maxWidth, maxHeight, format, isThumbnail, false, &mParam);
        if (isInitialized != 0) {
            decoder->decode();
            if (decoder->mError != cJpegError_None) {
                isInitialized = 0;
            } else {
                isInitialized = nn::jpeg::calcPictureSize(decoder->mStride, decoder->mOutputHeight, format);
            }
        }
        mParam.mStride = 0;
        mParam.mFlags = 0;
    }
    return isInitialized;
}

s32 nn::jpeg::JpegMpoDecoder::getWorkBufferSize()
{
    return 0x2370;
}

// Decodes to a half, a quarter, an eighth or a sixteenth of the size.
s32 nn::jpeg::JpegMpoDecoder::startJpegDecoderShrink(void* output, u32 outputSize, void* data, u32 dataSize, s32 maxWidth, s32 maxHeight, JpegPixelFormat format, bool isThumbnail, s32 shrinkShift)
{
    s32 pictureSize = 0;
    if (!mIsInitialized) return pictureSize;
    nn::jpeg::JpegDecoder* decoder = mDecoder;
    if ((u32)(shrinkShift - 1) < 4) {
        s32 sizeMask = lsl(1, shrinkShift) - 1;
        if ((sizeMask & maxWidth) == 0 && (sizeMask & maxHeight) == 0) {
            pictureSize = decoder->setUp(output, outputSize, data, dataSize, lsr(maxWidth, shrinkShift), lsr(maxHeight, shrinkShift), format, isThumbnail, false, &mParam);
            if (pictureSize == 0) goto L44;
            decoder->mShrinkShift = shrinkShift;
            decoder->mMaxWidth = maxWidth;
            decoder->mMaxHeight = maxHeight;
            s32 mustMatchSize = decoder->mFlags & 2;
            if (mustMatchSize != 0) decoder->mRequiredWidth = maxWidth;
            if (mustMatchSize != 0) decoder->mRequiredHeight = maxHeight;
            decoder->decode();
            if (decoder->mError != cJpegError_None) {
                pictureSize = 0;
                goto L44;
            }
            pictureSize = nn::jpeg::calcPictureSize(decoder->mStride, decoder->mOutputHeight, format);
            goto L44;
        }
    }
    if (decoder->mError == cJpegError_None) decoder->mError = (JpegError)254;
L44:;
    mParam.mStride = 0;
    mParam.mFlags = 0;
    return pictureSize;
}

bool nn::jpeg::JpegMpoEncoder::initialize(void* workBuffer, u32 size, s32 maxPictureNum)
{
    s32 isInitialized;
    mIsInitialized = false;
    if (((s32)workBuffer & 3) == 0) {
        s32 imageUidsSize = maxPictureNum * 0x21;
        s32 v2 = 0;
        s32 workSize = 0xBD4;
        s32 fullSize = (maxPictureNum << 4) + imageUidsSize + 0xBD4;
        if (maxPictureNum != v2) {
            v2 = 0x1000;
            workSize = (u32)maxPictureNum < (u32)v2 ? fullSize : 0;
        }
        s32 neededSize = workSize;
        if (neededSize != 0 && size >= (u32)neededSize) {
            mEncoder = (nn::jpeg::ExifJpegEncoder*)workBuffer;
            field<s32>(workBuffer, 0xA68) = maxPictureNum;
            nn::jpeg::ExifJpegEncoder* encoder = mEncoder;
            s32 clearedSize = 0xBD4;
            s32 maxPictureNum2 = encoder->mMaxPictureNum;
            if (maxPictureNum2 != 0) clearedSize = (u32)maxPictureNum2 < 0x1000 ? fullSize : 0;
            __aeabi_memclr(encoder, clearedSize);
            s32 end = (s32)((u8*)encoder + 0xBD4);
            if (maxPictureNum2 != 0) {
                encoder->mMaxPictureNum = maxPictureNum2;
                s32 imageUids = end + (maxPictureNum2 << 4);
                encoder->mMpEntries = (u8*)end;
                end = imageUidsSize + imageUids;
                encoder->mImageUids = (const char*)imageUids;
                encoder->clearMpIndexTags();
                encoder->clearMpAttributeTags();
            }
            encoder->clearExifTags();
            __aeabi_memclr(&mParam, 0xF8);
            resetParam();
            if ((s32)(end - (s32)encoder + (s32)workBuffer) - (s32)workBuffer == neededSize) {
                isInitialized = 1;
                mIsInitialized = isInitialized;
                return isInitialized;
            }
        }
    }
    isInitialized = 0;
    return isInitialized;
}

void nn::jpeg::JpegMpoEncoder::setUserData(void* data, s32 size, s32 index)
{
    s32 v = mIsInitialized;
    s32 v2 = 0;
    if (v != v2) {
        v = index;
        v2 = 4;
    }
    if ((u32)v < (u32)v2) {
        s32 entry = (s32)((u8*)this + index * 8);
        if (data && size != 0) {
            field<s32>(entry, 0x20) = (s32)data;
            field<s32>(entry, 0x24) = size;
        } else {
            field<s32>(entry, 0x20) = 0;
            field<s32>(entry, 0x24) = 0;
        }
    }
}

// Writes the current time the way Exif wants it, with colons in the date, too.
void nn::jpeg::writeDateTime(const char* dateTime)
{
    nn::fnd::DateTimeParameters dateTimeParameters;
    nn::fnd::DateTime now;
    nn::fnd::DateTime::getNow(&now);
    nn::fnd::DateTime::getParameters(&dateTimeParameters, &now);
    nn::nstd::TSNPrintf(dateTime, 0x14, "%04d:%02d:%02d %02d:%02d:%02d", dateTimeParameters.mYear, dateTimeParameters.mMonth, dateTimeParameters.mDay, dateTimeParameters.mHour, dateTimeParameters.mMinute, dateTimeParameters.mSecond);
    ((char*)dateTime)[19] = 0;
}

void nn::jpeg::JpegMpoEncoder::setFirstUserData(void* data, s32 size)
{
    if (mIsInitialized) {
        void* p = data;
        s32 v = 0;
        if ((u32)(s32)p != (u32)v) {
            p = (void*)size;
            v = 0;
        }
        if ((u32)(s32)p != (u32)v) {
            mParam.mUserData[0].mData = data;
            mParam.mUserData[0].mSize = size;
        } else {
            mParam.mUserData[0].mData = NULL;
            mParam.mUserData[0].mSize = 0;
        }
    }
}

// Encodes a single picture and returns the size of the file, or 0 if it failed.
s32 nn::jpeg::JpegMpoEncoder::startJpegEncoder(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail)
{
    if (!mIsInitialized) return 0;
    mEncoder->mIsMpo = false;
    s32 fileSize = mEncoder->encodePicture(output, outputSize, picture, width, height, quality, sampling, format, hasThumbnail, &mParam);
    resetParam();
    return fileSize;
}

// The buffer holds an index entry and an ID for each picture behind the encoder.
s32 nn::jpeg::JpegMpoEncoder::getWorkBufferSize(s32 maxPictureNum)
{
    s32 size = 0xBD4;
    if (maxPictureNum != 0) {
        if ((u32)maxPictureNum >= 0x1000) return 0;
        size = size + (maxPictureNum << 4) + maxPictureNum * 0x21;
    }
    return size;
}

s32 nn::jpeg::JpegMpoEncoder::addMpoPicture(void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, JpegMpType mpType, bool hasLargeThumbnailSize)
{
    s32 error;
    nn::jpeg::ExifJpegEncoder* encoder2;
    if (!mIsInitialized) return 0;
    nn::jpeg::ExifJpegEncoder* encoder = mEncoder;
    u8* output = encoder->mOutput;
    if (encoder->mError == cJpegError_None) {
        if (!encoder->mIsMpo || encoder->mWrittenPictureNum >= encoder->mPictureNum) {
            error = -8;
        } else {
            u32 size = encoder->mSize;
            if (size + (size & 1) < encoder->mOutputSize) {
                if ((s32)(size & 1) != 0) output[size] = 0;
                if (mpType != cJpegMpType_Panorama) {
                    if (mpType > cJpegMpType_Panorama) {
                        if (mpType - 0x20001 != 1 && mpType - 0x20001 != 2) goto L63;
                    } else if (mpType != cJpegMpType_Undefined) {
                        if (mpType - 0x10000 != 1 && mpType - 0x10001 != 1) goto L63;
                        goto L3C;
                    }
                }
                encoder2 = mEncoder;
                if (!encoder2->mIsBaselinePrimary && encoder2->mFirstMpType == mpType) goto L3C;
            L63:;
                if (encoder->mError != cJpegError_None) goto L5E;
                encoder->mError = (JpegError)249;
                goto L5E;
            L3C:;
                mEncoder->mMpType = mpType;
                mEncoder->mHasLargeThumbnailSize = hasLargeThumbnailSize;
                u32 size2 = encoder->mSize;
                if (!mEncoder->encodeMpoPicture(&encoder->mOutput[size2 + (size & 1)], encoder->mOutputSize - (size2 + (size & 1)), picture, width, height, quality, sampling, format, hasThumbnail, &mParam)) goto L5E;
                encoder->mSize = (s32)&encoder->mOutput[encoder->mSize + (s32)output * -1];
                encoder->mOutput = output;
                resetParam();
                return encoder->mSize;
            }
            error = -9;
        }
        encoder->mError = (JpegError)error;
    }
L5E:;
    resetParam();
    return 0;
}

// Starts a file of several pictures with its first one. The others follow with addMpoPicture.
s32 nn::jpeg::JpegMpoEncoder::startMpoEncoder(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, s32 pictureNum, JpegMpType mpType, bool hasImageUids, bool hasTotalFrameNum)
{
    nn::jpeg::ExifJpegEncoder* encoder2;
    s32 error;
    u32 isInitialized = mIsInitialized;
    s32 usesTotalFrameNum = hasTotalFrameNum;
    if ((s32)isInitialized != 0) {
        s32 v2 = 0;
        if (pictureNum != v2) v2 = 0x1000;
        if ((u32)pictureNum < (u32)v2) {
            nn::jpeg::ExifJpegEncoder* encoder = mEncoder;
            s32 maxPictureNum = encoder->mMaxPictureNum;
            if ((u32)maxPictureNum >= (u32)pictureNum) {
                s32 workSize = 0xBD4;
                if (maxPictureNum != 0) workSize = (u32)maxPictureNum < 0x1000 ? maxPictureNum * 0x21 + (workSize + (maxPictureNum << 4)) : 0;
                __aeabi_memclr(encoder, workSize);
                if (maxPictureNum != 0) {
                    encoder->mMpEntries = (u8*)((u8*)encoder + 0xBD4);
                    encoder->mMaxPictureNum = maxPictureNum;
                    encoder->mImageUids = (const char*)((u8*)encoder + maxPictureNum * 16 + 0xBD4);
                    encoder->clearMpIndexTags();
                    encoder->clearMpAttributeTags();
                }
                encoder->clearExifTags();
                if (mpType != cJpegMpType_Panorama) {
                    if (mpType > cJpegMpType_Panorama) {
                        if (mpType - 0x20001 == 1) {
                            if ((u32)pictureNum >= 2) goto L41;
                            goto L64;
                        }
                        if (mpType - 0x20001 == 2) goto L41;
                        if (mpType - 0x2FF01 == 0xFF) {
                            if ((u32)pictureNum > 3) goto L64;
                            usesTotalFrameNum = 0;
                            mEncoder->mIsBaselinePrimary = true;
                            goto L41;
                        }
                    } else if (mpType == cJpegMpType_Undefined) {
                        goto L41;
                    }
                    encoder2 = mEncoder;
                    if (encoder2->mError != cJpegError_None) goto L69;
                    error = -7;
                    goto L73;
                }
            L41:;
                mEncoder->mPictureNum = pictureNum;
                mEncoder->mMpType = mpType;
                mEncoder->mFirstMpType = mpType;
                mEncoder->mHasImageUids = hasImageUids;
                mEncoder->mHasTotalFrameNum = usesTotalFrameNum;
                bool isEncoded = mEncoder->encodeMpoPicture(output, outputSize, picture, width, height, quality, sampling, format, hasThumbnail, &mParam);
                if (!isEncoded) goto L69;
                resetParam();
                isInitialized = mEncoder->mSize;
                return isInitialized;
            }
        }
    L64:;
        encoder2 = mEncoder;
        if (encoder2->mError != cJpegError_None) goto L69;
        error = -6;
    L73:;
        encoder2->mError = (JpegError)error;
    L69:;
        resetParam();
        return 0;
    }
    return isInitialized;
}

// The Exif data comes first, then the MPF data, then the image itself.
bool nn::jpeg::ExifJpegEncoder::encodeMpoPicture(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, nn::jpeg::EncodeParam* param)
{
    if (!param->mDsiData) {
        mIsMpo = true;
        mPictureStart = (u8*)output;
        s32 exifEnd = encodePicture(output, outputSize, picture, width, height, quality, sampling, format, hasThumbnail, param);
        if (exifEnd != 0) {
            mExifEnd = exifEnd;
            if (writeMpf(param)) {
                mImageStart = &mOutput[mSize];
                if (encode() != 0 && finishMpoPicture(0)) {
                    mImageSize = (s32)&mOutput[mSize + (s32)mImageStart * -1];
                    return true;
                }
            }
        }
    } else if (mError == cJpegError_None) {
        mError = (JpegError)129;
    }
    return false;
}

s32 nn::jpeg::ExifJpegEncoder::encodePicture(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, bool hasThumbnail, nn::jpeg::EncodeParam* param)
{
    s32 errorCode;
    s32 v;
    u32 stride = param->mStride;
    if (((s32)picture & 3) == 0) {
        if (param->mDsiData) {
            if (outputSize < 0x32000) {
                if ((s32)width != 0x280) {
                    if ((s32)width != 0xA0 || (s32)height != 0x78) goto L24;
                } else if ((s32)height != 0x1E0) {
                    goto L24;
                }
                if (hasThumbnail) goto L28;
            }
        L24:;
            if (mError != cJpegError_None) return 0;
            goto LE7;
        }
    L28:;
        v = 0;
        if ((s32)width != v) v = 0x10000;
        mHasThumbnail = hasThumbnail;
        if (width < (u32)v) {
            s32 v2 = 0;
            if ((s32)height != v2) v2 = 0x10000;
            if (height < (u32)v2) {
                if (sampling == cJpegSampling_Yuv444) {
                    if ((s32)((width | height) & 7) != 0) goto LE4;
                } else if (sampling == cJpegSampling_Yuv420) {
                    if ((s32)((width | height) & 0xF) != 0) goto LE4;
                } else if (sampling != cJpegSampling_Yuv422 || (s32)(width & 0xF | height & 7) != 0) {
                    goto LE4;
                }
                if (format == cJpegPixelFormat_Yuyv422) {
                    stride &= ~1;
                } else if (format == cJpegPixelFormat_Rgb565Block8 || format == cJpegPixelFormat_Bgr888Block8 || format == cJpegPixelFormat_Abgr8888Block8) {
                    stride &= ~7;
                }
                if (stride < width) stride = width;
                void* thumbnailWork = (void*)((s32)((u8*)output + 0x3) & ~3);
                setExifTags(param, hasThumbnail);
                if (hasThumbnail) {
                    s32 thumbnailWidth = param->mThumbnailWidth;
                    JpegSampling thumbnailSampling = param->mThumbnailSampling;
                    s32 thumbnailHeight = param->mThumbnailHeight;
                    s32 v5 = thumbnailWidth;
                    s32 v6 = 0;
                    if (v5 != v6) {
                        v5 = thumbnailWidth;
                        v6 = 0x10000;
                    }
                    JpegSampling usedSampling = thumbnailSampling;
                    if ((u32)v5 < (u32)v6) {
                        s32 v8 = thumbnailHeight;
                        s32 v9 = 0;
                        if (v8 != v9) {
                            v8 = thumbnailHeight;
                            v9 = 0x10000;
                        }
                        if ((u32)v8 < (u32)v9) {
                            if (thumbnailSampling == cJpegSampling_Yuv444) {
                                if (((thumbnailWidth | thumbnailHeight) & 7) == 0) goto L67;
                            } else if (thumbnailSampling == cJpegSampling_Yuv420) {
                                if (((thumbnailWidth | thumbnailHeight) & 0xF) == 0) goto L67;
                            } else if (thumbnailSampling == cJpegSampling_Yuv422 && (thumbnailWidth & 0xF | thumbnailHeight & 7) == 0) {
                                goto L67;
                            }
                        }
                    }
                    thumbnailWidth = 0xA0;
                    thumbnailHeight = 0x78;
                    usedSampling = cJpegSampling_Yuv422;
                L67:;
                    if ((u32)(s32)((u8*)thumbnailWork + 0x89E) <= (s32)((u8*)output + outputSize)) {
                        JpegPixelFormat thumbnailFormat = format;
                        JpegPixelFormat v11 = thumbnailFormat;
                        s32 v12 = 2;
                        if (v11 != v12) {
                            v11 = thumbnailFormat;
                            v12 = 3;
                            if (v11 != v12) {
                                v11 = thumbnailFormat;
                                v12 = 4;
                                if (v11 != v12) {
                                    v11 = thumbnailFormat;
                                    v12 = 5;
                                    if (v11 != v12) {
                                        v11 = thumbnailFormat;
                                        v12 = 6;
                                        if (v11 != v12) {
                                            v11 = thumbnailFormat;
                                            v12 = 7;
                                            if (v11 != v12) {
                                                v11 = thumbnailFormat;
                                                v12 = 8;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (v11 == v12) thumbnailFormat = cJpegPixelFormat_Rgb565;
                        field<u8>(thumbnailWork, 0x89C) = 0xFF;
                        field<u8>(thumbnailWork, 0x89D) = 0xD8;
                        field<u8>(thumbnailWork, 0x521) = 0;
                        bool isThumbnailSetUp = ((nn::jpeg::JpegEncoder*)((u8*)thumbnailWork + 0x200))->setUp((u8*)thumbnailWork + 0x89E, (s32)((u8*)output + outputSize - (s32)thumbnailWork - 0x89E), thumbnailWork, thumbnailWidth, thumbnailHeight, quality >= 0x46 ? 0x46 : (s32)quality, usedSampling, thumbnailFormat, 16, param);
                        s32 thumbnailEncoder = ((s32)((u8*)output + 0x3) & ~3) + 0x500;
                        if (isThumbnailSetUp) {
                            field<s32>(thumbnailWork, 0x52C) = field<s32>(thumbnailWork, 0x500);
                            void* sReadShrunkMcuFunctions2 = sReadShrunkMcuFunctions[format];
                            field<s32>(thumbnailWork, 0x500) = (s32)sReadShrunkMcuFunctions2;
                            if (sReadShrunkMcuFunctions2) {
                                field<s32>(thumbnailWork, 0x530) = (s32)thumbnailWork;
                                field<s32>(thumbnailWork, 0x534) = (s32)picture;
                                field<u16>(thumbnailEncoder, 0x38) = width;
                                field<u16>(thumbnailEncoder, 0x3A) = height;
                                field<s32>(thumbnailWork, 0x53C) = stride;
                                s32 encodedSize = ((nn::jpeg::JpegEncoder*)((u8*)thumbnailWork + 0x200))->encode();
                                if (encodedSize != 0) {
                                    s32 thumbnailSize = encodedSize + 2;
                                    if ((thumbnailSize & 1) != 0) {
                                        if ((u32)(s32)((u8*)thumbnailWork + thumbnailSize + 0x89D) > (s32)((u8*)output + outputSize)) goto LF8;
                                        field<u8>(thumbnailWork, thumbnailSize + 0x89C) = 0;
                                        thumbnailSize++;
                                    }
                                    s32 exifSize = calcExifSize();
                                    mThumbnailPosition = exifSize;
                                    mThumbnailSize = thumbnailSize;
                                    memmove((u8*)output + exifSize + 0x4, (u8*)thumbnailWork + 0x89C, thumbnailSize);
                                    goto LC4;
                                }
                            }
                        }
                        JpegError error = mError;
                        errorCode = field<s8>(thumbnailEncoder, 0x24);
                        if (errorCode == 0) errorCode = -0x7F;
                        if (error == cJpegError_None) goto LFC;
                        return 0;
                    }
                LF8:;
                    if (mError != cJpegError_None) return 0;
                    errorCode = -9;
                    goto LFC;
                }
            LC4:;
                bool isSetUp = setUp(output, outputSize, picture, width, height, quality, sampling, format, stride, param);
                if (!isSetUp || !writeExif()) return 0;
                if (!mIsMpo) return encode();
                return mSize;
            }
        }
    LE4:;
        if (mError != cJpegError_None) return 0;
    LE7:;
        mError = cJpegError_InvalidArgument;
        return 0;
    }
    if (mError != cJpegError_None) return 0;
    errorCode = -3;
LFC:;
    mError = (JpegError)errorCode;
    return 0;
}

void nn::jpeg::JpegEncoder::readShrunkBgr888(s32 mcuX, s32 mcuY)
{
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    u16 width = mWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    while (row != 0) {
        pictureY--;
        row--;
        s32 sourceRow = ((u32)(mFullHeight * pictureY << 4) / mHeight >> 4) * mFullStride;
        s32 column = mcuWidth;
        s32 sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4);
        if ((u32)column <= 0x7FFFFFFF) {
            s32 i = 1;
            if (mcuWidth + 1 > 1) {
                s32 rowOffset = row << 5;
                do {
                    sourceX -= stepX;
                    s32 sourceIndex = sourceRow + ((u32)sourceX >> 4);
                    column--;
                    u8* source = &mFullPicture[sourceIndex * 3];
                    i++;
                    field<u16>(mShrunkMcu, rowOffset + column * 2) = source[2] >> 3 << 0xB | source[1] >> 2 << 5 | *source >> 3;
                } while (i < mcuWidth + 1);
            }
        } else {
            s32 rowOffset2 = row << 5;
            do {
                sourceX -= stepX;
                s32 sourceIndex2 = sourceRow + ((u32)sourceX >> 4);
                column--;
                u8* source2 = &mFullPicture[sourceIndex2 * 3];
                field<u16>(mShrunkMcu, rowOffset2 + column * 2) = source2[2] >> 3 << 0xB | source2[1] >> 2 << 5 | *source2 >> 3;
            } while (column != 0);
        }
    }
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

void nn::jpeg::JpegEncoder::readShrunkRgb888(s32 mcuX, s32 mcuY)
{
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    u16 width = mWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    while (row != 0) {
        pictureY--;
        row--;
        s32 sourceRow = ((u32)(mFullHeight * pictureY << 4) / mHeight >> 4) * mFullStride;
        s32 column = mcuWidth;
        s32 sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4);
        if ((u32)column <= 0x7FFFFFFF) {
            s32 i = 1;
            if (mcuWidth + 1 > 1) {
                s32 rowOffset = row << 5;
                do {
                    sourceX -= stepX;
                    s32 sourceIndex = sourceRow + ((u32)sourceX >> 4);
                    column--;
                    u8* source = &mFullPicture[sourceIndex * 3];
                    i++;
                    field<u16>(mShrunkMcu, rowOffset + column * 2) = *source >> 3 << 0xB | source[1] >> 2 << 5 | source[2] >> 3;
                } while (i < mcuWidth + 1);
            }
        } else {
            s32 rowOffset2 = row << 5;
            do {
                sourceX -= stepX;
                u8* fullPicture = mFullPicture;
                s32 sourceIndex2 = sourceRow + ((u32)sourceX >> 4);
                column--;
                s32 sourceOffset = sourceIndex2 * 3;
                field<u16>(mShrunkMcu, rowOffset2 + column * 2) = fullPicture[sourceOffset] >> 3 << 0xB | fullPicture[sourceOffset + 1] >> 2 << 5 | fullPicture[sourceOffset + 2] >> 3;
            } while (column != 0);
        }
    }
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

void nn::jpeg::JpegEncoder::readShrunkAbgr8888(s32 mcuX, s32 mcuY)
{
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    u16 width = mWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    while (row != 0) {
        pictureY--;
        row--;
        s32 sourceRow = ((u32)(mFullHeight * pictureY << 4) / mHeight >> 4) * mFullStride;
        s32 column = mcuWidth;
        s32 sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4);
        if ((u32)column <= 0x7FFFFFFF) {
            s32 i = 1;
            if (mcuWidth + 1 > 1) {
                s32 rowOffset = row << 5;
                do {
                    sourceX -= stepX;
                    column--;
                    u8* source = &mFullPicture[sourceRow * 4 + ((u32)sourceX >> 4) * 4];
                    i++;
                    field<u16>(mShrunkMcu, rowOffset + column * 2) = source[3] >> 3 << 0xB | source[2] >> 2 << 5 | source[1] >> 3;
                } while (i < mcuWidth + 1);
            }
        } else {
            s32 rowOffset2 = row << 5;
            do {
                sourceX -= stepX;
                column--;
                u8* source2 = &mFullPicture[sourceRow * 4 + ((u32)sourceX >> 4) * 4];
                field<u16>(mShrunkMcu, rowOffset2 + column * 2) = source2[3] >> 3 << 0xB | source2[2] >> 2 << 5 | source2[1] >> 3;
            } while (column != 0);
        }
    }
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

void nn::jpeg::JpegEncoder::readShrunkRgba8888(s32 mcuX, s32 mcuY)
{
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    u16 width = mWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    while (row != 0) {
        pictureY--;
        row--;
        s32 sourceRow = ((u32)(mFullHeight * pictureY << 4) / mHeight >> 4) * mFullStride;
        s32 column = mcuWidth;
        s32 sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4);
        if ((u32)column <= 0x7FFFFFFF) {
            s32 i = 1;
            if (mcuWidth + 1 > 1) {
                s32 rowOffset = row << 5;
                do {
                    u8* fullPicture = mFullPicture;
                    sourceX -= stepX;
                    column--;
                    s32 sourceIndex = sourceRow + ((u32)sourceX >> 4);
                    i++;
                    u8* source = &fullPicture[sourceIndex * 4];
                    field<u16>(mShrunkMcu, rowOffset + column * 2) = fullPicture[sourceIndex * 4] >> 3 << 0xB | source[1] >> 2 << 5 | source[2] >> 3;
                } while (i < mcuWidth + 1);
            }
        } else {
            s32 rowOffset2 = row << 5;
            do {
                u8* fullPicture2 = mFullPicture;
                sourceX -= stepX;
                column--;
                s32 sourceIndex2 = sourceRow + ((u32)sourceX >> 4);
                u8* source2 = &fullPicture2[sourceIndex2 * 4];
                field<u16>(mShrunkMcu, rowOffset2 + column * 2) = fullPicture2[sourceIndex2 * 4] >> 3 << 0xB | source2[1] >> 2 << 5 | source2[2] >> 3;
            } while (column != 0);
        }
    }
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

void nn::jpeg::JpegEncoder::readShrunkYuyv(s32 mcuX, s32 mcuY)
{
    s32 sourceRow;
    s32 sourceX;
    s32 cr;
    s32 column;
    s32 sourcePair;
    s32 cb;
    s32 luma;
L0_0:;
    s32 rightPixel = 0;
    u16 width = mWidth;
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    if (row == 0) goto L4B;
L1D:;
    pictureY--;
    row--;
    sourceRow = ((u32)(mFullHeight * pictureY << 4) / mHeight >> 4) * mFullStride;
    if (mcuWidth == 0) goto L49;
L2A:;
    sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4) - stepX;
    column = mcuWidth - 1;
    sourcePair = field<s32>(mFullPicture, (((u32)sourceX >> 4 & ~1) + sourceRow >> 1) * 4);
    cb = sourcePair & 0xFF00;
    cr = sourcePair & (s32)0xFF000000;
    if ((s32)((u32)sourceX >> 4 & 1) != 0) goto L35_1;
L36:;
    luma = (u8)sourcePair;
    if ((column & 1) != 0) goto L38_1;
    goto L3B;
L38_1:;
    rightPixel = luma | cb | cr;
    goto L47;
L3B:;
    field<s32>(mShrunkMcu, ((u32)(column + (row << 4)) >> 1) * 4) = luma | (((u32)rightPixel >> 1) + ((u32)cb >> 1) + ((u32)cr >> 1) & (s32)0xFF00FF00 | (u8)rightPixel << 16);
L47:;
    if (column != 0) goto L2A_470;
    goto L49;
L2A_470:;
    sourceX -= stepX;
    column--;
    sourcePair = field<s32>(mFullPicture, (((u32)sourceX >> 4 & ~1) + sourceRow >> 1) * 4);
    cb = sourcePair & 0xFF00;
    cr = sourcePair & (s32)0xFF000000;
    if ((s32)((u32)sourceX >> 4 & 1) != 0) goto L35_1;
    goto L36;
L35_1:;
    sourcePair = (u32)sourcePair >> 16;
    goto L36;
L49:;
    if (row != 0) goto L1D;
L4B:;
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

bool nn::jpeg::JpegEncoder::setUp(void* output, u32 outputSize, void* picture, u32 width, u32 height, u32 quality, JpegSampling sampling, JpegPixelFormat format, s32 stride, nn::jpeg::EncodeParam* param)
{
    u8 samplingH;
    u8 samplingV;
    s32 error;
    void* sReadMcuFunctions2;
    u8 quality2 = mQuality;
    if (quality2 == 0 || quality2 != (s32)quality) {
        __aeabi_memclr(this, 0x69C);
    } else {
        __aeabi_memclr(this, 0x51C);
    }
    mWidth = width;
    mHeight = height;
    mStride = stride;
    mPicture = (u8*)picture;
    mOutput = (u8*)output;
    mOutputSize = outputSize;
    if ((s32)quality != 0 && quality <= 0x64) {
        mQuality = quality;
        if (sampling == cJpegSampling_Yuv444) {
            mSamplingV = 1;
            mSamplingH = 1;
        } else if (sampling == cJpegSampling_Yuv420) {
            mSamplingV = 2;
            mSamplingH = 2;
        } else {
            if (sampling != cJpegSampling_Yuv422) {
                if (mError != cJpegError_None) return false;
                goto L61;
            }
            mSamplingH = 2;
            mSamplingV = 1;
        }
        samplingH = mSamplingH;
        samplingV = mSamplingV;
        mLumaBlockNum = (s16)samplingH * (s16)samplingV;
        mMcuNumX = (u16)width / (u32)(samplingH << 3);
        mMcuNumY = (u16)height / (u32)(samplingV << 3);
        mSampling = sampling;
        if ((u32)format >= 9) {
            if (mError != cJpegError_None) return false;
            goto L4D;
        }
        mPixelFormat = format;
        sReadMcuFunctions2 = sReadMcuFunctions[format * 3 + sampling];
        mReadMcu = sReadMcuFunctions2;
        if (sReadMcuFunctions2) {
            mRowSkips[0][1] = (stride << 1) - 32;
            mRowSkips[1][0] = stride + (stride - 8) * 2 - 8;
            mRowSkips[1][1] = stride + (stride - 16) * 2 - 16;
            mRowSkips[0][0] = (stride << 1) - 16;
            mRowSkips[2][1] = (stride << 2) - 64;
            mRowSize24Bit = stride * 3;
            mLuma.mDcTable = &sLumaDcCodes;
            mLuma.mAcTable = &sLumaAcCodes;
            mRowSkips[2][0] = (stride << 2) - 32;
            mCb.mDcTable = &sChromaDcCodes;
            mCb.mAcTable = &sChromaAcCodes;
            mCr.mDcTable = &sChromaDcCodes;
            mCr.mAcTable = &sChromaAcCodes;
            if (quality2 != (s32)quality) {
                s32 quantScale = (u8)quality >= 0x32 ? (-((u8)quality) << 1) + 0xC8 : (s32)(0x1388 / (u8)quality);
                s32 i = 0;
                do {
                    s32 v6 = (s32)(((s64)((u64)(u32)0x51EB851F * (u32)(sStandardLumaQuantTable[i] * quantScale + 0x32))) >> 32);
                    s32 lumaQuant = (u32)v6 >> 5;
                    if (lumaQuant == 0) {
                        lumaQuant = 1;
                    } else if ((u32)lumaQuant > 0xFF) {
                        lumaQuant = 0xFF;
                    }
                    s32 v8 = (s32)((u8*)this + i);
                    field<u8>(v8, 0x51C) = lumaQuant;
                    s16* p = &mLumaBlocks[0][i];
                    p[718] = sQuantScaleNumerators[i] / (u8)lumaQuant;
                    s32 v9 = (s32)(((s64)((u64)(u32)0x51EB851F * (u32)(sStandardChromaQuantTable[i] * quantScale + 0x32))) >> 32);
                    s32 chromaQuant = (u32)v9 >> 5;
                    if (chromaQuant == 0) {
                        chromaQuant = 1;
                    } else if ((u32)chromaQuant > 0xFF) {
                        chromaQuant = 0xFF;
                    }
                    field<u8>(v8, 0x55C) = chromaQuant;
                    s32 chromaScale = sQuantScaleNumerators[i] / (u32)chromaQuant;
                    i++;
                    p[782] = chromaScale;
                } while ((u32)i < 64);
            }
            mIsHuffmanTableOmitted = (param->mFlags & 0x40000000) >> 0x1E;
            return true;
        }
        if (mError != cJpegError_None) return false;
    L61:;
        error = -0x7F;
        goto L53;
    }
    if (mError != cJpegError_None) return false;
L4D:;
    error = -2;
L53:;
    mError = (JpegError)error;
    return false;
}

void nn::jpeg::JpegEncoder::readShrunkRgb565(s32 mcuX, s32 mcuY)
{
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    u16 width = mWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    while (row != 0) {
        pictureY--;
        row--;
        s32 sourceRow = ((u32)(mFullHeight * pictureY << 4) / mHeight >> 4) * mFullStride;
        s32 column = mcuWidth;
        s32 sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4);
        if ((u32)column <= 0x7FFFFFFF) {
            s32 i = 1;
            if (mcuWidth + 1 > 1) {
                s32 rowOffset = row << 5;
                do {
                    sourceX -= stepX;
                    column--;
                    i++;
                    field<u16>(mShrunkMcu, rowOffset + column * 2) = field<u16>(mFullPicture, sourceRow * 2 + ((u32)sourceX >> 4) * 2);
                } while (i < mcuWidth + 1);
            }
        } else {
            s32 rowOffset2 = row << 5;
            do {
                sourceX -= stepX;
                column--;
                field<u16>(mShrunkMcu, rowOffset2 + column * 2) = field<u16>(mFullPicture, sourceRow * 2 + ((u32)sourceX >> 4) * 2);
            } while (column != 0);
        }
    }
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

void nn::jpeg::JpegEncoder::readShrunkBgr888Block(s32 mcuX, s32 mcuY)
{
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    u16 width = mWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    while (row != 0) {
        row--;
        pictureY--;
        s32 sourceY = (u32)(mFullHeight * pictureY << 4) / mHeight >> 4;
        s32 sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4);
        s32 tileRow = (u32)(sourceY << 0x1D) >> 0x1A;
        s32 tileStart = (sourceY & ~7) * mFullStride;
        s32 column = mcuWidth;
        if ((u32)column <= 0x7FFFFFFF) {
            s32 i = 1;
            if (mcuWidth + 1 > 1) {
                s32 rowOffset = row << 5;
                do {
                    sourceX -= stepX;
                    column--;
                    i++;
                    s32 sourceIndex = tileStart + (((u32)sourceX >> 4 & ~7) << 3) + sBlock8PixelOrder[((u32)sourceX >> 4 & 7 | tileRow)];
                    u8* source = &mFullPicture[sourceIndex * 3];
                    field<u16>(mShrunkMcu, rowOffset + column * 2) = source[2] >> 3 << 0xB | source[1] >> 2 << 5 | *source >> 3;
                } while (i < mcuWidth + 1);
            }
        } else {
            s32 rowOffset2 = row << 5;
            do {
                sourceX -= stepX;
                column--;
                s32 sourceIndex2 = tileStart + (((u32)sourceX >> 4 & ~7) << 3) + sBlock8PixelOrder[((u32)sourceX >> 4 & 7 | tileRow)];
                u8* source2 = &mFullPicture[sourceIndex2 * 3];
                field<u16>(mShrunkMcu, rowOffset2 + column * 2) = source2[2] >> 3 << 0xB | source2[1] >> 2 << 5 | *source2 >> 3;
            } while (column != 0);
        }
    }
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

void nn::jpeg::JpegEncoder::readShrunkAbgr8888Block(s32 mcuX, s32 mcuY)
{
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    u16 width = mWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    while (row != 0) {
        row--;
        pictureY--;
        s32 sourceY = (u32)(mFullHeight * pictureY << 4) / mHeight >> 4;
        s32 sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4);
        s32 tileRow = (u32)(sourceY << 0x1D) >> 0x1A;
        s32 tileStart = (sourceY & ~7) * mFullStride;
        s32 column = mcuWidth;
        if ((u32)column <= 0x7FFFFFFF) {
            s32 i = 1;
            if (mcuWidth + 1 > 1) {
                s32 rowOffset = row << 5;
                do {
                    sourceX -= stepX;
                    column--;
                    i++;
                    u8* source = &mFullPicture[tileStart * 4 + ((u32)sourceX >> 4 & ~7) * 32 + sBlock8PixelOrder[((u32)sourceX >> 4 & 7 | tileRow)] * 4];
                    field<u16>(mShrunkMcu, rowOffset + column * 2) = source[3] >> 3 << 0xB | source[2] >> 2 << 5 | source[1] >> 3;
                } while (i < mcuWidth + 1);
            }
        } else {
            s32 rowOffset2 = row << 5;
            do {
                sourceX -= stepX;
                column--;
                u8* source2 = &mFullPicture[tileStart * 4 + ((u32)sourceX >> 4 & ~7) * 32 + sBlock8PixelOrder[((u32)sourceX >> 4 & 7 | tileRow)] * 4];
                field<u16>(mShrunkMcu, rowOffset2 + column * 2) = source2[3] >> 3 << 0xB | source2[2] >> 2 << 5 | source2[1] >> 3;
            } while (column != 0);
        }
    }
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

void nn::jpeg::JpegEncoder::readShrunkRgb565Block(s32 mcuX, s32 mcuY)
{
    s32 mcuWidth = mSamplingH << 3;
    s32 row = mSamplingV << 3;
    s32 pictureY = (mcuY + 1) * row;
    u16 fullWidth = mFullWidth;
    u16 width = mWidth;
    s32 stepX = (u32)(fullWidth << 4) / width;
    while (row != 0) {
        row--;
        pictureY--;
        s32 sourceY = (u32)(mFullHeight * pictureY << 4) / mHeight >> 4;
        s32 tileRow = (u32)(sourceY << 0x1D) >> 0x1A;
        s32 tileStart = (sourceY & ~7) * mFullStride;
        s32 column = mcuWidth;
        s32 sourceX = ((mcuX + 1) * mcuWidth - width) * stepX + (fullWidth << 4);
        if ((u32)column <= 0x7FFFFFFF) {
            s32 i = 1;
            if (mcuWidth + 1 > 1) {
                s32 rowOffset = row << 5;
                do {
                    sourceX -= stepX;
                    column--;
                    i++;
                    field<u16>(mShrunkMcu, rowOffset + column * 2) = field<u16>(mFullPicture, tileStart * 2 + ((u32)sourceX >> 4 & ~7) * 16 + sBlock8PixelOrder[((u32)sourceX >> 4 & 7 | tileRow)] * 2);
                } while (i < mcuWidth + 1);
            }
        } else {
            s32 rowOffset2 = row << 5;
            do {
                sourceX -= stepX;
                column--;
                field<u16>(mShrunkMcu, rowOffset2 + column * 2) = field<u16>(mFullPicture, tileStart * 2 + ((u32)sourceX >> 4 & ~7) * 16 + sBlock8PixelOrder[((u32)sourceX >> 4 & 7 | tileRow)] * 2);
            } while (column != 0);
        }
    }
    mPicture = (u8*)&mShrunkMcu[mSamplingV * mcuY * -128 + mSamplingH * mcuX * -8];
    ((void (*)(s32, s32, s32))mReadShrunkMcu)((s32)this, mcuX, mcuY);
}

// Keeps the known tags of all lists. For a thumbnail it moves on to the JPEG picture inside the Exif data.
bool nn::jpeg::JpegDecoder::readExif(s32 size)
{
    nn::jpeg::DecodedTag decodedTag5;
    nn::jpeg::DecodedTag decodedTag4;
    nn::jpeg::DecodedTag decodedTag3;
    nn::jpeg::DecodedTag decodedTag2;
    nn::jpeg::DecodedTag decodedTag;
    s32 v2;
    s32 v3;
    s32 error;
    u32 position = mPosition;
    u8* segment = &mData[position];
    if ((u32)size >= 0xE) {
        u32 dataSize = mDataSize;
        if (dataSize > (u32)size && dataSize + position > (u32)size && &segment[size] >= &segment[2] && &segment[18] < &segment[size]) {
            s32 v = memcmp(&segment[2], (void*)sExifHeaderLittleEndian, 0xE);
            if (v == 0) {
                v3 = 1;
            } else {
                v3 = memcmp(&segment[2], (void*)"Exif", 0xE);
                if (v3 != 0) goto L190;
            }
            mIsExifLittleEndian = v3;
            s32 isLittleEndian = (s8)v3;
            mTiffHeader = &segment[8];
            if (isLittleEndian == 0) v2 = field<u16>(segment, 0x10);
            u8* entry = &segment[18];
            s32 entryNum = isLittleEndian != 0 ? field<u16>(segment, 0x10) : rev16(v2);
            if ((u32)entryNum < 0x10000) {
                u8* ifdEnd = &entry[entryNum * 12 + 4];
                if (ifdEnd > &segment[8] && ifdEnd <= &segment[size]) {
                    if (entryNum != 0) {
                        do {
                            bool v6 = nn::jpeg::readIfdEntry(&decodedTag, (nn::jpeg::IfdEntry*)entry, &segment[8], &segment[size], isLittleEndian);
                            if (!v6 || !nn::jpeg::keepTag(&mExifTags[0], &decodedTag, &sKnownBaseTags[0], 5)) goto L190;
                            entryNum--;
                            entry = &entry[12];
                        } while (entryNum != 0);
                    }
                    if (mIsThumbnail) {
                        s32 v8 = field<s32>(entry, 0x0);
                        s32 thumbnailIfdOffset = isLittleEndian != 0 ? v8 & 0xFFFFFF | entry[3] << 0x18 : rev(v8) & ~0xFF | entry[3];
                        if (thumbnailIfdOffset == 0) goto L195;
                        u8* thumbnailIfd = &segment[thumbnailIfdOffset + 8];
                        if (thumbnailIfd <= &segment[8] || &segment[size] <= thumbnailIfd) goto L190;
                        u8* p5 = &thumbnailIfd[2];
                        if (&segment[size] <= p5) goto L190;
                        if (isLittleEndian == 0) p5 = (u8*)field<u16>(thumbnailIfd, 0x0);
                        u8* thumbnailEntry = &thumbnailIfd[2];
                        s32 thumbnailEntryNum = isLittleEndian != 0 ? field<u16>(thumbnailIfd, 0x0) : rev16((s32)p5);
                        if ((u32)thumbnailEntryNum >= 0x10000) goto L190;
                        u8* thumbnailIfdEnd = &thumbnailEntry[thumbnailEntryNum * 12 + 4];
                        if (thumbnailIfdEnd <= &segment[8] || thumbnailIfdEnd > &segment[size]) goto L190;
                        if (thumbnailEntryNum != 0) {
                            do {
                                bool v11 = nn::jpeg::readIfdEntry(&decodedTag2, (nn::jpeg::IfdEntry*)thumbnailEntry, &segment[8], &segment[size], isLittleEndian);
                                if (!v11 || !nn::jpeg::keepTag(&mExifTags[0], &decodedTag2, &sKnownThumbnailTags[0], 2)) goto L190;
                                thumbnailEntryNum--;
                                thumbnailEntry = &thumbnailEntry[12];
                            } while (thumbnailEntryNum != 0);
                        }
                    }
                    if (mExifTags[3].mIsFound) {
                        u8* data = mExifTags[3].mData;
                        s32 v13 = field<s32>(data, 0x0);
                        u8* exifIfd = &segment[(isLittleEndian != 0 ? v13 & 0xFFFFFF | data[3] << 0x18 : data[3] | rev(v13) & ~0xFF) + 8];
                        if (exifIfd <= &segment[8] || &segment[size] <= exifIfd) goto L190;
                        u8* p9 = &exifIfd[2];
                        if (&segment[size] <= p9) goto L190;
                        if (isLittleEndian == 0) p9 = (u8*)field<u16>(exifIfd, 0x0);
                        u8* exifEntry = &exifIfd[2];
                        s32 exifEntryNum = isLittleEndian != 0 ? field<u16>(exifIfd, 0x0) : rev16((s32)p9);
                        if ((u32)exifEntryNum >= 0x10000) goto L190;
                        u8* exifIfdEnd = &exifEntry[exifEntryNum * 12 + 4];
                        if (exifIfdEnd <= &segment[8] || exifIfdEnd > &segment[size]) goto L190;
                        if (exifEntryNum != 0) {
                            do {
                                bool v15 = nn::jpeg::readIfdEntry(&decodedTag3, (nn::jpeg::IfdEntry*)exifEntry, &segment[8], &segment[size], isLittleEndian);
                                if (!v15 || !nn::jpeg::keepTag(&mExifTags[0], &decodedTag3, &sKnownExifTags[0], 3)) goto L190;
                                exifEntryNum--;
                                exifEntry = &exifEntry[12];
                            } while (exifEntryNum != 0);
                        }
                        if (mExifTags[6].mIsFound) {
                            u8* data2 = mExifTags[6].mData;
                            s32 v17 = field<s32>(data2, 0x0);
                            u8* interoperabilityIfd = &segment[(isLittleEndian != 0 ? v17 & 0xFFFFFF | data2[3] << 0x18 : data2[3] | rev(v17) & ~0xFF) + 8];
                            if (interoperabilityIfd <= &segment[8] || &segment[size] <= interoperabilityIfd || &segment[size] <= &interoperabilityIfd[2]) goto L190;
                            s32 interoperabilityEntryNum = field<u16>(interoperabilityIfd, 0x0);
                            if (isLittleEndian == 0) interoperabilityEntryNum = rev16(interoperabilityEntryNum);
                            if ((u32)interoperabilityEntryNum >= 0x10000) goto L190;
                            u8* interoperabilityIfdEnd = &interoperabilityIfd[interoperabilityEntryNum * 12 + 6];
                            if (interoperabilityIfdEnd <= &segment[8] || interoperabilityIfdEnd > &segment[size]) goto L190;
                        }
                        if (mExifTags[5].mIsFound) {
                            u8* data3 = mExifTags[5].mData;
                            u8* p14 = data3;
                            u8* p15 = &segment[8];
                            u8* p16 = &data3[mExifTags[5].mSize];
                            if (p14 > p15) {
                                p14 = p16;
                                p15 = data3;
                                if (p14 > p15) {
                                    p14 = p16;
                                    p15 = &data3[2];
                                }
                            }
                            u8* makerNoteEnd = p16;
                            if (p14 > p15) {
                                if (isLittleEndian == 0) p16 = (u8*)field<u16>(data3, 0x0);
                                u8* makerNoteEntry = &data3[2];
                                s32 makerNoteEntryNum = isLittleEndian != 0 ? field<u16>(data3, 0x0) : rev16((s32)p16);
                                if ((u32)makerNoteEntryNum < 0x10000) {
                                    u8* makerNoteIfdEnd = &makerNoteEntry[makerNoteEntryNum * 12 + 4];
                                    if (makerNoteIfdEnd > &segment[8] && makerNoteIfdEnd <= makerNoteEnd) {
                                        if (makerNoteEntryNum == 0) goto L119;
                                        for (;;) {
                                            bool v20 = nn::jpeg::readIfdEntry(&decodedTag4, (nn::jpeg::IfdEntry*)makerNoteEntry, &segment[8], makerNoteEnd, isLittleEndian);
                                            if (!v20 || !nn::jpeg::keepTag(&mExifTags[0], &decodedTag4, &sKnownMakerNoteTags[0], 7)) break;
                                            makerNoteEntryNum--;
                                            makerNoteEntry = &makerNoteEntry[12];
                                            if (makerNoteEntryNum == 0) goto L119;
                                        }
                                        if (0 != 0) goto L119;
                                    }
                                }
                            }
                            __aeabi_memclr(&mExifTags[8], 0x54);
                        }
                    }
                L119:;
                    if (mExifTags[4].mIsFound) {
                        u8* data4 = mExifTags[4].mData;
                        s32 v24 = field<s32>(data4, 0x0);
                        u8* gpsIfd = &segment[(isLittleEndian != 0 ? v24 & 0xFFFFFF | data4[3] << 0x18 : data4[3] | rev(v24) & ~0xFF) + 8];
                        if (gpsIfd <= &segment[8] || &segment[size] <= gpsIfd) goto L190;
                        u8* p21 = &gpsIfd[2];
                        if (&segment[size] <= p21) goto L190;
                        if (isLittleEndian == 0) p21 = (u8*)field<u16>(gpsIfd, 0x0);
                        u8* gpsEntry = &gpsIfd[2];
                        s32 gpsEntryNum = isLittleEndian != 0 ? field<u16>(gpsIfd, 0x0) : rev16((s32)p21);
                        if ((u32)gpsEntryNum >= 0x10000) goto L190;
                        u8* gpsIfdEnd = &gpsEntry[gpsEntryNum * 12 + 4];
                        if (gpsIfdEnd <= &segment[8] || gpsIfdEnd > &segment[size]) goto L190;
                        if (gpsEntryNum != 0) {
                            do {
                                bool v26 = nn::jpeg::readIfdEntry(&decodedTag5, (nn::jpeg::IfdEntry*)gpsEntry, &segment[8], &segment[size], isLittleEndian);
                                if (!v26 || !nn::jpeg::keepTag(&mExifTags[0], &decodedTag5, &sKnownGpsTags[0], 0x1F)) goto L190;
                                gpsEntryNum--;
                                gpsEntry = &gpsEntry[12];
                            } while (gpsEntryNum != 0);
                        }
                    }
                    if (!mIsThumbnail) {
                        mPosition += size;
                    } else {
                        if (!mExifTags[15].mIsFound || !mExifTags[16].mIsFound) goto L195;
                        u8* data5 = mExifTags[15].mData;
                        s32 v28 = field<s32>(data5, 0x0);
                        s32 thumbnailOffset = isLittleEndian != 0 ? v28 & 0xFFFFFF | data5[3] << 0x18 : data5[3] | rev(v28) & ~0xFF;
                        u8* data6 = mData;
                        s32 v30 = thumbnailOffset;
                        s32 v31 = 0;
                        if (v30 != v31) {
                            v30 = thumbnailOffset;
                            v31 = 0x10000;
                        }
                        u8* thumbnailPosition = &segment[(s32)data6 * -1 + thumbnailOffset + 8];
                        mPosition = (s32)thumbnailPosition;
                        if ((u32)v30 >= (u32)v31 || (u32)size <= (u32)thumbnailOffset || (u32)(s32)thumbnailPosition <= (u32)thumbnailOffset) goto L195;
                        u8* data7 = mExifTags[16].mData;
                        s32 v32 = field<s32>(data7, 0x0);
                        s32 thumbnailSize = isLittleEndian != 0 ? v32 & 0xFFFFFF | data7[3] << 0x18 : data7[3] | rev(v32) & ~0xFF;
                        s32 v34 = thumbnailSize;
                        s32 v35 = 0;
                        if (v34 != v35) {
                            v34 = thumbnailSize;
                            v35 = 0x10000;
                        }
                        if ((u32)v34 >= (u32)v35 || (u32)size <= (u32)thumbnailSize || (u32)(s32)&thumbnailPosition[thumbnailSize] <= (u32)thumbnailSize || (u32)(s32)&thumbnailPosition[thumbnailSize] >= (u32)mDataSize) goto L195;
                        mDataSize = (s32)&thumbnailPosition[thumbnailSize];
                        mDataLast = &thumbnailPosition[(s32)data6 + thumbnailSize - 1];
                    }
                    return true;
                L195:;
                    if (mError != cJpegError_None) return false;
                    error = -0x1F;
                    goto L199;
                }
            }
        }
    }
L190:;
    if (mError != cJpegError_None) return false;
    error = -0x1E;
L199:;
    mError = (JpegError)error;
    return false;
}
