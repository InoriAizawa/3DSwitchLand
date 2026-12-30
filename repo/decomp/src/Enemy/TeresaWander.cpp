#include "Enemy/TeresaWander.hpp"

#include "Enemy/RailPointList.hpp"
#include "Enemy/Teresa.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TeresaNrvFind.hpp"
#include "Library/Nerve/TeresaNrvShyStart.hpp"
#include "Library/Nerve/TeresaNrvTurn.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"

void Teresa::exeWander()
{
    sead::Vector3f playerFrontDir;
    sead::Vector3f wanderVelocity;
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    if (al::isFirstStep(this)) al::tryStartAction(this, "Wait");
    al::calcFrontDirByQuat(&frontDir, this);
    vector.setMul(frontDir, 2.0f);
    wanderVelocity = vector;
    al::setVelocity(this, wanderVelocity);
    sead::Vector3f* vector3f = &al::getTrans(this);
    al::AreaObj* areaObj = al::tryFindAreaObj(mAreaGroup, *vector3f);
    if (areaObj) {
        mArea = areaObj;
        al::tryGetTrans(&mAreaTrans, *areaObj->mPlacementInfo);
    }
    updateVelocity();
    tryStayInArea(mArea);
    if (!rp::isPlayerStatueOnGround()) {
        rp::calcPlayerFrontDir(&playerFrontDir);
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        if (al::isInSightFan(al::getPlayerActor(), *vector3f2, playerFrontDir, 2000.0f, 60.0f, 180.0f)) {
            al::setNerve(this, &sTeresaNrvShyStart);
            return;
        }
    }
    if (isFindPlayer()) {
        al::setNerve(this, &sTeresaNrvFind);
        return;
    }
    if (al::isGreaterStep(this, 0x50)) al::setNerve(this, &sTeresaNrvTurn);
}
