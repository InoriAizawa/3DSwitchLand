#include "Library/Model/JointControllerCallback.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/MatrixPose.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformPose.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::Matrix34f* al::JointControllerCallback::calcJoint(nw::gfx::Skeleton* skeleton, s32 jointIndex)
{
    nw::gfx::Skeleton* skeleton2 = mSkeleton;
    if (skeleton2 == skeleton) {
        skeleton2 = (nw::gfx::Skeleton*)mController;
        if (skeleton2) {
            nw::gfx::TransformPose* worldTransformPose = skeleton->getWorldTransformPose();
            nw::gfx::CalculatedTransform* calculatedTransform = &worldTransformPose->mBegin[jointIndex];
            void* controller = mController;
            if (vcall<s32>(controller, 0x0, (s32)calculatedTransform, jointIndex) != 0) calculatedTransform->mFlags |= 0x800;
            nw::gfx::TransformPose* localTransformPose = skeleton->getLocalTransformPose();
            nw::gfx::CalculatedTransform* calculatedTransform2 = &localTransformPose->mBegin[jointIndex];
            nw::gfx::MatrixPose* worldMatrixPose = skeleton->getWorldMatrixPose();
            sead::Matrix34f* matrix34f = &worldMatrixPose->mBegin[jointIndex];
            nn::math::MTX34MultScale(matrix34f, &calculatedTransform->mMtx, &calculatedTransform2->mScale);
            return matrix34f;
        }
    }
    return (sead::Matrix34f*)skeleton2;
}

void al::JointControllerCallback::vf04()
{

}

al::JointControllerCallback::JointControllerCallback(nw::os::IAllocator* allocator, nw::gfx::Skeleton* skeleton)
{
    mAllocator = allocator;
    mSkeleton = skeleton;
    mController = NULL;
}
