#include "System/PhotoWriterThread.hpp"

#include "Raw.hpp"
#include "System/PhotoWriterAccess.hpp"
#include "System/PhotoWriterWrite.hpp"
#include "Types.hpp"

void writePhotoOnThread(s32 a0)
{
    PhotoWriter* photoWriter = getPhotoWriter();
    if (!photoWriter) return;
    photoWriter->write();
}

void* nn::fnd::ExpHeapAllocator::alloc(u32 size, s32 alignment)
{
    return mHeap.alloc(size, alignment, 0, 0, false);
}

// The only virtual function of nn::applet's sTerminateHandler: being told is enough, it does nothing itself.
void func_002D3FFC()
{

}

// Nothing to destroy: runs at exit for nn::applet's sTerminateHandler.
void func_002D4000()
{

}

u8 sead::Endian::noSwapU8(u8 value)
{
    return value;
}

u8 sead::Endian::swapU8(u8 value)
{
    return value;
}

u16 sead::Endian::noSwapU16(u16 value)
{
    return value;
}

u32 sead::Endian::noSwapU32(u32 value)
{
    return value;
}

u64 sead::Endian::noSwapU64(u64 value)
{
    return value;
}

u16 sead::Endian::swapU16(u16 value)
{
    return (u16)(value << 8 | value >> 8);
}

u32 sead::Endian::swapU32(u32 value)
{
    return rev(value);
}

u64 sead::Endian::swapU64(u64 value)
{
    return join(rev((s32)(value >> 32)), rev((s32)value));
}
