#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/ParticleCollection.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::ParticleCollection::~ParticleCollection()
{
    void* deviceBuffer = mDeviceBuffer;
    if (deviceBuffer) {
        nw::os::IAllocator* deviceAllocator = mDeviceAllocator;
        vcall<void>(deviceAllocator, 0xC, (s32)deviceBuffer);
    }
    s32 i = 0;
    s32 v3 = i;
    do {
        s32 v4 = (s32)((u8*)this + i * 12);
        if (field<s32>(v4, 0x10) != 0) field<s32>(v4, 0x10) = v3;
        s32 v5 = (s32)((u8*)this + i * 8);
        i++;
        field<s32>(v5, 0xE4) = v3;
        field<s32>(v5, 0xE8) = v3;
    } while (i < 16);
}
