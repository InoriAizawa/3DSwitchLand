#include "System/HiddenMiiReaderDestructor.hpp"

#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Types.hpp"

HiddenMiiReader::~HiddenMiiReader()
{
    if (mIsOpen) cfl::closeHiddenDatabase();
    void* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}
