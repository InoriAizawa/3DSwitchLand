#include "Library/Layout/LayoutAllocator.hpp"

#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::LayoutAllocator::free(void* ptr)
{
    deleteArray(ptr);
}

al::LayoutAllocator::LayoutAllocator(sead::Heap* heap)
{
    mHeap = heap;
}

void* al::LayoutAllocator::alloc(s32 size, s32 alignment)
{
    s32 allocSize = size;
    sead::Heap* heap = mHeap;
    if (allocSize == 0) allocSize = alignment;
    return allocFromHeap(allocSize, heap, alignment);
}
