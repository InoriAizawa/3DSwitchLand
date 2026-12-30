#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimEvaluator; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class Camera; } }
namespace nw { namespace gfx { class ProjectionUpdater; } }
namespace nw { namespace gfx { class ProjectionUpdaterHolder; } }
namespace nw { namespace gfx { class ResCamera; } }
namespace nw { namespace gfx { class ResTransformNode; } }
namespace nw { namespace gfx { class SceneNodeDescription; } }
namespace nw { namespace gfx { class ViewUpdater; } }
namespace nw { namespace gfx { class ViewUpdaterHolder; } }
namespace nw { namespace gfx { class WorldMatrixUpdater; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// This is nw::gfx::Camera: the name stands at the struct that other functions take.
// 0x29c bytes, as far as is known
class nw::gfx::Camera : public nw::gfx::TransformNode
{
public:
    Camera(nw::os::IAllocator* allocator, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, f32 wScale, nw::gfx::ViewUpdaterHolder* viewUpdater, nw::gfx::ProjectionUpdaterHolder* projectionUpdater, bool isResourceOwner); // 002B17E4
    ~Camera(); // 002B18BC
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033CA90 v08
    virtual s32 initialize(nw::os::IAllocator* allocator); // 002B061C v24
    s32 createOriginalValue(nw::os::IAllocator* allocator); // 002B0664
    s32 createAnimGroup(nw::os::IAllocator* allocator); // 002B0D24
    void updateMatrices(); // 00261188
    sead::Vector3f* getUpwardVector(); // 002610E4
    sead::Vector3f* getTargetPosition(); // 00261114
    void getPerspective(f32* fovy, f32* aspect, f32* near, f32* far); // 0033CA24
    void updateWorldMatrix(nw::gfx::WorldMatrixUpdater* updater); // 0026158C
    static nw::gfx::Camera* create(nw::gfx::TransformNode* parent, nw::gfx::ResTransformNode* resource, const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator); // 002B13E0
    static void getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResTransformNode* resource, s32 flags, s32 maxCallbackNum, s32 maxChildNum, s32 maxAnimObjectNumPerGroup); // 002B105C
    bool isAnimCompatible(nw::gfx::AnimEvaluator* evaluator); // 002B12C4
    f32 getFar(); // 0033CA9C
    f32 getNear(); // 0033CABC

    sead::Matrix34f mViewMatrix; // 148
    sead::Matrix34f mInverseViewMatrix; // 178
    sead::Matrix44f mProjectionMatrix; // 1A8
    sead::Matrix44f mInverseProjectionMatrix; // 1E8
    sead::Matrix34f mTextureProjectionMatrix; // 228
    nw::gfx::ViewUpdater* mViewUpdater; // 258
    bool mIsViewUpdaterOwner; // 25C
    u8 unk25D[0x3];
    nw::gfx::ProjectionUpdater* mProjectionUpdater; // 260
    bool mIsProjectionUpdaterOwner; // 264
    u8 unk265[0x3];
    nw::gfx::AnimGroup* mAnimGroup; // 268
    nw::gfx::ResCamera* mOriginalResource; // 26C
    sead::Vector3f mOriginalScale; // 270
    sead::Vector3f mOriginalRotate; // 27C
    sead::Vector3f mOriginalTranslate; // 288
    f32 mWScale; // 294
    bool mIsResourceOwner; // 298
    u8 unk299[0x3];
};
