#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/Light.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace gfx { class SceneNodeDescription; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace gfx { class VertexLight; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x188 bytes, as far as is known
class nw::gfx::VertexLight : public nw::gfx::Light
{
public:
    VertexLight();
    ~VertexLight(); // 0029A118
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338900 v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 00299C80 v24
    static nw::gfx::VertexLight* create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 00299F04
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup); // 00299DEC
    s32 createOriginalValue(nw::os::IAllocator* allocator); // 00299CD8

    sead::Vector3f mOriginalDirection; // 17C
};
