#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ResSceneEnvironmentSetting; } }
namespace nw { namespace gfx { class SceneEnvironmentSetting; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// What a graphics file says about a scene: its cameras, sets of lights and fogs.
// 0x3c bytes, as far as is known
class nw::gfx::SceneEnvironmentSetting
{
public:
    virtual ~SceneEnvironmentSetting(); // 002A76A4 v00
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033B9AC v08
    static nw::gfx::SceneEnvironmentSetting* create(nw::gfx::ResSceneEnvironmentSetting* resource, s32 unused, nw::os::IAllocator* allocator); // 002A75EC
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResSceneEnvironmentSetting* resource); // 002A6E4C
    void initialize(nw::os::IAllocator* allocator, nw::gfx::ResSceneEnvironmentSetting* resource); // 002A6F90

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ResSceneEnvironmentSetting* mResource; // 8
    nw::os::IAllocator* mLightSetAllocator; // C
    void* mLightSetsBegin; // 10
    void* mLightSetsEnd; // 14
    u32 mLightSetCapacity; // 18
    nw::os::IAllocator* mCameraAllocator; // 1C
    void* mCamerasBegin; // 20
    void* mCamerasEnd; // 24
    u32 mCameraCapacity; // 28
    nw::os::IAllocator* mFogAllocator; // 2C
    void* mFogsBegin; // 30
    void* mFogsEnd; // 34
    u32 mFogCapacity; // 38
};
