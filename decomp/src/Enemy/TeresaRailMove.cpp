#include "Enemy/TeresaRail.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// The eyes follow the player while the player is not behind and at most 1000 units ahead.
void TeresaRail::exeMove()
{
    sead::Vector3f playerLocalPos;
    f32 y;
    if (al::isFirstStep(this)) al::tryStartAction(this, "Wait");
    playerLocalPos = *&sead::Vector3f::zero;
    al::calcTransLocalOffset(&playerLocalPos, this, rp::getPlayerTrans());
    f32 targetOffsetZ = 0.0f;
    f32 z = playerLocalPos.z;
    f32 targetOffsetY = targetOffsetZ;
    if (z >= -80.0f && z <= 1000.0f) {
        f32 depth = z * 0.5f;
        playerLocalPos.z = depth;
        f32 side = playerLocalPos.x;
        y = playerLocalPos.y;
        targetOffsetZ = side / __builtin_sqrtf(side * side + depth * depth) * -10.0f;
        targetOffsetY = y / __builtin_sqrtf(y * y + depth * depth) * 10.0f;
    }
    mEyeOffset.z = targetOffsetZ * 0.05f + mEyeOffset.z * 0.95f;
    mEyeOffset.y = targetOffsetY * 0.05f + mEyeOffset.y * 0.95f;
    al::turnToTarget(this, rp::getPlayerTrans(), 3.0f);
    al::moveSyncRailTurn(this, mMoveSpeed);
}
