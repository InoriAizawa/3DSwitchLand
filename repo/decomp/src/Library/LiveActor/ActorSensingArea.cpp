#include "Library/LiveActor/ActorSensingArea.hpp"

#include "Library/Area/AreaObjFind.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::isNearTargetInAngle(al::LiveActor* actor, const sead::Vector3f& targetPos, const sead::Vector3f& dir, f32 distance, f32 angleDegree)
{
    sead::Vector3f dirToTarget;
    sead::Vector3f vector;
    s32 isNear;
    sead::Vector3f* trans = &al::getTrans(actor);
    f32 diffX = trans->x - targetPos.x;
    f32 diffY = trans->y - targetPos.y;
    f32 diffZ = trans->z - targetPos.z;
    if (diffX * diffX + diffY * diffY + diffZ * diffZ < distance * distance) {
        vector.setSub(targetPos, al::getTrans(actor));
        dirToTarget = vector;
        if (al::isNearAngleDegree(dirToTarget, dir, angleDegree)) {
            isNear = 1;
            return isNear;
        }
    }
    isNear = 0;
    return isNear;
}

bool al::isPadHoldDown(s32 port)
{
    return al::isPadHold(port, 0x20000);
}
