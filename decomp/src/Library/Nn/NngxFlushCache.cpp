#include "Library/Nn/NngxFlushCache.hpp"

#include "Library/Nn/GxlowFlushDataCache.hpp"
#include "Types.hpp"

void nngx::flushCache(void* address, s32 size)
{
    nn::gxlow::CTR::flushDataCache(address, size);
}
