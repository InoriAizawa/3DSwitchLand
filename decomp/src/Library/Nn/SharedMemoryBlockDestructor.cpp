#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nn::os::CriticalSection::~CriticalSection()
{

}

nn::os::SharedMemoryBlock* nn::os::SharedMemoryBlock::destructMapped()
{
    s32 v4;
    finalizeMapped();
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mHandle = 0;
    }
    return this;
}
