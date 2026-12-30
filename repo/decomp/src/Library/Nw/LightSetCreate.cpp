#include "Library/Nw/LightSetCreate.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/LightSet.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D8694[];

nw::gfx::LightSet* nw::gfx::LightSet::create(nw::gfx::ResLightSet* resource, nw::os::IAllocator* allocator)
{
    s32 newLights[4];
    s32 oldLights;
    s32 lightSet = vcall<s32>(allocator, 0x8, 128, 4);
    s32 lightNum = resource->mLightNum;
    if (lightSet != 0) {
        field<s32>(lightSet, 0x0) = (s32)data_003D8694;
        field<s32>(lightSet, 0x4) = (s32)allocator;
        field<s32>(lightSet, 0x8) = (s32)resource;
        field<s32>(lightSet, 0xC) = 0;
        field<s32>(lightSet, 0x10) = 0;
        field<s32>(lightSet, 0x14) = 0;
        field<s32>(lightSet, 0x18) = 0;
        field<s32>(lightSet, 0x1C) = 0;
        field<s32>(lightSet, 0x20) = 0;
        field<s32>(lightSet, 0x44) = lightSet + 0x60;
        field<s32>(lightSet, 0x40) = 0;
        field<s32>(lightSet, 0x48) = lightSet + 0x60;
        field<s32>(lightSet, 0x4C) = (s32)(s32)0x80000008;
    }
    s32 v3 = 1;
    s32 v4 = 0;
    if (v3 != v4) {
        v3 = lightNum;
        v4 = 0;
    }
    if (v3 == v4) {
        s32 capacity = field<s32>(newLights, 0xC) & 0 | 0x40000000;
        field<s32>(newLights, 0x4) = 0;
        field<s32>(newLights, 0x0) = (s32)allocator;
        field<s32>(newLights, 0x8) = 0;
        field<s32>(newLights, 0xC) = capacity;
        if (lightSet + 0x14 != (s32)newLights) {
            s32 lightsBegin2 = field<s32>(newLights, 0x4);
            field<s32>(newLights, 0x4) = field<s32>(lightSet, 0x18);
            s32 lightsCapacity2 = field<s32>(newLights, 0xC);
            field<s32>(newLights, 0x8) = field<s32>(lightSet, 0x1C);
            field<s32>(newLights, 0xC) = field<s32>(lightSet, 0x20);
            field<s32>(newLights, 0x0) = field<s32>(lightSet, 0x14);
            field<s32>(lightSet, 0x18) = lightsBegin2;
            field<s32>(lightSet, 0x1C) = 0;
            field<s32>(lightSet, 0x20) = lightsCapacity2;
            field<s32>(lightSet, 0x14) = (s32)allocator;
        }
        field<s32>(newLights, 0x8) = field<s32>(newLights, 0x4);
        if (field<s32>(newLights, 0x0) == 0) return (nw::gfx::LightSet*)lightSet;
        oldLights = field<s32>(newLights, 0x4);
        if (oldLights == 0) return (nw::gfx::LightSet*)lightSet;
    } else {
        s32 lightsMemory = vcall<s32>(allocator, 0x8, lightNum << 2, 4);
        field<s32>(newLights, 0x4) = lightsMemory;
        field<s32>(newLights, 0x8) = lightsMemory;
        s32 capacity2 = (field<s32>(newLights, 0xC) & (s32)0xC0000000 | lightNum) & 0x3FFFFFFF;
        field<s32>(newLights, 0x0) = (s32)allocator;
        field<s32>(newLights, 0xC) = capacity2;
        if (lightSet + 0x14 != (s32)newLights) {
            s32 lightsBegin = field<s32>(newLights, 0x4);
            s32 lightsEnd = field<s32>(newLights, 0x8);
            s32 lightsCapacity = field<s32>(newLights, 0xC);
            field<s32>(newLights, 0x4) = field<s32>(lightSet, 0x18);
            field<s32>(newLights, 0x8) = field<s32>(lightSet, 0x1C);
            field<s32>(newLights, 0xC) = field<s32>(lightSet, 0x20);
            field<s32>(newLights, 0x0) = field<s32>(lightSet, 0x14);
            field<s32>(lightSet, 0x18) = lightsBegin;
            field<s32>(lightSet, 0x1C) = lightsEnd;
            field<s32>(lightSet, 0x20) = lightsCapacity;
            field<s32>(lightSet, 0x14) = (s32)allocator;
        }
        field<s32>(newLights, 0x8) = field<s32>(newLights, 0x4);
        if (field<s32>(newLights, 0x0) == 0) return (nw::gfx::LightSet*)lightSet;
        oldLights = field<s32>(newLights, 0x4);
        if (oldLights == 0) return (nw::gfx::LightSet*)lightSet;
    }
    s32 oldAllocator = field<s32>(newLights, 0x0);
    vcall<void>(oldAllocator, 0xC, oldLights);
    return (nw::gfx::LightSet*)lightSet;
}
