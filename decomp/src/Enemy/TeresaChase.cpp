#include "Boss/KoopaFunction.hpp"
#include "Enemy/RailPointList.hpp"
#include "Enemy/Teresa.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorSensingArea.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TeresaNrvChaseEnd.hpp"
#include "Library/Nerve/TeresaNrvShyStart.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "MapObj/Grass.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

void Teresa::exeChase()
{
    sead::Vector3f playerFrontDir;
    sead::Vector3f chaseVelocity3;
    sead::Vector3f chaseVelocity2;
    sead::Vector3f vector2;
    sead::Vector3f frontDir;
    sead::Vector3f heightVelocity;
    sead::Vector3f upDir;
    sead::Vector3f chaseVelocity;
    sead::Vector3f vector;
    f32 y;
    if (al::isFirstStep(this)) al::tryStartAction(this, "Chase");
    sead::Vector3f* vector3f = &al::getTrans(this);
    al::AreaObj* areaObj = al::tryFindAreaObj(mAreaGroup, *vector3f);
    if (areaObj) {
        mArea = areaObj;
        al::tryGetTrans(&mAreaTrans, *areaObj->mPlacementInfo);
    }
    al::turnToTarget(this, rp::getPlayerPos(), 3.5f);
    al::calcFrontDirByQuat(&frontDir, this);
    if (al::isNearTargetInAngle(this, rp::getPlayerPos(), frontDir, 2000.0f, 180.0f)) {
        sead::Vector3f* vector3f2 = &al::getVelocity(this);
        f32 x29 = vector3f2->x;
        y = vector3f2->y;
        f32 z = vector3f2->z;
        f32 speed = __builtin_sqrtf(x29 * x29 + y * y + z * z);
        vector.setMul(frontDir, speed + (10.0f - speed) * 0.08f);
        chaseVelocity = vector;
        al::setVelocity(this, chaseVelocity);
    }
    al::calcUpDirByQuat(&upDir, this);
    sead::Vector3f* vector3f3 = &al::getTrans(this);
    chaseVelocity2.setMul(upDir, mInitTrans.y - vector3f3->y);
    vector2 = chaseVelocity2;
    chaseVelocity3.setMul(vector2, 0.005f);
    heightVelocity = chaseVelocity3;
    al::addVelocity(this, heightVelocity);
    updateVelocity();
    if ((!tryStayInArea(mArea) || al::isInAreaObj(mAreaGroup, rp::getPlayerPos())) && al::isNear(this, al::getPlayerActor(), 2000.0f) && !rp::isPlayerStatueOnGround()) {
        if (!rp::isPlayerStatueOnGround()) {
            rp::calcPlayerFrontDir(&playerFrontDir);
            sead::Vector3f* vector3f4 = &al::getTrans(this);
            if (al::isInSightFan(al::getPlayerActor(), *vector3f4, playerFrontDir, 2000.0f, 60.0f, 180.0f)) al::setNerve(this, &sTeresaNrvShyStart);
        }
    } else {
        al::setNerve(this, &sTeresaNrvChaseEnd);
    }
}
