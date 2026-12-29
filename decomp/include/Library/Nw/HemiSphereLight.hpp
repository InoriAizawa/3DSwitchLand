#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/Light.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class HemiSphereLight; } }
namespace nw { namespace gfx { class ResHemiSphereLight; } }
namespace nw { namespace gfx { class SceneNodeDescription; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x17c bytes, as far as is known
class nw::gfx::HemiSphereLight : public nw::gfx::Light
{
public:
    HemiSphereLight();
    ~HemiSphereLight(); // 002A1958
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338D60 v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 002A14F0 v24
    static nw::gfx::HemiSphereLight* create(nw::gfx::TransformNode* parent, nw::gfx::ResHemiSphereLight* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 002A1754
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResHemiSphereLight* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup); // 002A163C
    s32 createOriginalValue(nw::os::IAllocator* allocator); // 002A1548

};
