#include "Library/LiveActor/ActorTurnToTarget.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::isMsg35(u32 msg)
{
    return (s32)msg == 0x23 ? 1 : 0;
}

bool al::moveSyncRailTurn(al::LiveActor* actor, f32 speed)
{
    s32 isTurned = al::moveRailTurn(actor, speed, 0.0f);
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
    return isTurned;
}

bool al::turnToTarget(al::LiveActor* actor, const sead::Vector3f& target, f32 degree)
{
    sead::Vector3f toTarget;
    toTarget.setSub(target, al::getTrans(actor));
    return al::turnQuatToDirectionH(al::getQuatPtr(actor), toTarget, degree);
}

void al::calcTransLocalOffset(sead::Vector3f* offset, al::LiveActor* actor, const sead::Vector3f& trans)
{
    sead::Vector3f diff;
    diff.setSub(trans, actor->mPoseKeeper->mTrans);
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    s32 quat = vcall<s32>(poseKeeper, 0x10);
    f32 quatZ = field<f32>(quat, 0x8);
    f32 diffY = diff.y;
    f32 quatX = field<f32>(quat, 0x0);
    f32 diffX = diff.x;
    f32 quatY = field<f32>(quat, 0x4);
    f32 diffZ = diff.z;
    f32 quatW = field<f32>(quat, 0xC);
    f32 productX = quatZ * diffY - quatY * diffZ + quatW * diffX;
    f32 productW = quatX * diffX + quatY * diffY + quatZ * diffZ;
    f32 productZ = quatY * diffX - quatX * diffY + quatW * diffZ;
    f32 productY = quatX * diffZ - quatZ * diffX + quatW * diffY;
    offset->x = productX * quatW + productY * quatZ - productZ * quatY + productW * quatX;
    offset->y = productY * field<f32>(quat, 0xC) - productX * field<f32>(quat, 0x8) + productZ * field<f32>(quat, 0x0) + productW * field<f32>(quat, 0x4);
    offset->z = productX * field<f32>(quat, 0x4) - productY * field<f32>(quat, 0x0) + productZ * field<f32>(quat, 0xC) + productW * field<f32>(quat, 0x8);
}
