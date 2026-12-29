#include "System/PhotoFaceList.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/JpegMpoDecoderTag.hpp"
#include "Library/Nn/JpegPixelFormat.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoArchiveInternal.hpp"
#include "System/PhotoArchiveSdmc.hpp"
#include "System/PhotoArchiveTwl.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoDatabaseLoad.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoJpegReader.hpp"
#include "System/PhotoNumberArray.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoTime.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"
#include "Unsorted/PhotoInfoEntry.hpp"

PhotoJpegReader::~PhotoJpegReader()
{
    if (mIsImageOwner && mImage) {
        PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
        nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
        vcall<void>(allocator, 0x4, (s32)mImage);
    }
    mDecoderBody.mIsInitialized = false;
    PhotoAllocator* photoAllocator2 = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator2 = photoAllocator2->mAllocator;
    vcall<void>(allocator2, 0x4, (s32)mWorkBuffer);
    mDecoderBody.mIsInitialized = false;
}

void PhotoInfoEntry::setByPicture(PhotoJpegReader* reader)
{
    nn::fnd::DateTime dateTime;
    if (reader->getDateTime(&dateTime)) {
        mTakenTime.setByDateTime(&dateTime);
    } else {
        PhotoTime::getMin(&mTakenTime);
    }
    PhotoTime now;
    now.setNow();
    mNoteTime = now;
    if (!reader->getMakerNote()) return;

    PhotoMakerNote makerNote;
    memcpy(&makerNote, reader->getMakerNote(), sizeof(PhotoMakerNote));
    PhotoInfo noteInfo;
    noteInfo.clear();
    PhotoTime noteTime;
    noteTime.clear();
    noteTime.setSeconds(0, *(s64*)&makerNote.mTime);
    noteInfo.mNoteTime = noteTime;
    noteInfo.mUniqueId = makerNote.mUniqueId;
    noteInfo.setFlags((u8)makerNote.mFlags);
    func_0021CBC4(&noteInfo, func_00373CC0(&makerNote));
    noteInfo.setCategory(makerNote.getCategory());
    noteInfo.setType((u8)makerNote.mType);
    for (u8 i = 0; i < 4; i++) {
        if (makerNote.mParamMask & 1 << i) noteInfo.setParam(i, makerNote.mParams[i]);
    }
    noteInfo.setUsed(true);

    if (noteInfo.isValidTime()) {
        mNoteTime = noteInfo.mNoteTime;
        mUniqueId = noteInfo.mUniqueId;
        setFlags(noteInfo.getFlags());
        func_0021CBC4(this, func_00374B44(&noteInfo));
        setCategory(noteInfo.getCategory());
        setType(noteInfo.getType());
        for (u8 i = 0; i < 4; i++) {
            if (noteInfo.isParamSet(i)) setParam(i, noteInfo.getParam(i));
        }
    }

    // The photos of the camera application also tell where the faces are.
    u16 header[4];
    if (makerNote.mUniqueId != 0x204 || !reader->getUserData() || reader->getUserDataSize() < sizeof(header)) return;
    copy8Bytes(header, reader->getUserData());
    if (header[0] != 1 || reader->getUserDataSize() != sizeof(PhotoFaceList)) return;
    PhotoFaceList faceList;
    memcpy(&faceList, reader->getUserData(), sizeof(PhotoFaceList));
    for (s32 i = 0; i < 4; i++) {
        if (faceList.getFace(i)->isValid()) memcpy(&mFaces[i], faceList.getFace(i), sizeof(PhotoFace));
    }
}

PhotoJpegReader::PhotoJpegReader(void* data, u32 dataSize)
{
    mDecoder = &mDecoderBody;
    mDecoderBody.mIsInitialized = false;
    mWorkBuffer = NULL;
    mData = data;
    mDataSize = dataSize;
    mMinWidth = 0xA0;
    mMinHeight = 0x78;
    mMaxWidth = 0x400;
    mThumbnailMinWidth = 0;
    mMaxHeight = 0x300;
    mThumbnailMinHeight = 0;
    mThumbnailMaxWidth = 0x140;
    mThumbnailMaxHeight = 0xF0;
    mStride = 0;
    mMaxShrinkShift = 2;
    mThumbnailMaxShrinkShift = 2;
    mIsShrinkEnabled = true;
    mIsThumbnailShrinkEnabled = true;
    mIsImageOwner = true;
    mImage = NULL;
    mImageSize = 0;
    mDecodedSize = 0;
    mPixelFormat = (JpegPixelFormat)9;
    mShrinkShift = 0;
    s32 v = nn::jpeg::JpegMpoDecoder::getWorkBufferSize();
    PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
    void* p = (void*)vcall<s32>(allocator, 0x0, v, 32);
    mWorkBuffer = p;
    mDecoderBody.initialize(p, v);
}

PhotoFace* PhotoFaceList::getFace(s32 index)
{
    return &mFaces[index];
}

void rp::finalizePhotoLibrary()
{
    if (sIsPhotoLibraryInitialized) {
        PhotoArchiveSdmc* sPhotoArchiveSdmc2 = sPhotoArchiveSdmc;
        sPhotoArchiveSdmc2->unmount();
        PhotoArchiveInternal* sPhotoArchiveInternal2 = sPhotoArchiveInternal;
        sPhotoArchiveInternal2->unmount();
        PhotoArchiveTwl* sPhotoArchiveTwl2 = sPhotoArchiveTwl;
        sPhotoArchiveTwl2->unmount();
        PhotoArchiveTwl* sPhotoArchiveTwl3 = sPhotoArchiveTwl;
        if (sPhotoArchiveTwl3) {
            sPhotoArchiveTwl = NULL;
            s32 i = 0;
            PhotoAllocator* sPhotoArchiveTwlAllocator2 = sPhotoArchiveTwlAllocator;
            do {
                PhotoArchiveTwl* photoArchiveTwl = &sPhotoArchiveTwl3[i];
                photoArchiveTwl->~PhotoArchiveTwl();
                i++;
            } while ((u32)(i) < (u32)1);
            nn::fnd::IAllocator* allocator = sPhotoArchiveTwlAllocator2->mAllocator;
            vcall<void>(allocator, 0x4, (s32)sPhotoArchiveTwl3);
        }
        PhotoArchiveInternal* sPhotoArchiveInternal3 = sPhotoArchiveInternal;
        if (sPhotoArchiveInternal3) {
            sPhotoArchiveInternal = NULL;
            s32 j = 0;
            PhotoAllocator* sPhotoArchiveInternalAllocator2 = sPhotoArchiveInternalAllocator;
            do {
                PhotoArchiveInternal* photoArchiveInternal = &sPhotoArchiveInternal3[j];
                photoArchiveInternal->vf00();
                j++;
            } while ((u32)(j) < (u32)1);
            nn::fnd::IAllocator* allocator2 = sPhotoArchiveInternalAllocator2->mAllocator;
            vcall<void>(allocator2, 0x4, (s32)sPhotoArchiveInternal3);
        }
        PhotoArchiveSdmc* sPhotoArchiveSdmc3 = sPhotoArchiveSdmc;
        if (sPhotoArchiveSdmc3) {
            sPhotoArchiveSdmc = NULL;
            s32 k = 0;
            PhotoAllocator* sPhotoArchiveSdmcAllocator2 = sPhotoArchiveSdmcAllocator;
            do {
                PhotoArchiveSdmc* photoArchiveSdmc = &sPhotoArchiveSdmc3[k];
                photoArchiveSdmc->~PhotoArchiveSdmc();
                k++;
            } while ((u32)(k) < (u32)1);
            nn::fnd::IAllocator* allocator3 = sPhotoArchiveSdmcAllocator2->mAllocator;
            vcall<void>(allocator3, 0x4, (s32)sPhotoArchiveSdmc3);
        }
        PhotoDatabase* sPhotoDatabase2 = sPhotoDatabase;
        if (sPhotoDatabase2) {
            sPhotoDatabase = NULL;
            s32 m = 0;
            PhotoAllocator* sPhotoDatabaseAllocator2 = sPhotoDatabaseAllocator;
            do {
                PhotoDatabase* photoDatabase = &sPhotoDatabase2[m];
                photoDatabase->~PhotoDatabase();
                m++;
            } while ((u32)(m) < (u32)1);
            nn::fnd::IAllocator* allocator4 = sPhotoDatabaseAllocator2->mAllocator;
            vcall<void>(allocator4, 0x4, (s32)sPhotoDatabase2);
        }
        rp::clearPhotoAllocators();
        sIsPhotoLibraryInitialized = false;
    }
}

void rp::clearPhotoAllocators()
{
    sPhotoAllocator = NULL;
    sPhotoFileAllocator = NULL;
}

void PhotoTime::setSeconds(s32 unused, s64 seconds)
{
    PhotoTime limit;
    PhotoTime::getMin(&limit);
    if (seconds < (s64)((u64)(u32)limit.mSecondsHigh << 32 | limit.mSecondsLow)) {
        PhotoTime::getMin(&limit);
        *this = limit;
        return;
    }
    PhotoTime::getMax(&limit);
    if (seconds > (s64)((u64)(u32)limit.mSecondsHigh << 32 | limit.mSecondsLow)) {
        PhotoTime::getMax(&limit);
        *this = limit;
        return;
    }
    mSecondsLow = (u32)seconds;
    mSecondsHigh = (s32)(seconds >> 32);
}

bool rp::parsePhotoFileNumber(const char* name, s32* outNumber)
{
    s32 name2 = (s8)*name;
    s32 v = (u32)(name2 - 0x30) > 9 && (u32)(name2 - 0x41) > 0x19 && (u32)(name2 - 0x61) > 0x19 && name2 != 0x5F ? 0 : 1;
    if (v != 0) {
        s32 name3 = (s8)name[1];
        s32 v2 = (u32)(name3 - 0x30) > 9 && (u32)(name3 - 0x41) > 0x19 && (u32)(name3 - 0x61) > 0x19 && name3 != 0x5F ? 0 : 1;
        if (v2 != 0) {
            s32 name4 = (s8)name[2];
            s32 v3 = (u32)(name4 - 0x30) > 9 && (u32)(name4 - 0x41) > 0x19 && (u32)(name4 - 0x61) > 0x19 && name4 != 0x5F ? 0 : 1;
            if (v3 != 0) {
                s32 name5 = (s8)name[3];
                s32 v4 = (u32)(name5 - 0x30) > 9 && (u32)(name5 - 0x41) > 0x19 && (u32)(name5 - 0x61) > 0x19 && name5 != 0x5F ? 0 : 1;
                if (v4 != 0) {
                    s32 number = rp::parsePhotoFileName(name);
                    if ((u32)(number - 1) < 0x270F) {
                        if (outNumber) *outNumber = number;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool rp::parsePhotoDirectoryNumber(const char* name, s32* outNumber)
{
    s32 number = -1;
    s32 name2 = (s8)*name;
    if ((u32)(name2 - 0x30) < 0xA) {
        s32 name3 = (s8)name[1];
        if ((u32)(name3 - 0x30) < 0xA) {
            s32 name4 = (s8)name[2];
            s32 v2 = name3 + (name2 + (name2 - 0x30) * 4 - 0x30) * 2 - 0x30;
            if ((u32)(name4 - 0x30) < 0xA) number = v2 * 0xA + name4 - 0x30;
        }
    }
    if ((u32)(number - 0x64) < 0x384) {
        if (outNumber) *outNumber = number;
        s32 name5 = (s8)name[3];
        s32 v3 = (u32)(name5 - 0x30) > 9 && (u32)(name5 - 0x41) > 0x19 && (u32)(name5 - 0x61) > 0x19 && name5 != 0x5F ? 0 : 1;
        if (v3 != 0) {
            s32 name6 = (s8)name[4];
            s32 v4 = (u32)(name6 - 0x30) > 9 && (u32)(name6 - 0x41) > 0x19 && (u32)(name6 - 0x61) > 0x19 && name6 != 0x5F ? 0 : 1;
            if (v4 != 0) {
                s32 name7 = (s8)name[5];
                s32 v5 = (u32)(name7 - 0x30) > 9 && (u32)(name7 - 0x41) > 0x19 && (u32)(name7 - 0x61) > 0x19 && name7 != 0x5F ? 0 : 1;
                if (v5 != 0) {
                    s32 name8 = (s8)name[6];
                    s32 v6 = (u32)(name8 - 0x30) > 9 && (u32)(name8 - 0x41) > 0x19 && (u32)(name8 - 0x61) > 0x19 && name8 != 0x5F ? 0 : 1;
                    if (v6 != 0) {
                        s32 name9 = (s8)name[7];
                        s32 v7 = (u32)(name9 - 0x30) > 9 && (u32)(name9 - 0x41) > 0x19 && (u32)(name9 - 0x61) > 0x19 && name9 != 0x5F ? 0 : 1;
                        if (v7 != 0) return true;
                    }
                }
            }
        }
    }
    return false;
}

s32 func_00373CC0(PhotoMakerNote* a0)
{
    return (a0->mCategory & 0xF80) >> 7;
}

bool PhotoFace::isValid()
{
    s32 v = unk0 & ~0xFC00;
    if (v == 0 || ((u32)(v - 1) < 0x3E8 && mLeft <= mRight && mTop <= mBottom)) return true;
    return false;
}

bool rp::isValidPhotoExtension(const char* extension)
{
    s32 i = 0;
    do {
        s32 character = (s8)*extension;
        if (character == 0) break;
        s32 isNameCharacter = (u32)(character - 0x30) > 9 && (u32)(character - 0x41) > 0x19 && (u32)(character - 0x61) > 0x19 && character != 0x5F ? 0 : 1;
        if (isNameCharacter == 0) return false;
        i++;
        extension = &extension[1];
    } while (i < 4);
    return true;
}

bool PhotoInfo::isParamSet(s32 index)
{
    s32 v = (mUsedAndFlags & 0x1E00) >> 9 & lsl(1, index);
    if (v != 0) v = 1;
    return v;
}

s32 func_00374B44(PhotoInfo* a0)
{
    return a0->mCategoryAndType & 0x1F;
}

s32 PhotoInfo::getFlags()
{
    return mUsedAndFlags << 0x17 >> 0x18;
}

s32 PhotoInfo::getType()
{
    return (mCategoryAndType & 0x1E00000) >> 0x15;
}

bool PhotoInfo::isValidTime()
{
    if ((s32)(mUsedAndFlags & 1) == 0 || (!mTakenTime.isOutOfRange() && !mNoteTime.isOutOfRange())) return true;
    return false;
}

s32 PhotoInfo::getCategory()
{
    return mCategoryAndType << 0x13 >> 0x18;
}

bool PhotoInfo::isValid()
{
    if ((s32)(mUsedAndFlags & 1) == 0) {
        if ((s32)(mUsedAndFlags & 1) == 0) return true;
    } else {
        s32 v = (s32)this;
        s32 i = 0;
        do {
            s8 character = field<s8>(v, 0x0);
            if (character == 0) break;
            s32 isNameCharacter = (u32)(character - 0x30) > 9 && (u32)(character - 0x41) > 0x19 && (u32)(character - 0x61) > 0x19 && character != 0x5F ? 0 : 1;
            if (isNameCharacter == 0) return false;
            i++;
            v++;
        } while (i < 4);
        bool v4 = rp::parsePhotoFileNumber(&mFileName[0], NULL);
        if (!v4 || !rp::parsePhotoDirectoryNumber(&mDirectoryName[0], NULL)) return false;
        if ((s32)(mUsedAndFlags & 1) == 0) return true;
    }
    bool isOutOfRange = mTakenTime.isOutOfRange();
    if (isOutOfRange || mNoteTime.isOutOfRange()) return false;
    return true;
}

s32 PhotoInfo::getParam(s32 index)
{
    return mParams[index];
}
