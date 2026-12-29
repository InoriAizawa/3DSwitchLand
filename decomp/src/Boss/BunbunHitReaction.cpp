#include "Boss/BunbunHitReaction.hpp"

#include "Boss/Bunbun.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void Bunbun::startReactionFireBall()
{
    startScaleReaction();
    al::startMclAnim(this, "ReactionFireBall");
}

void rp::startWallHitReaction(al::LiveActor* actor, sead::Matrix34f* wallMtx, sead::Matrix34f* sideWallMtx)
{
    sead::Vector3f sideNormal;
    sead::Vector3f sideArrow;
    sead::Vector3f vector5;
    sead::Vector3f sideWallPos;
    sead::Vector3f center;
    sead::Vector3f vector3;
    sead::Vector3f oppositeArrow;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = al::getCollidedWallPos(actor);
    al::makeMtxUpSidePos(wallMtx, sead::Vector3f::ey, *al::getCollidedWallNormal(actor), *vector3f);
    al::startHitReaction(actor, "\225\307\223\226\202\275\202\3501" /* 壁当たり1 */);
    sideArrow = *&sead::Vector3f::ex;
    crossProduct(&vector2, al::getCollidedWallNormal(actor), &sead::Vector3f::ey);
    sideArrow = vector2;
    al::normalizeOrDirZ(&sideArrow);
    sideArrow.setMul(sideArrow, al::getColliderRadius(actor) + 100.0f);
    sead::Vector3f* vector3f2 = &al::getTrans(actor);
    f32 x20 = al::getColliderOffsetY(actor);
    vector3.x = 0.0f;
    vector3.y = x20;
    vector3.z = 0.0f;
    vector5.setAdd(*vector3f2, vector3);
    center = vector5;
    sideWallPos = *&sead::Vector3f::zero;
    if (!al::getFirstPolyOnArrow(&sideWallPos, NULL, center, sideArrow, NULL, NULL)) {
        f32 x29 = -sideArrow.z;
        f32 x30 = -sideArrow.y;
        oppositeArrow.x = -sideArrow.x;
        oppositeArrow.y = x30;
        oppositeArrow.z = x29;
        if (!al::getFirstPolyOnArrow(&sideWallPos, NULL, center, oppositeArrow, NULL, NULL)) return;
    }
    vector.setSub(center, sideWallPos);
    sideNormal = vector;
    al::normalizeOrDirZ(&sideNormal);
    al::makeMtxUpSidePos(sideWallMtx, sead::Vector3f::ey, sideNormal, sideWallPos);
    al::startHitReaction(actor, "\225\307\223\226\202\275\202\3502" /* 壁当たり2 */);
}
