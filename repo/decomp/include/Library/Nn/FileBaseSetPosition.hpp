#pragma once

#include "Types.hpp"

namespace nn { namespace fs { class FileBase; } }

// An open file and the position in it; the lowest bit of mFile is set while something written has not been flushed.
// 0x14 bytes, as far as is known
class nn::fs::FileBase
{
public:
    s32 tryGetSize(s64* size); // 00287C5C
    s32 tryRead(s32* readSize, void* buffer, u32 size); // 002876EC
    s32 tryWrite(s32* writtenSize, void* buffer, u32 size, bool doesFlush); // 00283E70
    s32 tryOpen(const char16* path, s32 openMode); // 00287CB0
    s32 trySetPosition(s32 unused, u32 positionLow, s32 positionHigh); // 001EE484
    s32 trySetPosition(s32 unused, s32 positionLow, s32 positionHigh, s32 origin); // 0023E480
    s32 tryFlush(); // 001ED390

    s32 mFile; // 0
    u32 mPositionLow; // 4
    s32 mPositionHigh; // 8
    u32 mSizeLow; // C
    s32 mSizeHigh; // 10
};
