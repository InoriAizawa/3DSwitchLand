#include "Enemy/Utsubo.hpp"
#include "Library/KeyPose/KeyPoseMove.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 Utsubo::calcMoveFrame(const sead::Vector3f& startTrans)
{
    s32 frame = toInt(al::calcKeyMoveMoveTime(mKeyPoseKeeper));
    if (frame <= 0) {
        f32 keySpeed = al::calcKeyMoveSpeed(mKeyPoseKeeper);
        f32 speed = keySpeed;
        al::KeyPoseKeeper* keyPoseKeeper = mKeyPoseKeeper;
        if (keySpeed < 0.0f) speed = 10.0f;
        sead::Vector3f* nextKeyTrans = &al::getNextKeyTrans(keyPoseKeeper);
        f32 diffX = startTrans.x - nextKeyTrans->x;
        f32 diffY = startTrans.y - nextKeyTrans->y;
        f32 diffZ = startTrans.z - nextKeyTrans->z;
        frame = toInt(__builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ) / speed);
        if (frame <= 0) frame = 1;
    }
    return frame;
}
