#include "Library/Save/SaveDataHeader.hpp"
#include "Library/Save/SaveDataSequenceRead.hpp"
#include "Types.hpp"

void al::SaveDataSequenceRead::init(al::SaveDataHeader* buffer, u32 size, u32 version)
{
    mBuffer = buffer;
    mIsBroken = false;
    mSize = size;
    mVersion = version;
}
