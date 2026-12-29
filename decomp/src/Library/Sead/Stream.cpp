#include "Library/Sead/BinaryStreamFormat.hpp"
#include "Library/Sead/Stream.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::Stream::Stream()
{
    mFormat = NULL;
    mSrc = NULL;
    field<u8>(this, 0xC) = sHostEndian;
}
