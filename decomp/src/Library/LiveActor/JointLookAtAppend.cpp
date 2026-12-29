#include "Library/LiveActor/JointLookAtAppend.hpp"

#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Shadow/ShadowMaskConeCube.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::appendJointLookAt(al::JointLookAtController* controller, al::LiveActor* actor, const char* jointName, sead::Vector2f* rangeYaw, f32 rate, sead::Vector2f* rangePitch, sead::Vector3f* jointFront, sead::Vector3f* jointUp, const char* baseJointName, sead::Vector3f* baseFront, sead::Vector3f* baseUp)
{
    s32 jointIndex = actor->mModelKeeper->findJointIndex(jointName);
    controller->appendJoint(jointIndex, rangeYaw, rangePitch, rate, jointFront, jointUp, actor->mModelKeeper->getJointMtxPtr(baseJointName), baseFront, baseUp);
}
