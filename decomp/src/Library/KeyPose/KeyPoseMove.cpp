#include "Library/KeyPose/KeyPoseMove.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

f32 al::calcKeyMoveDistance(al::KeyPoseKeeper* keyPoseKeeper)
{
    al::KeyPose* keyPose = keyPoseKeeper->getCurrentKeyPose();
    sead::Vector3f* vector3f = &keyPoseKeeper->getNextKeyPose()->mTrans;
    f32 distX = keyPose->mTrans.x - vector3f->x;
    f32 distY = keyPose->mTrans.y - vector3f->y;
    f32 x3 = keyPose->mTrans.z - vector3f->z;
    return __builtin_sqrtf(distX * distX + distY * distY + x3 * x3);
}

f32 al::calcKeyMoveSpeed(al::KeyPoseKeeper* keyPoseKeeper)
{
    f32 speedArg;
    speedArg = -1.0f;
    al::KeyPose* currentKeyPose = keyPoseKeeper->getCurrentKeyPose();
    al::tryGetArg0(&speedArg, *currentKeyPose->mPlacementInfo);
    f32 speed = speedArg;
    if (speed < 0.0f) speed = -1.0f;
    return speed;
}

f32 al::calcKeyMoveMoveTime(al::KeyPoseKeeper* keyPoseKeeper)
{
    s32 moveTimeArg;
    moveTimeArg = -1;
    al::KeyPose* currentKeyPose = keyPoseKeeper->getCurrentKeyPose();
    al::tryGetArg1(&moveTimeArg, *currentKeyPose->mPlacementInfo);
    s32 moveTime = moveTimeArg;
    return moveTime >= 0 ? (f32)moveTime : -1.0f;
}
