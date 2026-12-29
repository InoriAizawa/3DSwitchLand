#include "Library/LiveActor/LiveActor.hpp"
#include "System/HiddenMiiReaderDestructor.hpp"
#include "Types.hpp"

HiddenMiiReader::HiddenMiiReader()
{
    mIsOpen = false;
    s32 v = (s32)cfl::getHiddenDatabaseBufferSize() + 0x1770;
    mBufferSize = v;
    mBuffer = operator new[](v);
}
