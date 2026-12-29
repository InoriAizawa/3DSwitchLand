#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/GfxMaterial.hpp"
#include "Library/Nw/Model.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class ResSkeletalModel; } }
namespace nw { namespace gfx { class SkeletalModel; } }
namespace nw { namespace gfx { class SkeletalModelDescription; } }
namespace nw { namespace gfx { class Skeleton; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x234 bytes, as far as is known
class nw::gfx::SkeletalModel : public nw::gfx::Model
{
public:
    SkeletalModel();
    ~SkeletalModel(); // 002A073C
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 00338D40 v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 0029FBF4 v24
    s32 createSkeletalAnimGroup(nw::os::IAllocator* allocator); // 0029FC48
    void bindSkeletalAnimTargets(nw::gfx::AnimGroup* animGroup, bool isTargetWorldMatrix); // 00338C10
    static nw::gfx::SkeletalModel* create(const nw::gfx::SkeletalModelDescription& description, nw::gfx::TransformNode* parent, nw::gfx::ResSkeletalModel* resource, nw::os::IAllocator* allocator); // 0029FFF4

    nw::gfx::Skeleton* mSkeleton; // 220
    bool mIsSkeletonOwner; // 224
    u8 unk225[0x3];
    nw::gfx::AnimGroup* mSkeletalAnimGroup; // 228
    s32 mSkeletalAnimGroupIndex; // 22C
    bool mIsSkeletonShared; // 230
    bool mIsAnimTargetWorldMatrix; // 231
    u8 unk232[0x2];
};
