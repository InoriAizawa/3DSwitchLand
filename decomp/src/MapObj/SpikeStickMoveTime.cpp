#include "Library/Cfl/CflShape.hpp"
#include "Library/KeyPose/KeyPoseMove.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoAlbumNrvOpenEnd.hpp"
#include "MapObj/PhotoAlbum.hpp"
#include "MapObj/SpikeStick.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PhotoAlbum::isOpenEnd()
{
    return al::isNerve(this, &sPhotoAlbumNrvOpenEnd);
}

s32 SpikeStick::calcMoveTime(const sead::Vector3f& startTrans)
{
    s32 moveTime = toInt(al::calcKeyMoveMoveTime(mKeyPoseKeeper));
    if (moveTime <= 0) {
        f32 moveSpeed = al::calcKeyMoveSpeed(mKeyPoseKeeper);
        f32 x3 = moveSpeed;
        al::KeyPoseKeeper* keyPoseKeeper = mKeyPoseKeeper;
        if (moveSpeed < 0.0f) x3 = 10.0f;
        sead::Vector3f* nextTrans = &al::getNextKeyTrans(keyPoseKeeper);
        f32 offsetX = startTrans.x - nextTrans->x;
        f32 offsetY = startTrans.y - nextTrans->y;
        f32 offsetZ = startTrans.z - nextTrans->z;
        moveTime = toInt(__builtin_sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ) / x3);
        if (moveTime <= 0) moveTime = 1;
    }
    return moveTime;
}
