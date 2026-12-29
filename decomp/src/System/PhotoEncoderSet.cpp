#include "System/PhotoEncoderSet.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "System/PhotoAttribute.hpp"
#include "System/PhotoJpegEncoder.hpp"
#include "System/PhotoJpegReaderMakerNote.hpp"
#include "System/PhotoKey.hpp"
#include "System/PhotoMpoEncoder.hpp"
#include "System/PhotoTime.hpp"
#include "Types.hpp"

PhotoKey::PhotoKey()
{
    mDayAndIndex = 0;
    mFlags = 0;
}

// Halves the size until it fits; returns how often.
s32 rp::calcPhotoShrinkShift(s32* width, s32* height, s32 maxWidth, s32 maxHeight)
{
    s32 width2 = *width;
    s32 height2 = *height;
    s32 i = 0;
    while (*width > maxWidth || *height > maxHeight) {
        i++;
        *width = asr(lsl(1, i) + width2 - 1, i);
        *height = asr(lsl(1, i) + height2 - 1, i);
    }
    return i;
}

bool PhotoJpegEncoder::setMakerNote(void* makerNote)
{
    s32 note[16];
    memcpy(note, makerNote, 64);
    if (field<s32>(note, 0x0) != 0x31534433) return false;
    copy<5>(&mMakerNote, note);
    copy<5>(&mMakerNote.mFlags, (void*)((s32)note + 0x14));
    copy<6>((u8*)this + 0x60, (void*)((s32)note + 0x28));
    return true;
}

bool PhotoMpoEncoder::setMakerNote(void* makerNote)
{
    s32 note[16];
    memcpy(note, makerNote, 64);
    if (field<s32>(note, 0x0) != 0x31534433) return false;
    copy<5>(&mMakerNote, note);
    copy<5>(&mMakerNote.mFlags, (void*)((s32)note + 0x14));
    copy<6>((u8*)this + 0x60, (void*)((s32)note + 0x28));
    return true;
}

void PhotoEncoder::setFirstUserData(void* data, u32 dataSize)
{
    mFirstUserData = data;
    mFirstUserDataSize = dataSize;
}

void PhotoEncoder::setParam(s32 index, s32 param)
{
    mMakerNote.mParams[index] = param;
    mMakerNote.mParamMask |= lsl(1, index);
}

// Five hexadecimal digits.
void rp::formatPhotoUniqueId(const char* outString, s32 maxLength, u32 uniqueId)
{
    ((char*)outString)[4] = (uniqueId & 0xF) > 9 ? (s32)((s32)(uniqueId & 0xF) + 0x57) : (s32)((s32)(uniqueId & 0xF) + 0x30);
    s32 v = uniqueId >> 4 & 0xF;
    s32 v2 = uniqueId >> 4 >> 4;
    ((char*)outString)[3] = (u32)v > 9 ? v + 0x57 : v + 0x30;
    ((char*)outString)[2] = (u32)(v2 & 0xF) > 9 ? (v2 & 0xF) + 0x57 : (v2 & 0xF) + 0x30;
    s32 v3 = (u32)v2 >> 4 & 0xF;
    ((char*)outString)[1] = (u32)v3 > 9 ? v3 + 0x57 : v3 + 0x30;
    s32 v4 = (u32)v2 >> 4 >> 4 & 0xF;
    *((char*)outString) = (u32)v4 > 9 ? v4 + 0x57 : v4 + 0x30;
    ((char*)outString)[5] = 0;
}

void PhotoEncoder::setMakerNoteTime(PhotoTime* time)
{
    mMakerNote.mTime = *time;
}

void PhotoEncoder::setUniqueId(u32 uniqueId)
{
    mMakerNote.mUniqueId = uniqueId;
    mIsUniqueIdSet = true;
}

void PhotoIndexCacheHeader::setArchiveType(s32 archiveType)
{
    if (archiveType == 0 || archiveType == 1) mArchiveType = archiveType;
}

void PhotoAttribute::clearParam(s32 index)
{
    mParamMask &= ~lsl(1, index);
    mParams[index] = 0;
}

void PhotoAttribute::setParam(s32 index, s32 param)
{
    mParamMask |= lsl(1, index);
    mParams[index] = param;
}

void PhotoInfoCacheHeader::setArchiveType(s32 archiveType)
{
    if (archiveType == 0 || archiveType == 1) mArchiveType = archiveType;
}

s32 PhotoStates::calcSize(s32 photoNum)
{
    return photoNum + 7 & ~3;
}

bool PhotoStates::init(PhotoStateTable* table, u32 size, s32 photoNum)
{
    mTable = table;
    mSize = size;
    if (table) {
        if ((s32)size == 0) return true;
    } else if (!table) {
        return true;
    }
    if ((u32)(photoNum + 7 & ~3) > size) return false;
    __aeabi_memclr(table, size);
    PhotoStateTable* table2 = mTable;
    table2->unk2 = 0;
    table2->mPhotoNum = photoNum;
    for (s32 v3 = 0; v3 < photoNum; v3++) {
        mTable->mStates[v3] = 0;
    }
    return true;
}

PhotoStates::PhotoStates()
{
    mTable = NULL;
    mSize = 0;
}
