#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunBoomerangCatchable.hpp"
#include "Boss/PunpunBoomerangParam.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunBoomerangNrvSpin.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void PunpunBoomerang::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    al::setTrans(this, trans);
    al::setVelocity(this, velocity);
    mMoveDir = velocity;
    al::normalize(&mMoveDir);
    f32 x9 = velocity.x;
    f32 y = velocity.y;
    f32 z = velocity.z;
    mSpeed = __builtin_sqrtf(x9 * x9 + y * y + z * z);
    sead::Vector3f* vector3f = &al::getTrans(this);
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    f32 x10 = vector3f->x - playerPos->x;
    f32 x11 = vector3f->y - playerPos->y;
    f32 x12 = vector3f->z - playerPos->z;
    f32 reach = __builtin_sqrtf(x10 * x10 + x11 * x11 + x12 * x12) - 250.0f;
    mReach = reach;
    f32 reachMin = *mParam->mReachMin;
    if (reach < reachMin) reach = reachMin;
    f32 speed = mSpeed;
    mReach = reach;
    mFlyStep = toInt(reach / speed);
    al::onCollide(this);
    al::setNerve(this, &sPunpunBoomerangNrvSpin);
}
