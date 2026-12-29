#pragma once

#include "Library/Nw/MatrixPose.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformPose.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class BasicSkeleton; } }
namespace nw { namespace gfx { class ResSkeleton; } }
namespace nw { namespace os { class IAllocator; } }

// A skeleton with poses of its own; the original pose is the resource.
// 0x60 bytes, as far as is known
class nw::gfx::BasicSkeleton : public nw::gfx::Skeleton
{
public:
    ~BasicSkeleton(); // 002A34CC
    virtual sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo(); // 0033A658 v08
    virtual nw::gfx::TransformPose* getLocalTransformPose(); // 002A2C84 v0C
    virtual nw::gfx::TransformPose* getWorldTransformPose(); // 002A2C8C v14
    virtual nw::gfx::MatrixPose* getWorldMatrixPose(); // 002A2C6C v1C
    virtual nw::gfx::MatrixPose* getConstWorldMatrixPose(); // 0033A650 v20
    virtual nw::gfx::MatrixPose* getSkinningMatrixPose(); // 002A2C7C v24
    virtual void** getOriginalPose(); // 002A2C74 v2C
    static nw::gfx::BasicSkeleton* create(nw::gfx::ResSkeleton* resource, s32 maxCallbackNum, bool isFixedSizeMemory, nw::gfx::TransformPose* localTransformPose, nw::os::IAllocator* allocator); // 002A2C94
    virtual nw::gfx::TransformPose* getConstLocalTransformPose() { return NULL; } // never called: not in the game, v10
    virtual nw::gfx::TransformPose* getConstWorldTransformPose() { return NULL; } // never called: not in the game, v18
    virtual nw::gfx::MatrixPose* getConstSkinningMatrixPose() { return NULL; } // never called: not in the game, v28
    virtual void** getConstOriginalPose() { return NULL; } // never called: not in the game, v30

    nw::gfx::TransformPose mLocalTransformPose; // 1C
    nw::gfx::TransformPose mWorldTransformPose; // 2C
    nw::gfx::MatrixPose mWorldMatrixPose; // 3C
    nw::gfx::MatrixPose mSkinningMatrixPose; // 4C
    nw::gfx::ResSkeleton* mOriginalPose; // 5C
};
