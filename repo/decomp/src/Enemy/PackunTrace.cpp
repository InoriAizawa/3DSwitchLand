#include "Enemy/PackunTrace.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/Hoppun.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/PackunTraceNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::CollisionParts* al::getFirstCollisionPartsOnArrow(const sead::Vector3f& start, const sead::Vector3f& arrow, al::CollisionPartsFilterBase* partsFilter, al::TriangleFilterBase* triangleFilter)
{
    al::Triangle triangle;
    al::CollisionParts* collisionParts = (al::CollisionParts*)al::getFirstPolyOnArrow(NULL, &triangle, start, arrow, partsFilter, triangleFilter);
    if (collisionParts) collisionParts = triangle.mCollisionParts;
    return collisionParts;
}

void PackunTrace::initAfterPlacement()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f upDir;
    sead::Vector3f upOffset;
    sead::Vector3f start;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    f32 y;
    upDir.x = 0.0f;
    upDir.y = 1.0f;
    upDir.z = 0.0f;
    al::calcUpDirByQuat(&upDir, this);
    vector.setMul(upDir, -200.0f);
    arrow = vector;
    sead::Vector3f* trans = &al::getTrans(this);
    vector2.setMul(upDir, 50.0f);
    upOffset = vector2;
    vector3.setAdd(*trans, upOffset);
    start = vector3;
    al::attachMtxConnectorToCollision(mMtxConnector, this, start, arrow);
    sead::Vector3f* connectedTrans = &al::getTrans(this);
    f32 x19 = connectedTrans->x;
    y = connectedTrans->y;
    mInitTrans.z = connectedTrans->z;
    mInitTrans.x = x19;
    mInitTrans.y = y;
}

void PackunTrace::init(const al::ActorInitInfo& info)
{
    sead::Vector3f randomDir;
    al::initActorWithArchiveName(this, info, "PackunFlowerTrace", NULL);
    al::initNerve(this, &sPackunTraceNrvWait, 0);
    mMtxConnector = new al::MtxConnector();
    al::getRandomVector(&randomDir, 1.0f);
    al::turnQuatToDirection(this, randomDir, 180.0f);
    makeActorDead();
}

void PackunTrace::appear()
{
    sead::Quatf quat;
    al::LiveActor::appear();
    al::setTrans(this, mInitTrans);
    sead::Quatf* quatf = &al::getQuat(this);
    f32 x9 = quatf->x;
    f32 y = quatf->y;
    f32 z = quatf->z;
    quat.w = quatf->w;
    quat.x = x9;
    quat.y = y;
    quat.z = z;
    al::connectPoseQT(this, mMtxConnector);
    al::setQuat(this, quat);
}

al::MtxConnector::MtxConnector()
{
    nn::math::MTX34Copy(&mBaseMtx, &sIdentityMatrix34);
    mParentMtx = NULL;
}

PackunTrace::PackunTrace(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMtxConnector = NULL;
    mInitTrans.x = 0.0f;
    mInitTrans.y = 0.0f;
    mInitTrans.z = 0.0f;
}

bool al::tryGetArg0(bool* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgBool(arg, *info.mPlacementInfo, "Arg0");
}

bool al::attachMtxConnectorToCollision(al::MtxConnector* connector, al::LiveActor* actor, const sead::Vector3f& start, const sead::Vector3f& arrow)
{
    s32 b18[2];
    field<s32>(b18, 0x0) = (s32)data_003D74A4;
    field<s32>(b18, 0x4) = (s32)actor;
    al::CollisionParts* collisionParts = al::getFirstCollisionPartsOnArrow(start, arrow, (al::CollisionPartsFilterBase*)b18, NULL);
    if (collisionParts) {
        sead::Matrix34f* matrix34f = &collisionParts->mBaseMtx;
        sead::Matrix34f* matrix34f2 = &collisionParts->mBaseInvMtx;
        if (!&collisionParts->mBaseMtx) {
            copyMatrix(&connector->mBaseMtx, &sIdentityMatrix34);
            connector->mParentMtx = NULL;
            return false;
        }
        collisionParts = (al::CollisionParts*)connector;
        copyMatrix((sead::Matrix34f*)collisionParts, matrix34f2);
        connector->mParentMtx = matrix34f;
    }
    return (s32)collisionParts;
}

void PackunTraceNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Quatf quatf;
    PackunTrace* host = (PackunTrace*)a1->mHost;
    al::setTrans(host, host->mInitTrans);
    sead::Quatf* quatf2 = &al::getQuat(host);
    f32 x5 = quatf2->x;
    f32 y = quatf2->y;
    f32 z = quatf2->z;
    quatf.w = quatf2->w;
    quatf.x = x5;
    quatf.y = y;
    quatf.z = z;
    al::connectPoseQT(host, host->mMtxConnector);
    al::setQuat(host, quatf);
}
