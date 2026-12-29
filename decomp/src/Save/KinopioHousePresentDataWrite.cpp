#include "Save/KinopioHousePresentDataWrite.hpp"

#include "Library/Sead/Stream.hpp"
#include "Types.hpp"

void KinopioHousePresentData::write(sead::Stream* stream)
{
    stream->writeU8((u8)(!mIsRefilled ? mIsEmpty : 1));
    stream->writeU64(*(u64*)&mTime);
}
