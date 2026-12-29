#include "System/PhotoDirectoryName.hpp"

#include "Raw.hpp"
#include "System/PhotoDatabaseCreate.hpp"
#include "System/PhotoFaceList.hpp"
#include "System/PhotoWriteParamSave.hpp"
#include "Types.hpp"

s32 PhotoInfo::getDirectoryNumber()
{
    return rp::parsePhotoDirectoryName(&mDirectoryName[0]);
}

// The three digits at the beginning, or -1.
s32 rp::parsePhotoDirectoryName(const char* name)
{
    s32 number;
    s32 name2 = (s8)*name;
    if ((u32)(name2 - 0x30) < 0xA) {
        s32 name3 = (s8)name[1];
        if ((u32)(name3 - 0x30) < 0xA) {
            s32 name4 = (s8)name[2];
            s32 v = (name2 + (name2 - 0x30) * 4 - 0x30) * 2 + name3 - 0x30;
            if ((u32)(name4 - 0x30) < 0xA) {
                number = name4 + v * 0xA - 0x30;
                return number;
            }
        }
    }
    number = -1;
    return number;
}

s32 rp::calcPhotoNumLeftInSize(s32 archiveType, s64 freeSize, u32 photoSize, bool isTwl)
{
    s32 a3 = (s32)(freeSize >> 32);
    s32 reservedSize = archiveType != 1 ? 0 : 0x96000;
    s32 photoSizeMax = 0;
    s32 freeEntryNum = sPhotoDatabase->calcFreeEntryNum(archiveType);
    s32 v5 = photoSizeMax;
    if (archiveType != 0) {
        if (archiveType == 1) photoSizeMax = 0x96000;
    } else {
        photoSizeMax = !isTwl ? 0x64000 : 0x32000;
    }
    s32 v6 = (s32)((s64)((u64)(u32)photoSize * (u32)(freeEntryNum - 1)));
    s32 photoNum = 0;
    s32 v8 = v5 + (photoSize * (freeEntryNum - 1 >> 0x1F) + (s32)(((s64)((u64)(u32)photoSize * (u32)(freeEntryNum - 1))) >> 32)) + ((u32)(v6 + photoSizeMax) < (u32)photoSizeMax) + v5 + ((u32)(v6 + photoSizeMax + reservedSize) < (u32)reservedSize);
    s32 v9 = v6 + photoSizeMax + reservedSize;
    if (v8 - a3 - (((u32)v9 >= (u32)freeSize) ^ 1) < 0) {
        photoNum = freeEntryNum;
    } else if (a3 - v5 - (((u32)freeSize >= (u32)(photoSizeMax + reservedSize)) ^ 1) >= 0) {
        photoNum = (s32)(join(freeSize - photoSizeMax - reservedSize, a3 - v5 - (((u32)freeSize >= (u32)photoSizeMax) ^ 1) - v5 - (((u32)(freeSize - photoSizeMax) >= (u32)reservedSize) ^ 1)) / join(photoSize, v5)) + 1;
    }
    return photoNum;
}

bool PhotoInfo::isValidDirectoryName()
{
    return rp::parsePhotoDirectoryNumber(&mDirectoryName[0], NULL);
}
