#include "Library/Cfl/CflFileAccessor.hpp"

#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Types.hpp"

s32 cfl::writeFsFile(cfl::FileAccessor* file, void* buffer, s32 size, bool isFlush)
{
    s32 writtenSize;
    s32 writtenSize2;
    if (isFlush) isFlush = true;
    s32 writeResult = file->mFile.tryWrite(&writtenSize, buffer, size, isFlush);
    file->mFileResult = writeResult;
    if ((writeResult >> 0x1F) + 1 != 0) {
        file->mResult = cCflResult_Success;
        writtenSize2 = writtenSize;
    } else {
        file->mResult = cCflResult_FileError;
        writtenSize2 = -0x80;
    }
    file->mDetailResult = writtenSize2;
    return file->mResult;
}

s32 cfl::closeMemoryFile(cfl::MemoryFileAccessor* file)
{
    file->mIsOpen = false;
    file->mResult = cCflResult_Success;
    file->mDetailResult = 0;
    return 0;
}
