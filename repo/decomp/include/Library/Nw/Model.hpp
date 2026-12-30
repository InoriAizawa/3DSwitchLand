#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/GfxMaterial.hpp"
#include "Library/Nw/MaterialBufferOption.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResVisibilityAnimMember; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class IMaterialActivator; } }
namespace nw { namespace gfx { class Material; } }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class ModelDescription; } }
namespace nw { namespace gfx { class ResMeshNodeVisibility; } }
namespace nw { namespace gfx { class ResModel; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// A scene node with meshes and materials.
// 0x220 bytes, as far as is known
class nw::gfx::Model : public nw::gfx::TransformNode
{
public:
    Model();
    ~Model(); // 002AFFD0
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033CA18 v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 002AE510 v24
    s32 createRenderCallbacks(nw::os::IAllocator* allocator); // 002AE698
    s32 createMaterials(nw::os::IAllocator* allocator); // 002AE8F0
    s32 createMeshes(nw::os::IAllocator* allocator); // 002AEB00
    void bindMaterialAnimTargets(nw::gfx::AnimGroup* animGroup); // 002AED80
    s32 createAnimGroups(nw::os::IAllocator* allocator); // 002AF014
    void destroyMeshes(nw::os::IAllocator* allocator, s32* meshOffsetsBegin, s32* meshOffsetsEnd); // 002AF1B0
    void bindVisibilityAnimTargets(nw::gfx::AnimGroup* animGroup); // 002AF1F8
    void* getVisibilityAnimTarget(nw::anim::ResVisibilityAnimMember** member); // 002AF454
    s32 createMeshNodeVisibilities(nw::os::IAllocator* allocator); // 002AF8C8
    static void addInitializeMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResModel* resource, u32 nodeFlags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup, MaterialBufferOption bufferOption, nw::gfx::Model* sharedMaterialModel, nw::gfx::Model* sharedMeshNodeVisibilityModel); // 002AF590
    static nw::gfx::Model* create(nw::gfx::TransformNode* parent, nw::gfx::ResModel* resource, const nw::gfx::ModelDescription& description, nw::os::IAllocator* allocator); // 002AFBA0

    nw::gfx::AnimGroup* mMaterialAnimGroup; // 148
    s32 mMaterialAnimGroupIndex; // 14C
    nw::gfx::AnimGroup* mVisibilityAnimGroup; // 150
    s32 mVisibilityAnimGroupIndex; // 154
    nw::ut::MoveArray* mPreRenderCallbacks; // 158
    nw::ut::MoveArray* mPostRenderCallbacks; // 15C
    nw::os::IAllocator* mMaterialsAllocator; // 160
    nw::gfx::Material** mMaterialsBegin; // 164
    nw::gfx::Material** mMaterialsEnd; // 168
    u32 mMaterialsCapacity; // 16C
    s32* mMeshOffsetsBegin; // 170
    s32* mMeshOffsetsEnd; // 174
    nw::os::IAllocator* mMeshNodeVisibilitiesAllocator; // 178
    nw::gfx::ResMeshNodeVisibility* mMeshNodeVisibilitiesBegin; // 17C
    nw::gfx::ResMeshNodeVisibility* mMeshNodeVisibilitiesEnd; // 180
    u32 mMeshNodeVisibilitiesCapacity; // 184
    MaterialBufferOption mBufferOption; // 188
    sead::Matrix34f unk18C; // 18C
    sead::Matrix34f mNormalMtx; // 1BC
    nw::gfx::IMaterialActivator* mMaterialActivator; // 1EC
    bool mIsMaterialActivatorOwner; // 1F0
    u8 unk1F1[0x4];
    bool mOriginalIsModelVisible; // 1F5
    bool mIsModelVisible; // 1F6
    u8 mShareFlags; // 1F7
    nw::os::IAllocator* mOriginalMeshVisibilitiesAllocator; // 1F8
    bool* mOriginalMeshVisibilitiesBegin; // 1FC
    bool* mOriginalMeshVisibilitiesEnd; // 200
    u32 mOriginalMeshVisibilitiesCapacity; // 204
    nw::os::IAllocator* mOriginalMeshNodeVisibilitiesAllocator; // 208
    bool* mOriginalMeshNodeVisibilitiesBegin; // 20C
    bool* mOriginalMeshNodeVisibilitiesEnd; // 210
    u32 mOriginalMeshNodeVisibilitiesCapacity; // 214
    nw::gfx::ModelDescription* mModelDescription; // 218
    u8 unk21C[0x4];
};

inline nw::gfx::Model::~Model()
{
    if (((u8)2 & ~mShareFlags) == 0) {
        mMeshNodeVisibilitiesBegin = NULL;
        mMeshNodeVisibilitiesEnd = NULL;
        mMeshNodeVisibilitiesCapacity &= (s32)0xC0000000;
    }
    s32* meshOffsetsBegin = mMeshOffsetsBegin;
    nw::os::IAllocator* allocator = mAllocator;
    if (meshOffsetsBegin != mMeshOffsetsEnd) {
        s32 meshOffsetsBegin2 = *meshOffsetsBegin;
        vcall<void>(allocator, 0xC, (s32)(meshOffsetsBegin2 == 0 ? NULL : (u8*)meshOffsetsBegin + meshOffsetsBegin2));
        vcall<void>(allocator, 0xC, (s32)meshOffsetsBegin);
    }
    nw::ut::MoveArray* preRenderCallbacks = mPreRenderCallbacks;
    if (preRenderCallbacks) {
        void** begin = preRenderCallbacks->mBegin;
        void** end = preRenderCallbacks->mEnd;
        while (begin != end) {
            void* preCallback = *begin;
            s32 v5 = field<s32>(preCallback, 0x4);
            if (v5 != 0) {
                vcall<void>(preCallback, 0x4);
                vcall<void>(v5, 0xC, (s32)preCallback);
            }
            begin = &begin[1];
        }
        void** begin3 = preRenderCallbacks->mBegin;
        preRenderCallbacks->mEnd = begin3;
        nw::os::IAllocator* allocator2 = preRenderCallbacks->mAllocator;
        if (allocator2 && begin3) vcall<void>(allocator2, 0xC, (s32)begin3);
        nw::os::IAllocator* ownerAllocator = preRenderCallbacks->mOwnerAllocator;
        vcall<void>(ownerAllocator, 0xC, (s32)preRenderCallbacks);
        mPreRenderCallbacks = NULL;
    }
    nw::ut::MoveArray* postRenderCallbacks = mPostRenderCallbacks;
    if (postRenderCallbacks) {
        void** begin4 = postRenderCallbacks->mBegin;
        void** end2 = postRenderCallbacks->mEnd;
        while (begin4 != end2) {
            void* postCallback = *begin4;
            s32 v14 = field<s32>(postCallback, 0x4);
            if (v14 != 0) {
                vcall<void>(postCallback, 0x4);
                vcall<void>(v14, 0xC, (s32)postCallback);
            }
            begin4 = &begin4[1];
        }
        void** begin5 = postRenderCallbacks->mBegin;
        postRenderCallbacks->mEnd = begin5;
        nw::os::IAllocator* allocator3 = postRenderCallbacks->mAllocator;
        if (allocator3 && begin5) vcall<void>(allocator3, 0xC, (s32)begin5);
        nw::os::IAllocator* ownerAllocator2 = postRenderCallbacks->mOwnerAllocator;
        vcall<void>(ownerAllocator2, 0xC, (s32)postRenderCallbacks);
        mPostRenderCallbacks = NULL;
    }
    if (((u8)1 & ~mShareFlags) != 0) {
        nw::gfx::Material** materialsBegin = mMaterialsBegin;
        nw::gfx::Material** materialsEnd = mMaterialsEnd;
        while (materialsBegin != materialsEnd) {
            nw::gfx::Material* material = *materialsBegin;
            if (material) {
                vcall<void>(material, 0x0);
                nw::os::IAllocator* allocator4 = material->mAllocator;
                vcall<void>(allocator4, 0xC, (s32)material);
                *materialsBegin = NULL;
            }
            materialsBegin = &materialsBegin[1];
        }
        mMaterialsEnd = mMaterialsBegin;
    }
    nw::gfx::AnimGroup* materialAnimGroup = mMaterialAnimGroup;
    if (materialAnimGroup) {
        vcall<void>(materialAnimGroup, 0x0);
        nw::os::IAllocator* allocator5 = materialAnimGroup->mAllocator;
        vcall<void>(allocator5, 0xC, (s32)materialAnimGroup);
        mMaterialAnimGroup = NULL;
    }
    nw::gfx::AnimGroup* visibilityAnimGroup = mVisibilityAnimGroup;
    if (visibilityAnimGroup) {
        vcall<void>(visibilityAnimGroup, 0x0);
        nw::os::IAllocator* allocator6 = visibilityAnimGroup->mAllocator;
        vcall<void>(allocator6, 0xC, (s32)visibilityAnimGroup);
        mVisibilityAnimGroup = NULL;
    }
    mOriginalMeshNodeVisibilitiesEnd = mOriginalMeshNodeVisibilitiesBegin;
    nw::os::IAllocator* originalMeshNodeVisibilitiesAllocator = mOriginalMeshNodeVisibilitiesAllocator;
    if (originalMeshNodeVisibilitiesAllocator) {
        bool* originalMeshNodeVisibilitiesBegin = mOriginalMeshNodeVisibilitiesBegin;
        if (originalMeshNodeVisibilitiesBegin) vcall<void>(originalMeshNodeVisibilitiesAllocator, 0xC, (s32)originalMeshNodeVisibilitiesBegin);
    }
    mOriginalMeshVisibilitiesEnd = mOriginalMeshVisibilitiesBegin;
    nw::os::IAllocator* originalMeshVisibilitiesAllocator = mOriginalMeshVisibilitiesAllocator;
    if (originalMeshVisibilitiesAllocator) {
        bool* originalMeshVisibilitiesBegin = mOriginalMeshVisibilitiesBegin;
        if (originalMeshVisibilitiesBegin) vcall<void>(originalMeshVisibilitiesAllocator, 0xC, (s32)originalMeshVisibilitiesBegin);
    }
    nw::gfx::IMaterialActivator* materialActivator = mMaterialActivator;
    if (materialActivator && mIsMaterialActivatorOwner) {
        vcall<void>(materialActivator, 0x0);
        s32 v41 = field<s32>(materialActivator, 0x4);
        vcall<void>(v41, 0xC, (s32)materialActivator);
    }
    nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesBegin = mMeshNodeVisibilitiesBegin;
    nw::gfx::ResMeshNodeVisibility* meshNodeVisibilitiesEnd = mMeshNodeVisibilitiesEnd;
    for (s32 i = 1; ((s32)((u8*)meshNodeVisibilitiesEnd + -(s32)meshNodeVisibilitiesBegin) >> 3) + 1 > i; i++) {
    }
    mMeshNodeVisibilitiesEnd = meshNodeVisibilitiesBegin;
    nw::os::IAllocator* meshNodeVisibilitiesAllocator = mMeshNodeVisibilitiesAllocator;
    if (meshNodeVisibilitiesAllocator && meshNodeVisibilitiesBegin) vcall<void>(meshNodeVisibilitiesAllocator, 0xC, (s32)meshNodeVisibilitiesBegin);
    mMaterialsEnd = mMaterialsBegin;
    nw::os::IAllocator* materialsAllocator = mMaterialsAllocator;
    if (materialsAllocator) {
        nw::gfx::Material** materialsBegin3 = mMaterialsBegin;
        if (materialsBegin3) vcall<void>(materialsAllocator, 0xC, (s32)materialsBegin3);
    }
}
