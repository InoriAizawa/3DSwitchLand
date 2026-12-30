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
