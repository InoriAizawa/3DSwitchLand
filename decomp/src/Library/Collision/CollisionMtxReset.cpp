#include "Library/Collision/CollisionMtxReset.hpp"

#include "Enemy/BombHei.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void al::resetAllCollisionMtx(al::LiveActor* actor)
{
    sead::Matrix34f matrix;
    al::CollisionParts* collisionParts = actor->mCollisionParts;
    if (collisionParts->mSyncMtx) {
        collisionParts->resetAllMtx();
        return;
    }
    al::makeMtxSRT(&matrix, actor);
    collisionParts->resetAllMtx(matrix);
}

void al::rotateQuatZDirDegree(al::LiveActor* actor, const sead::Quatf& baseQuat, f32 degree)
{
    sead::Quatf rotation;
    sead::Quatf* quat = al::getQuatPtr(actor);
    f32 halfRadian = degree * 0.5f * 0.017453292f;
    f32 cosHalf = cosF(halfRadian);
    f32 sinHalf = sinF(halfRadian);
    rotation.w = cosHalf;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = sinHalf;
    multiplyQuat(quat, (sead::Quatf*)&baseQuat, &rotation);
    sead::normalizeQuat(quat);
}
