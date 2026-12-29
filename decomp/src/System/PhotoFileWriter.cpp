#include "System/PhotoFileWriter.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoError.hpp"
#include "Types.hpp"

bool PhotoFileWriter::write(s32 archiveType, const char16* path, void* data, u32 size)
{
    s32 writtenSize;
    s32 b38[6];
    s32 result2;
    s32 resultModule;
    s32 error;
    s32 result;
    u32 v15;
    s32 v16;
    field<s32>(b38, 0x4) = 0;
    field<s32>(b38, 0x8) = 0;
    field<s32>(b38, 0xC) = 0;
    field<s32>(b38, 0x10) = 0;
    field<s32>(b38, 0x14) = 0;
    s32 v = data_003D7C7C;
    field<s32>(b38, 0x0) = v;
    field<s32>(b38, field<s32>(v, -0x30)) = data_003D7C88;
    nn::fs::checkInitialized();
    s32 createResult = nn::fs::createFile(path, 0, size, 0);
    mResult = createResult;
    if ((s32)((u32)(createResult & 0x3FC00) >> 0xA) == 0x11 && (createResult & 0x3FF) >= 0xB4 && (createResult & 0x3FF) <= 0xC7) {
        s32 deleteError = rp::deletePhotoFile(archiveType, path);
        mError = (PhotoError)deleteError;
        if (deleteError != 0) {
            if ((field<s32>(b38, 0x4) & ~1) == 0) return false;
            goto L2D;
        }
        nn::fs::checkInitialized();
        mResult = nn::fs::createFile(path, 0, size, 0);
    }
    if ((mResult >> 0x1F) + 1 != 0) {
        field<s32>(b38, 0x10) = 0;
        field<s32>(b38, 0x14) = 0;
        field<s32>(b38, 0x8) = 0;
        field<s32>(b38, 0xC) = 0;
        mResult = ((nn::fs::FileBase*)((s32)b38 + 4))->tryOpen(path, 2);
    }
    writtenSize = 0;
    if ((mResult >> 0x1F) + 1 != 0) {
        mResult = ((nn::fs::FileBase*)((s32)b38 + 4))->tryWrite(&writtenSize, data, size, true);
        if ((field<s32>(b38, 0x4) & ~1) != 0) {
            nn::fs::closeFile((void*)(field<s32>(b38, 0x4) & ~1));
            field<s32>(b38, 0x4) = 0;
        }
    }
    result = mResult;
    v15 = result & (s32)0x80000000;
    v16 = 0;
    if ((s32)v15 >= v16) {
        v15 = size;
        v16 = writtenSize;
    }
    if ((s32)v15 == v16) {
        mError = cPhotoError_None;
        if ((field<s32>(b38, 0x4) & ~1) != 0) {
            nn::fs::closeFile((void*)(field<s32>(b38, 0x4) & ~1));
            field<s32>(b38, 0x4) = 0;
        }
        return true;
    }
    if (archiveType == 0) rp::handlePhotoResult(result);
    result2 = mResult;
    resultModule = (u32)(result2 & 0x3FC00) >> 0xA;
    if (resultModule == 0x11 && (result2 & 0x3FF) >= 0x104 && (result2 & 0x3FF) < 0x118) {
        error = 9;
    } else {
        error = resultModule != 0x11 || (result2 & 0x3FF) < 0x82 || (result2 & 0x3FF) > 0xB3 ? (resultModule == 0x11 && (result2 & 0x3FF) >= 0xC8 && (result2 & 0x3FF) <= 0xDB ? 0xA : 5) : 8;
    }
    mError = (PhotoError)error;
    rp::deletePhotoFile(archiveType, path);
    if ((field<s32>(b38, 0x4) & ~1) == 0) return false;
L2D:;
    nn::fs::closeFile((void*)(field<s32>(b38, 0x4) & ~1));
    field<s32>(b38, 0x4) = 0;
    return false;
}

PhotoFileWriter::PhotoFileWriter(PhotoAllocator* allocator)
{
    mAllocator = allocator;
    mError = cPhotoError_NotDone;
    mResult = 0;
}
