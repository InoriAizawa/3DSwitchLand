#include "Library/Nn/GxlowFlushDataCache.hpp"

#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/GxlowCommands.hpp"
#include "Types.hpp"

extern s32 cFlushProcessHandle;

void nn::gxlow::CTR::flushDataCache(void* address, s32 size)
{
    s32 process = cFlushProcessHandle;
    nn::gxlow::ipcFlushDataCache(nn::gxlow::getSession(), process, address, size);
}
