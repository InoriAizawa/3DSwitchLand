#include "Library/Nw/Sound3DManager.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::Sound3DManager::freeAmbientArg(void* arg)
{
    if (!arg) return;
    mParamPool.free(arg);
}

void* nw::snd::Sound3DManager::allocAmbientArg(u32 size)
{
    if ((s32)size != 0x2C) return NULL;
    void* arg = mParamPool.alloc();
    void* result = NULL;
    if (arg) {
        field<s32>(arg, 0x18) = (s32)result;
        field<s32>(arg, 0x1C) = (s32)result;
        field<s32>(arg, 0x20) = (s32)result;
        field<f32>(arg, 0x24) = 0.5f;
        field<u8>(arg, 0x28) = 1;
        field<u8>(arg, 0x29) = (s32)result;
        result = arg;
    }
    return result;
}
