#include "Library/System/StreetPassAllocator.hpp"

#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::StreetPassAllocator::free(void* ptr)
{
    operator delete(ptr);
}

void* al::StreetPassAllocator::alloc(u32 size, s32 alignment)
{
    return allocFromHeap(size, mHeap, alignment);
}
