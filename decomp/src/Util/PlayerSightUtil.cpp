#include "Util/PlayerSightUtil.hpp"

#include "Library/Area/AreaObjFind.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool rp::isPlayerInSightCone(al::LiveActor* actor, f32 distance, f32 degree)
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    s32 isInCone;
    sead::Vector3f* playerTrans = &rp::tryGetPlayerTrans(actor);
    sead::Vector3f* front = &al::getFront(actor);
    sead::Vector3f* vector3f3 = &al::getTrans(actor);
    f32 diffX = vector3f3->x - playerTrans->x;
    f32 diffY = vector3f3->y - playerTrans->y;
    f32 diffZ = vector3f3->z - playerTrans->z;
    if (diffX * diffX + diffY * diffY + diffZ * diffZ < distance * distance) {
        vector.setSub(*playerTrans, al::getTrans(actor));
        toPlayer = vector;
        if (al::isNearAngleDegree(toPlayer, *front, degree)) {
            isInCone = 1;
            return isInCone;
        }
    }
    isInCone = 0;
    return isInCone;
}
