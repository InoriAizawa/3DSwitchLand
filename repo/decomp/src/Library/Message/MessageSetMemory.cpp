#include "Library/Message/MessageSetMemory.hpp"

#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::freeMessageSetMemory(void* ptr)
{
    deleteArray(ptr);
}

void* al::allocMessageSetMemory(u32 size)
{
    return allocFromHeap(size, sMessageSetHeap, 4);
}
