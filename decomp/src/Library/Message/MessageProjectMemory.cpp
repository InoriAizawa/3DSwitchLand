#include "Library/Message/MessageProjectMemory.hpp"

#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::freeMessageProjectMemory(void* ptr)
{
    deleteArray(ptr);
}

void* al::allocMessageProjectMemory(u32 size)
{
    return allocFromHeap(size, sMessageProjectHeap, 4);
}
