#include "Item/KickKoura.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/ReboundVelocity.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void KickKoura::exeWait()
{
    sead::Vector3f reboundWork;
    sead::Vector3f wallNormal;
    sead::Vector3f push;
    sead::Vector3f rebound;
    sead::Vector3f pushWork;
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "Wait");
        al::validateClipping(this);
    }
    if (al::isCollidedWallVelocity(this)) {
        sead::Vector3f* wallNormalPtr = al::getCollidedWallNormal(this);
        f32 normalX = wallNormalPtr->x;
        f32 normalY = wallNormalPtr->y;
        wallNormal.z = wallNormalPtr->z;
        wallNormal.x = normalX;
        wallNormal.y = normalY;
        sead::Vector3f* velocity = &al::getVelocity(this);
        pushWork.setMul(wallNormal, -(velocity->z * wallNormal.z + (velocity->x * wallNormal.x + velocity->y * wallNormal.y)));
        push = pushWork;
        reboundWork.setMul(push, 1.9f);
        rebound = reboundWork;
        al::addVelocity(this, rebound);
    }
    mRotateSpeed *= 0.8f;
    al::scaleVelocityHV(this, 0.8f, 0.995f);
    al::reboundVelocityFromCollision(this, 0.0f, 0.0f, 1.0f);
    if (al::isCollidedGround(this)) return;
    al::addVelocityToGravity(this, 4.0f);
}
