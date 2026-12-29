#include "Library/Sead/HeapMgr.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Library/Sead/TickTimeParts.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

extern u8 data_003E260C;

void sead::Arena::initializeArena(u32 size)
{
    data_003E260C = 1;
    mSize = size;
    mStart = (sead::Heap*)nn::os::getDeviceMemoryAddress();
}

void sead::Random::init()
{
    sead::TickTime tick;
    u32 seed = tick.mTickLow;
    s32 x = (s32)((seed ^ seed >> 0x1E) * 0x6C078965) + 1;
    mX = x;
    s32 y = (s32)((x ^ (u32)x >> 0x1E) * 0x6C078965) + 2;
    mY = y;
    s32 z = (s32)((y ^ (u32)y >> 0x1E) * 0x6C078965) + 3;
    mZ = z;
    mW = (s32)((z ^ (u32)z >> 0x1E) * 0x6C078965) + 4;
}
