#include "Library/LiveActor/ActorSight.hpp"

#include "Enemy/HitSensor.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__LayoutAppearWaitNrvAppear.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003D60A8[];
extern u8 data_003D60D8[];
extern u8 data_003D60EC[];

al::LayoutAppearWait* al::createLayoutAppearWait(const char* name, const char* archiveName, const al::LayoutInitInfo& info)
{
    void* layout = operator new(0x30);
    if (layout) {
        new (layout) al::LayoutActor(name);
        field<s32>(layout, 0x0) = (s32)data_003D60A8;
        field<s32>(layout, 0x4) = (s32)data_003D60D8;
        field<s32>(layout, 0x8) = (s32)data_003D60EC;
        ((al::LayoutActor*)layout)->initNerve(&sLayoutAppearWaitNrvAppear, 0);
        al::initLayoutActor((al::LayoutActor*)layout, info, archiveName, NULL);
    }
    return (al::LayoutAppearWait*)layout;
}

bool rp::isPlayerInWalkerSight(al::LiveActor* actor, const sead::Vector3f& front, WalkerStateParam* param)
{
    return al::isInSightFan(actor, rp::getPlayerPos(), front, param->mSightDistance, param->mSightDegreeH, param->mSightDegreeV);
}

bool al::isInSightFan(al::LiveActor* actor, const sead::Vector3f& target, const sead::Vector3f& front, f32 distance, f32 degreeH, f32 degreeV)
{
    sead::Vector3f toTarget;
    sead::Vector3f toTargetTmp;
    s32 isInSight;
    sead::Vector3f* trans = &al::getTrans(actor);
    f32 diffX = trans->x - target.x;
    f32 diffY = trans->y - target.y;
    f32 diffZ = trans->z - target.z;
    if (diffX * diffX + diffY * diffY + diffZ * diffZ < distance * distance) {
        sead::Vector3f* gravity = &al::getGravity(actor);
        toTargetTmp.setSub(target, al::getTrans(actor));
        toTarget = toTargetTmp;
        if (al::isInAngleDegreeHV(toTarget, front, *gravity, degreeH, degreeV)) {
            isInSight = 1;
            return isInSight;
        }
    }
    isInSight = 0;
    return isInSight;
}

sead::Vector3f& al::getNextKeyTrans(al::KeyPoseKeeper* keyPoseKeeper)
{
    return keyPoseKeeper->getNextKeyPose()->mTrans;
}

bool al::isSensorCollisionParts(al::HitSensor* sensor)
{
    return sensor->mType == cHitSensorType_CollisionParts ? 1 : 0;
}
