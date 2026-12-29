#include "Library/KeyPose/KeyPoseCurrentTrans.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"

sead::Vector3f& al::getCurrentKeyTrans(al::KeyPoseKeeper* keeper)
{
    return keeper->getCurrentKeyPose()->mTrans;
}
