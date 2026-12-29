#include "Boss/KoopaMovePointHolder.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaAttackKind.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

s32 Koopa::getMovePointIndex()
{
    return mMovePointKeeper->mPointIndex;
}

bool Koopa::isThrowBarrelPoint()
{
    KoopaMovePoint* currentPoint = mMovePointKeeper->getCurrentPoint();
    return currentPoint->mAttackKind == cKoopaAttackKind_ThrowBarrel ? 1 : 0;
}

// Turns the direction from the mouth's axis toward the target, but by no more than this angle.
void rp::turnKoopaFireDir(sead::Vector3f* dir, al::LiveActor* koopa, const sead::Vector3f& targetDir, f32 maxDegree)
{
    sead::Vector3f mouthDir;
    sead::Vector3f vector;
    sead::Quatf rotateQuat;
    f32 y;
    f32 z;
    vector = *dir;
    sead::Matrix34f* matrix34f = al::getJointMtxPtr(koopa, "Mouth");
    mouthDir.x = matrix34f->m[0][1];
    mouthDir.y = matrix34f->m[1][1];
    mouthDir.z = matrix34f->m[2][1];
    al::normalize(&mouthDir);
    al::makeQuatRotationLimit(&rotateQuat, mouthDir, targetDir, maxDegree * 0.017453292f);
    f32 x13 = mouthDir.x;
    y = mouthDir.y;
    z = mouthDir.z;
    dir->x = x13;
    dir->y = y;
    dir->z = z;
    f32 y2 = rotateQuat.y;
    f32 x14 = rotateQuat.x;
    f32 z2 = rotateQuat.z;
    f32 w = rotateQuat.w;
    f32 x15 = y2 * z - z2 * y + w * x13;
    f32 x16 = x14 * y - y2 * x13 + w * z;
    f32 x17 = -(x14 * x13) - y2 * y - z2 * z;
    f32 x18 = z2 * x13 - x14 * z + w * y;
    dir->x = x15 * w - x18 * z2 + x16 * y2 - x17 * x14;
    dir->y = x18 * rotateQuat.w + x15 * rotateQuat.z - x16 * rotateQuat.x - x17 * rotateQuat.y;
    dir->z = x18 * rotateQuat.x - x15 * rotateQuat.y + x16 * rotateQuat.w - x17 * rotateQuat.z;
}
