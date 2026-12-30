#include "System/PhotoWriteParamSave.hpp"

#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/FileInputStream.hpp"
#include "Library/Nn/FsSdmc.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveSdmc.hpp"
#include "System/PhotoAttribute.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoEncoderSet.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoFileProperty.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoKey.hpp"
#include "System/PhotoMpoEncoder.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoRef.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParam.hpp"
#include "Types.hpp"

extern s32 sPhotoKeyList;

bool rp::parsePhotoDirectoryNumber(const char16* name, s32* outNumber)
{
    s32 number = -1;
    char16 name2 = *name;
    if ((u32)(name2 - 0x30) < 0xA) {
        char16 name3 = name[1];
        if ((u32)(name3 - 0x30) < 0xA) {
            char16 name4 = name[2];
            s32 v2 = name3 + (name2 + (name2 - 0x30) * 4 - 0x30) * 2 - 0x30;
            if ((u32)(name4 - 0x30) < 0xA) number = v2 * 0xA + name4 - 0x30;
        }
    }
    if ((u32)(number - 0x64) < 0x384) {
        if (outNumber) *outNumber = number;
        char16 name5 = name[3];
        s32 v3 = (u32)(name5 - 0x30) > 9 && (u32)(name5 - 0x41) > 0x19 && (u32)(name5 - 0x61) > 0x19 && name5 != 0x5F ? 0 : 1;
        if (v3 != 0) {
            char16 name6 = name[4];
            s32 v4 = (u32)(name6 - 0x30) > 9 && (u32)(name6 - 0x41) > 0x19 && (u32)(name6 - 0x61) > 0x19 && name6 != 0x5F ? 0 : 1;
            if (v4 != 0) {
                char16 name7 = name[5];
                s32 v5 = (u32)(name7 - 0x30) > 9 && (u32)(name7 - 0x41) > 0x19 && (u32)(name7 - 0x61) > 0x19 && name7 != 0x5F ? 0 : 1;
                if (v5 != 0) {
                    char16 name8 = name[6];
                    s32 v6 = (u32)(name8 - 0x30) > 9 && (u32)(name8 - 0x41) > 0x19 && (u32)(name8 - 0x61) > 0x19 && name8 != 0x5F ? 0 : 1;
                    if (v6 != 0) {
                        char16 name9 = name[7];
                        s32 v7 = (u32)(name9 - 0x30) > 9 && (u32)(name9 - 0x41) > 0x19 && (u32)(name9 - 0x61) > 0x19 && name9 != 0x5F ? 0 : 1;
                        if (v7 != 0) return true;
                    }
                }
            }
        }
    }
    return false;
}

bool rp::parseDecimal(s32* outNumber, const char16* string, s32 length)
{
    if (length > 0) {
        *outNumber = 0;
        for (;;) {
            length--;
            if (length < 0) break;
            char16 string2 = *string;
            if (string2 == 0) break;
            if ((u32)(string2 - 0x30) >= 0xA) return false;
            s32 outNumber2 = *outNumber;
            string = &string[1];
            *outNumber = string2 + outNumber2 * 0xA - 0x30;
        }
        return true;
    }
    return false;
}

PhotoError rp::writePhoto(s32 archiveType, PhotoInfo* photoInfo, void* data, u32 dataSize, void* jpegData, u32 jpegSize)
{
    PhotoError writeError;
    PhotoError error;
    if (data) {
        error = cPhotoError_NotDone;
        if ((s32)dataSize == 0) return error;
    } else {
        error = cPhotoError_NotDone;
        if (!data) return error;
    }
    if (photoInfo->getFileType() != 1) {
        if (photoInfo->getFileType() != 2) return error;
        writeError = rp::writePhotoMpo(archiveType, photoInfo, data, dataSize, jpegData, jpegSize);
    } else {
        writeError = rp::writePhotoJpg(archiveType, photoInfo, data, dataSize);
    }
    error = writeError;
    return error;
}

void rp::destroyPhotoKeyList()
{
    if (sPhotoKeyList != 0) {
        PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
        s32 sPhotoKeyList2 = sPhotoKeyList;
        PhotoAllocator* photoAllocator2 = photoAllocator;
        if (sPhotoKeyList2 != 0) {
            s32 i = 0;
            do {
                s32 v = sPhotoKeyList2 + (i << 5);
                s32 v2 = field<s32>(v, 0x18);
                if (v2 != 0) {
                    s32 v3 = field<s32>(v, 0x1C) - v2;
                    for (s32 j = 0; (u32)j < (u32)(v3 >> 3); j++) {
                    }
                    PhotoAllocator* photoAllocator3 = rp::getPhotoAllocator();
                    nn::fnd::IAllocator* allocator = photoAllocator3->mAllocator;
                    vcall<void>(allocator, 0x4, v2);
                    field<s32>(v, 0x1C) = 0;
                    field<s32>(v, 0x18) = 0;
                    field<s32>(v, 0x10) = 0;
                }
                i++;
            } while ((u32)(i) < (u32)1);
            nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, sPhotoKeyList2);
        }
        sPhotoKeyList = 0;
    }
}

// Encodes the pictures of both eyes and saves them on the SD card. Returns a PhotoError.
s32 rp::savePhotoMpo(PhotoWriteParam* param)
{
    s32 dateTime2[2];
    PhotoAttribute photoAttribute;
    nn::fnd::DateTime dateTime;
    s32 encoder[39];
    s32 uniqueIdText[2];
    PhotoTime now;
    s32 v30;
    PhotoArchiveSdmc* sPhotoArchiveSdmc3;
    PhotoDatabase* sPhotoDatabase2 = sPhotoDatabase;
    rp::copyPhotoPathSdmc(param->mPath, 0x2C, L"");
    s32 error = param->check();
    if (error == 0) {
        PhotoMakerNote* makerNote = param->mMakerNote;
        now.setNow();
        new (encoder) PhotoMpoEncoder(param->mImageLeft, param->mImageRight, param->mPixelFormat, param->mWidth, param->mHeight);
        field<u8>(encoder, 0x4) = param->mSampling;
        field<s32>(encoder, 0x8) = param->mQuality;
        ((PhotoEncoder*)encoder)->setFirstUserData(param->mFirstUserData, param->mFirstUserDataSize);
        ((PhotoMpoEncoder*)encoder)->setMakerNote(makerNote);
        PhotoTime::toDateTime(&dateTime, &now);
        copy<2>((void*)((s32)encoder + 32), &dateTime);
        rp::formatPhotoUniqueId((const char*)uniqueIdText, 6, param->mMakerNote->mUniqueId);
        field<s32>(encoder, 0x30) = (s32)uniqueIdText;
        if (((PhotoMpoEncoder*)encoder)->encode()) {
            PhotoArchiveSdmc* sPhotoArchiveSdmc2 = sPhotoArchiveSdmc;
            if (!nn::fs::isSdmcAvailable()) {
                (((PhotoMpoEncoder*)(PhotoMpoEncoder*)encoder))->PhotoMpoEncoder::~PhotoMpoEncoder();
                return 8;
            }
            if (nn::fs::isSdmcAvailable() && !sPhotoArchiveSdmc2->isMounted()) {
                (((PhotoMpoEncoder*)(PhotoMpoEncoder*)encoder))->PhotoMpoEncoder::~PhotoMpoEncoder();
                return 0xE;
            }
            if (!nn::fs::IsSdmcWritable()) {
                (((PhotoMpoEncoder*)(PhotoMpoEncoder*)encoder))->PhotoMpoEncoder::~PhotoMpoEncoder();
                return 9;
            }
            s32 result = sPhotoDatabase2->load(1);
            if (result != 0) {
                result = sPhotoDatabase2->reset(1);
                if (result != 0) goto L76;
            }
            if (sPhotoDatabase2->calcFreeEntryNum(1) <= 0) {
                result = 3;
            } else if (rp::calcPhotoNumLeft(1, 0x96000, false) == 0) {
                result = 0xA;
            }
        L76:;
            ((PhotoKey*)dateTime2)->clear();
            if (result == 0) {
                photoAttribute.clear();
                s32 secondsHigh = now.mSecondsHigh;
                photoAttribute.mTakenTime.mSecondsLow = now.mSecondsLow;
                photoAttribute.mTakenTime.mSecondsHigh = secondsHigh;
                photoAttribute.mUniqueId = makerNote->mUniqueId;
                photoAttribute.mType = makerNote->mType;
                photoAttribute.mFlags = makerNote->mFlags;
                photoAttribute.mCategory = makerNote->getCategory();
                s32 v25 = 0;
                field<u8>(&photoAttribute, 0x20) = 0;
                do {
                    s32 paramIndex = (u8)v25;
                    s32 isSet = makerNote->mParamMask & lsl(1, paramIndex);
                    if (isSet != 0) isSet = 1;
                    if (isSet == 0) {
                        photoAttribute.clearParam(paramIndex);
                    } else {
                        photoAttribute.setParam(paramIndex, makerNote->mParams[paramIndex]);
                    }
                    v25++;
                    v30 = v25;
                } while (v30 < 4);
                result = sPhotoDatabase2->addPhotoMpo(1, (void*)field<s32>(encoder, 0x90), field<s32>(encoder, 0x98), &photoAttribute, ((PhotoKey*)dateTime2));
                if (result == 0) {
                    PhotoRef* photoRef = sPhotoDatabase2->findRef(((PhotoKey*)dateTime2));
                    rp::makePhotoPath((const char16*)&photoAttribute.mParams[1], 0x2C, 1, photoRef->getConstInfo(), false);
                    rp::copyPhotoPathSdmc(param->mPath, 0x2C, (const char16*)&photoAttribute.mParams[1]);
                    goto LB8;
                }
            }
            sPhotoArchiveSdmc3 = sPhotoArchiveSdmc;
            if (!sPhotoArchiveSdmc3->isMounted() || !nn::fs::isSdmcAvailable() || result == 8 || result == 0xE) result = 5;
        LB8:;
            (((PhotoMpoEncoder*)(PhotoMpoEncoder*)encoder))->PhotoMpoEncoder::~PhotoMpoEncoder();
            return result;
        }
        (((PhotoMpoEncoder*)(PhotoMpoEncoder*)encoder))->PhotoMpoEncoder::~PhotoMpoEncoder();
        error = 2;
    }
    return error;
}

void PhotoWriteParam::setImages(void* imageLeft, void* imageRight, s32 width, s32 height, JpegPixelFormat pixelFormat)
{
    mImageLeft = imageLeft;
    mImageRight = imageRight;
    mWidth = width;
    mHeight = height;
    mPixelFormat = pixelFormat;
}
