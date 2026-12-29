#include "Library/Nn/FileBaseSetPosition.hpp"

#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::fs::FileBase::trySetPosition(s32 unused, u32 positionLow, s32 positionHigh)
{
    s32 fileSize[2];
    s32 newSizeHigh;
    s32 sizeLow;
    s32 result;
    if (positionHigh - ((positionLow >= 0) ^ 1) >= 0) {
        s32 sizeHigh = mSizeHigh;
        u32 v = mSizeLow;
        if (positionHigh - sizeHigh - ((positionLow >= v) ^ 1) >= 0) {
            result = nn::fs::getFileSize((s64*)fileSize, (void*)(mFile & ~1));
            if ((result >> 0x1F) + 1 == 0) {
                mSizeLow = 0;
                mSizeHigh = 0;
            } else {
                copy<2>(&mSizeLow, fileSize);
                sizeLow = field<s32>(fileSize, 0x0);
                newSizeHigh = field<s32>(fileSize, 0x4);
            }
            if ((s32)((u32)result >> 0x1F) != 0) return result;
            if (newSizeHigh - positionHigh - (((u32)sizeLow >= positionLow) ^ 1) < 0) goto L20;
        }
        mPositionLow = positionLow;
        mPositionHigh = positionHigh;
        return 0;
    }
L20:;
    result = (s32)(s32)0xE0E046C1;
    return result;
}
