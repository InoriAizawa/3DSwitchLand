#include "Library/Model/JointFunctorCallback.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformPose.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::JointFunctorCallback::updateJoint(nw::gfx::Skeleton* skeleton, s32 jointIndex)
{
    if (mSkeleton != skeleton || !mFunctor) return;
    nw::gfx::TransformPose* mtxArray = skeleton->getLocalTransformPose();
    S_C_003D7148_C* functor = mFunctor;
    vcall<void>(functor, 0x0, (s32)&mtxArray->mBegin[jointIndex], jointIndex);
}

al::JointFunctorCallback::JointFunctorCallback(nw::os::IAllocator* allocator, nw::gfx::Skeleton* skeleton)
{
    mAllocator = allocator;
    mSkeleton = skeleton;
    mFunctor = NULL;
}

void al::JointFunctorCallback::vf04()
{

}
