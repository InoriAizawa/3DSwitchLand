#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/Light.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AmbientLight; } }
namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace gfx { class SceneNodeDescription; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x17c bytes, as far as is known
class nw::gfx::AmbientLight : public nw::gfx::Light
{
public:
    AmbientLight();
    ~AmbientLight(); // 0029AC7C
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033890C v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 0029A47C v24
    static nw::gfx::AmbientLight* create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 0029AA78
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup); // 0029A960
    s32 createOriginalValue(nw::os::IAllocator* allocator); // 0029A640
    static nw::gfx::AmbientLight* createDynamic(const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 0029A4D4

};
