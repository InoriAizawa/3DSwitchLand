#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class MatrixPose; } }
namespace nw { namespace gfx { class ResSkeleton; } }
namespace nw { namespace gfx { class SkeletalModel; } }
namespace nw { namespace gfx { class Skeleton; } }
namespace nw { namespace gfx { class TransformPose; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { class MoveArray; } }

// The joints of a model. A pose has an entry for every joint; the original pose is only a pointer to the resource. Every function there is twice, for a skeleton that must not be changed, too.
// 0x1c bytes, as far as is known
class nw::gfx::Skeleton
{
public:
    virtual ~Skeleton(); // 002B36BC v00
    virtual sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo(); // 0033CAE8 v08
    virtual nw::gfx::TransformPose* getLocalTransformPose() = 0; // v0C
    virtual nw::gfx::TransformPose* getConstLocalTransformPose() = 0; // v10
    virtual nw::gfx::TransformPose* getWorldTransformPose() = 0; // v14
    virtual nw::gfx::TransformPose* getConstWorldTransformPose() = 0; // v18
    virtual nw::gfx::MatrixPose* getWorldMatrixPose() = 0; // v1C
    virtual nw::gfx::MatrixPose* getConstWorldMatrixPose() = 0; // v20
    virtual nw::gfx::MatrixPose* getSkinningMatrixPose() = 0; // v24
    virtual nw::gfx::MatrixPose* getConstSkinningMatrixPose() = 0; // v28
    virtual void** getOriginalPose() = 0; // v2C
    virtual void** getConstOriginalPose() = 0; // v30
    void createCallbacks(nw::os::IAllocator* allocator, s32 maxCallbackNum, bool isFixedSizeMemory); // 002B3494

    nw::os::IAllocator* mAllocator; // 4
    nw::gfx::ResSkeleton* mResource; // 8
    nw::gfx::SkeletalModel* mModel; // C
    nw::ut::MoveArray* mPreCalculateCallbacks; // 10
    nw::ut::MoveArray* mPostCalculateCallbacks; // 14
    bool mIsCalculated; // 18
    u8 unk19[0x3];
};
