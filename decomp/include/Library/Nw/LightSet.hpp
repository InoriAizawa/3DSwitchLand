#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class LightSet; } }
namespace nw { namespace gfx { class ResLightSet; } }
namespace nw { namespace os { class IAllocator; } }

// 0x80 bytes, as far as is known
class nw::gfx::LightSet
{
public:
    virtual ~LightSet(); // 002B1E4C v00
    static nw::gfx::LightSet* create(nw::gfx::ResLightSet* resource, nw::os::IAllocator* allocator); // 002B1C7C

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ResLightSet* mResource; // 8
    s32 mFragmentLightNum; // C
    u8 unk10[0x4];
    nw::os::IAllocator* mLightsAllocator; // 14
    void* mLightsBegin; // 18
    void* mLightsEnd; // 1C
    u32 mLightsCapacity; // 20
    u8 unk24[0x1c];
    nw::os::IAllocator* mFixedLightsAllocator; // 40
    void* mFixedLightsBegin; // 44
    void* mFixedLightsEnd; // 48
    u32 mFixedLightsCapacity; // 4C
    u8 unk50[0x10];
    void* mFixedLights[8]; // 60
};
