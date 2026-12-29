#include "Item/ItemStateOnGround.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemKillByDeathArea.hpp"
#include "Item/ItemMoveVelocity.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereMoveCheck.hpp"
#include "Library/Collision/SphereMoveHitInfo.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/ItemStateOnGroundNrvLand.hpp"
#include "Library/Nerve/ItemStateOnGroundNrvLandOnParts.hpp"
#include "Library/Nerve/ItemStateOnGroundNrvWait.hpp"
#include "Library/Nerve/ItemStateOnGroundNrvWaitOnParts.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/Triangle.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool ItemStateOnGround::tryConnectRollerCoaster()
{
    s32 hitInfo[27];
    sead::Vector3f offset;
    sead::Vector3f startTrans;
    sead::Vector3f moveVec;
    sead::Vector3f vector;
    new (&((al::SphereMoveHitInfo*)hitInfo)->mTriangle) al::Triangle();
    moveVec.x = 0.0f;
    moveVec.y = -150.0f;
    moveVec.z = 0.0f;
    sead::Vector3f* vector3f = &al::getTrans(mActor);
    offset.x = 0.0f;
    offset.y = 50.0f;
    offset.z = 0.0f;
    vector.setAdd(*vector3f, offset);
    startTrans = vector;
    if (al::checkStrikeSphereMove(((al::SphereMoveHitInfo*)hitInfo), 1, startTrans, moveVec, NULL, NULL, 40.0f) != 0) {
        al::HitSensor* connectedSensor = ((al::SphereMoveHitInfo*)hitInfo)->mTriangle.mCollisionParts->mConnectedSensor;
        if (connectedSensor && al::isSensorHostName(connectedSensor, "BoneRollerCoasterParts")) {
            al::CollisionParts* collisionParts = ((al::SphereMoveHitInfo*)hitInfo)->mTriangle.mCollisionParts;
            mConnectedParts = collisionParts;
            mMtxConnector->init(&collisionParts->mBaseMtx, collisionParts->mBaseInvMtx);
            mConnectedTrans = ((al::SphereMoveHitInfo*)hitInfo)->mHitPosition;
            al::offCollide(mActor);
            al::setVelocityZero(mActor);
            return true;
        }
    }
    mConnectedParts = NULL;
    return false;
}

void ItemStateOnGround::appear()
{
    if (!tryConnectRollerCoaster()) {
        al::setNerve((al::LiveActor*)this, &sItemStateOnGroundNrvLand);
    } else {
        al::setNerve((al::LiveActor*)this, &sItemStateOnGroundNrvLandOnParts);
    }
    al::setVelocityZero(mActor);
    al::invalidateClipping(mActor);
    al::onDrawClipping(mActor);
    mIsDead = false;
}

void al::MtxConnector::init(sead::Matrix34f* parentMtx, const sead::Matrix34f& baseMtx)
{
    if (!parentMtx) {
        copyMatrix(&mBaseMtx, &sIdentityMatrix34);
        mParentMtx = NULL;
        return;
    }
    copyMatrix(&mBaseMtx, (sead::Matrix34f*)&baseMtx);
    mParentMtx = parentMtx;
}

ItemStateOnGround::ItemStateOnGround(al::LiveActor* actor, ItemMoveParam* param)
{
    mActor = actor;
    mConnectedParts = NULL;
    mMoveParam = param;
    mMtxConnector = NULL;
    mConnectedTrans.x = 0.0f;
    mConnectedTrans.y = 0.0f;
    mConnectedTrans.z = 0.0f;
    mMtxConnector = new al::MtxConnector();
    initNerve(&sItemStateOnGroundNrvLand, 0);
}

void ItemStateOnGroundNrvLand::execute(al::NerveKeeper* a1)
{
    ItemStateOnGround* host = (ItemStateOnGround*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "Land");
    rp::killItemByDeathArea(host->mActor);
    if (!al::isActionEnd(host->mActor)) return;
    al::tryStartAction(host->mActor, "Wait");
    al::setNerve((al::LiveActor*)host, &sItemStateOnGroundNrvWait);
}

void ItemStateOnGroundNrvWait::execute(al::NerveKeeper* a1)
{
    ItemStateOnGround* host = (ItemStateOnGround*)a1->mHost;
    f32* p = &host->mMoveParam->mGravityAccel;
    rp::addVelocityFrontAndFall(host->mActor, 0.0f, *p, p[1], p[2]);
    rp::killItemByDeathArea(host->mActor);
}

void ItemStateOnGroundNrvLandOnParts::execute(al::NerveKeeper* a1)
{
    sead::Quatf prevQuat;
    ItemStateOnGround* host = (ItemStateOnGround*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::tryStartAction(host->mActor, "Land");
    if (al::isActionEnd(host->mActor)) {
        al::tryStartAction(host->mActor, "Wait");
        al::setNerve((al::LiveActor*)host, &sItemStateOnGroundNrvWaitOnParts);
    }
    al::setTrans(host->mActor, host->mConnectedTrans);
    sead::Quatf* quatf = &al::getQuat(host->mActor);
    f32 x25 = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    prevQuat.w = quatf->w;
    prevQuat.x = x25;
    prevQuat.y = y;
    prevQuat.z = z;
    al::connectPoseQT(host->mActor, host->mMtxConnector);
    al::setQuat(host->mActor, prevQuat);
}

void ItemStateOnGroundNrvWaitOnParts::execute(al::NerveKeeper* a1)
{
    sead::Quatf prevQuat;
    ItemStateOnGround* host = (ItemStateOnGround*)a1->mHost;
    al::setTrans(host->mActor, host->mConnectedTrans);
    sead::Quatf* quatf = &al::getQuat(host->mActor);
    f32 x5 = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    prevQuat.w = quatf->w;
    prevQuat.x = x5;
    prevQuat.y = y;
    prevQuat.z = z;
    al::connectPoseQT(host->mActor, host->mMtxConnector);
    al::setQuat(host->mActor, prevQuat);
}
