#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class Fog; } }
namespace nw { namespace gfx { class ResFog; } }
namespace nw { namespace gfx { class ResFogUpdater; } }
namespace nw { namespace gfx { class ResImageLookupTable; } }
namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace gfx { class SceneNodeDescription; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }
namespace sead { class Matrix44f; }

// Fades what is far away; its lookup table is made from the camera's depth range and a ResFogUpdater.
// 0x16c bytes, as far as is known
class nw::gfx::Fog : public nw::gfx::TransformNode
{
public:
    Fog();
    ~Fog(); // 002A8E74
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033C908 v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 002A8024 v24
    s32 createAnimGroup(nw::os::IAllocator* allocator); // 002A85A4
    void makeLookupTable(nw::gfx::ResImageLookupTable* table, nw::gfx::ResFogUpdater* updater, sead::Matrix44f* inverseProjectionMatrix); // 002A8744
    void update(nw::gfx::Camera* camera); // 002A8D24
    static nw::gfx::Fog* create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 002A8B04
    static nw::gfx::Fog* createDynamic(const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 002A849C
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup); // 002A89CC

    nw::gfx::ResFog* mDynamicResource; // 148
    nw::os::IAllocator* mDynamicResourceAllocator; // 14C
    nw::gfx::ResFogUpdater* mTableValues; // 150
    nw::os::IAllocator* mTableValuesAllocator; // 154
    f32 mNear; // 158
    f32 mFar; // 15C
    f32 mWScale; // 160
    nw::gfx::AnimGroup* mAnimGroup; // 164
    nw::gfx::ResFog* mOriginalValue; // 168
};
