#include "Library/Math/RotateVec.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nn/NngxTextureUnit.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::setVelocityJump(al::LiveActor* actor, f32 speed)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocity = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    velocity->setMul(al::getGravity(actor), -speed);
}

bool al::rotateVecToVec(sead::Vector3f* out, sead::Vector3f* from, sead::Vector3f* to, f32 degree)
{
    sead::Quatf rotation;
    s32 isReached = al::makeQuatRotationLimit(&rotation, *from, *to, degree * 0.017453292f);
    al::rotateVecByQuat(out, rotation, *from);
    return isReached;
}

f32 acosF(f32 x)
{
    f32 x3;
    f32 x4;
    s32 xBits = bits(x);
    f32 x2 = 0.0f;
    if ((u32)((xBits << 1) + (s32)(s32)0x9A000000) > 0x19000000) {
        if (0x66000000 > (u32)(xBits << 1)) return 1.5707964f;
        if ((u32)(s32)(s32)0xFF000000 < (u32)(xBits << 1)) return x + x;
        setErrno(1);
        return x2 / x2;
    }
    if (0x7E000000 >= (u32)(xBits << 1)) {
        x3 = x * x;
        x4 = 1.5703125f;
        x2 = 0.0004838268f;
    } else {
        x3 = (1.0f - __builtin_fabsf(x)) * 0.5f;
        f32 root = flt(sqrtBits(bits(x3)));
        if ((xBits & (s32)0x80000000) == 0) {
            x4 = x2;
        } else {
            root = -root;
            x4 = 3.140625f;
            x2 = 0.0009676536f;
        }
        x = root * -2.0f;
    }
    return x2 - x - x * x3 * (0.16666673f + x3 * (0.07498761f + x3 * (0.045020215f + x3 * (0.026433362f + x3 * 0.038328305f)))) + x4;
}

bool al::isReverseDirection(const sead::Vector3f& a, const sead::Vector3f& b, f32 tolerance)
{
    if (a.x * b.x + a.y * b.y + a.z * b.z >= 0.0f) return false;
    return al::isParallelDirection(a, b, tolerance);
}

sead::Vector3f& rp::getPuppetFront(PlayerBindPuppet* puppet)
{
    return puppet->getFront();
}
