#include "Library/Nn/RomFsFile.hpp"

#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Nn/ServerFile.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::fs::RomFsFile::destroy()
{
    close();
    mArchive->mFileHeap.free(this);
}

s32 nn::fs::RomFsFile::read(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size)
{
    s32 readSize = size;
    s32 v2 = positionHigh + ((u32)(readSize + positionLow) < (u32)positionLow);
    s32 v3 = mEnd - mStart;
    if (-v2 - (((u32)v3 >= (u32)(readSize + positionLow)) ^ 1) < 0) readSize = mEnd - mStart - positionLow;
    s32 start = mStart;
    nn::fs::ServerFile* storage = mArchive->mStorage;
    return storage->read(outSize, start + positionLow, positionHigh + ((u32)(start + positionLow) < (u32)positionLow), buffer, readSize);
}

s32 nn::fs::RomFsFile::flush()
{
    return (s32)(s32)0xE0C046F8;
}

s32 nn::fs::RomFsFile::write(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed)
{
    return (s32)(s32)0xE0C046F8;
}

void nn::fs::RomFsFile::close()
{

}

s32 nn::fs::RomFsFile::getSize(s64* outSize)
{
    s32 v = mEnd - mStart;
    field<s32>(outSize, 0x4) = 0;
    field<s32>(outSize, 0x0) = v;
    return 0;
}
