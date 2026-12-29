#include "Player/FootPrintModel.hpp"

#include "Enemy/BombHei.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void FootPrintModel::appear()
{
    al::LiveActor::appear();
    al::CollisionParts* followParts = mFollowParts;
    if (!followParts) {
        al::validateClipping(this);
        return;
    }
    mFollowPartsTrans.x = followParts->mBaseMtx.m[0][3];
    mFollowPartsTrans.y = followParts->mBaseMtx.m[1][3];
    mFollowPartsTrans.z = followParts->mBaseMtx.m[2][3];
    al::invalidateClipping(this);
}

void FootPrintModel::control()
{
    sead::Vector3f followTrans;
    sead::Vector3f move;
    sead::Vector3f moveTmp;
    al::CollisionParts* followParts = mFollowParts;
    if (followParts) {
        followTrans.x = followParts->mBaseMtx.m[0][3];
        followTrans.y = followParts->mBaseMtx.m[1][3];
        followTrans.z = followParts->mBaseMtx.m[2][3];
        sead::Vector3f* trans = al::getTransPtr(this);
        moveTmp.setSub(followTrans, mFollowPartsTrans);
        move = moveTmp;
        trans->setAdd(*trans, move);
        mFollowPartsTrans = followTrans;
    }
}

FootPrintModel::FootPrintModel(const al::ActorInitInfo& info, const char* archiveName, const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mFollowParts = NULL;
    al::initActorWithArchiveName(this, info, archiveName, NULL);
    al::LiveActor::makeActorDead();
}
