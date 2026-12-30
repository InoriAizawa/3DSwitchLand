#pragma once

#include "Library/Nw/MaterialBufferOption.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace gfx { class SceneBuilder; } }
namespace nw { namespace gfx { class SceneNode; } }
namespace nw { namespace gfx { class TransformNode; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0xc bytes, as far as is known
class nw::os::MemorySizeCalculator
{
public:
    u32 mSize; // 0
    s32 mAlignment; // 4
    s32 mMaxAlignment; // 8
};

// Makes the nodes for a branch of a graphics file, or works out how much memory they take.
// 0x28 bytes, as far as is known
class nw::gfx::SceneBuilder
{
public:
    nw::gfx::SceneNode* createNode(nw::os::MemorySizeCalculator* calculator, nw::os::MemorySizeCalculator* deviceCalculator, nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator, bool isRecursive, bool isSizeOnly); // 0023078C
    void createChildren(nw::os::MemorySizeCalculator* calculator, nw::os::MemorySizeCalculator* deviceCalculator, nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator, bool isSizeOnly); // 00338918
    nw::gfx::SceneNode* create(nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator); // 0029BC40

    nw::gfx::ResTransformNode* mResource; // 0
    bool mIsFixedSizeMemory; // 4
    u8 unk5[0x3];
    s32 mMaxChildNum; // 8
    s32 mMaxCallbackNum; // C
    MaterialBufferOption mBufferOption; // 10
    nw::gfx::Model* mSharedMaterialModel; // 14
    nw::gfx::Model* mSharedMeshNodeVisibilityModel; // 18
    s32 mMaxAnimObjectNumPerGroup; // 1C
    s32 mAdditionalParticleSetNum; // 20
    bool mIsAnimationEnabled; // 24
    u8 unk25[0x3];
};

extern nw::ut::internal::RuntimeTypeInfo sSceneNodeTypeInfo;
