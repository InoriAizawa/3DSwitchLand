#include "Library/Sead/RamReadStream.hpp"

#include "Library/Sead/BinaryStreamFormat.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Types.hpp"

extern s32 data_003A87C4[];

sead::RamReadStream::RamReadStream(void* buffer, u32 size, s32 mode)
{
    mRamSrc.mPos = 0;
    mRamSrc.mBuffer = (u8*)buffer;
    mRamSrc.mSize = size;
    mSrc = (sead::StreamSrc*)&mRamSrc;
    setMode(mode);
}

void sead::Stream::setMode(s32 mode)
{
    mFormat = (sead::TextStreamFormat*)data_003A87C4[mode];
}
