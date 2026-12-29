#include "Library/Nn/FsContentArchive.hpp"

#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nn/FsRegisterArchive.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::fs::mountContentArchive(const char* name, s32 mediaType, u32 programIdLow, u32 programIdHigh, s32 contentIndex, s32 maxFileNum, s32 maxDirectoryNum, void* buffer, u32 bufferSize)
{
    void* archive;
    nn::fs::ContentInfo contentInfo;
    contentInfo.mProgramIdLow = programIdLow;
    contentInfo.mProgramIdHigh = programIdHigh;
    field<s32>(&contentInfo, 0x8) = mediaType;
    contentInfo.mContentIndex = contentIndex;
    s32 result = nn::fs::openContentArchive(&archive, &contentInfo, maxFileNum, maxDirectoryNum, buffer, bufferSize, false);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 registerResult = nn::fs::registerArchive(name, archive);
        result = (u32)registerResult >> 0x1F;
        if (result != 0) {
            s32 openedArchive = (s32)archive;
            vcall<void>(openedArchive, 0x28);
            result = registerResult;
        }
    }
    return result;
}
