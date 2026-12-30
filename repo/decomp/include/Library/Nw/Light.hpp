#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class Light; } }
namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// What the fragment, vertex, hemisphere and ambient lights have in common. A dynamic one owns its resource, as the program made it and not a graphics file.
// 0x17c bytes, as far as is known
class nw::gfx::Light : public nw::gfx::TransformNode
{
public:
    Light();
    ~Light(); // 002AE218
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033CA0C v08
    void destroyOriginalValue(); // 00231630
    s32 createAnimGroup(nw::os::IAllocator* allocator); // 00231C50

    void* mOriginalValue; // 148
    nw::math::Transform3 mOriginalTransform; // 14C
    nw::gfx::AnimGroup* mAnimGroup; // 170
    nw::gfx::ResTransformNode* mDynamicResource; // 174
    nw::os::IAllocator* mDynamicResourceAllocator; // 178
};
