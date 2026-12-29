#include "MapObj/StickNeedle.hpp"

#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void StickNeedle::initAfterPlacement()
{
    sead::Vector3f arrowTmp;
    sead::Vector3f startPosTmp;
    sead::Vector3f upOffset;
    sead::Vector3f startPos;
    sead::Vector3f arrow;
    sead::Vector3f upDir;
    sead::Vector3f upOffsetTmp;
    mMtxConnector = new al::MtxConnector();
    al::calcUpDirByQuat(&upDir, this);
    sead::Vector3f* trans = &al::getTrans(this);
    upOffsetTmp.setMul(upDir, 50.0f);
    upOffset = upOffsetTmp;
    startPosTmp.setAdd(*trans, upOffset);
    startPos = startPosTmp;
    arrowTmp.setMul(upDir, -150.0f);
    f32 arrowX = arrowTmp.x;
    f32 arrowY = arrowTmp.y;
    f32 arrowZ = arrowTmp.z;
    upOffset.x = arrowX;
    upOffset.y = arrowY;
    upOffset.z = arrowZ;
    arrow.x = arrowX;
    arrow.y = arrowY;
    arrow.z = arrowZ;
    al::attachMtxConnectorToCollision(mMtxConnector, this, startPos, arrow);
    al::getFirstPolyOnArrow(&mFixedTrans, NULL, startPos, arrow, NULL, NULL);
}

void StickNeedle::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    mFixedTrans.z = trans->z;
    mFixedTrans.x = transX;
    mFixedTrans.y = transY;
    sead::Quatf* quat = &al::getQuat(this);
    f32 quatX = quat->x;
    f32 quatY = quat->y;
    f32 quatZ = quat->z;
    mInitQuat.w = quat->w;
    mInitQuat.x = quatX;
    mInitQuat.y = quatY;
    mInitQuat.z = quatZ;
    makeActorAppeared();
    al::tryStartAction(this, "Wait");
}

StickNeedle::StickNeedle(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMtxConnector = NULL;
    mFixedTrans = *&sead::Vector3f::zero;
    f32 x5 = sead::Quatf::unit.x;
    f32 s_00430504 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    mInitQuat.w = flt((s32)data_0043050C);
    mInitQuat.x = x5;
    mInitQuat.y = s_00430504;
    mInitQuat.z = x6;
}

void StickNeedle::control()
{
    al::setTrans(this, mFixedTrans);
    al::updatePoseQuat(this, mInitQuat);
    al::connectPoseQT(this, mMtxConnector);
}

void StickNeedle::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    al::sendMsgEnemyAttack(other, self);
}
