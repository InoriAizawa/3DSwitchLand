#include "Library/Collision/ColliderCheckPos.hpp"

#include "Item/Collider.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::Collider::calcCheckPos(sead::Vector3f* position)
{
    f32 x;
    f32 x7;
    sead::Vector3f* transPtr = mTransPtr;
    position->x = transPtr->x;
    f32 y = transPtr->y;
    position->y = y;
    f32 z = transPtr->z;
    position->z = z;
    sead::Vector3f* offset = mOffset;
    if (!offset) {
        sead::Matrix34f* baseMtx = mBaseMtx;
        if (!baseMtx) {
            position->y = y + mOffsetY;
            return;
        }
        position->x = position->x + baseMtx->m[0][1] * mOffsetY;
        position->y = y + mBaseMtx->m[1][1] * mOffsetY;
        position->z = z + mBaseMtx->m[2][1] * mOffsetY;
        return;
    }
    if ((mFlags & 4) != 0) {
        sead::Matrix34f* baseMtx2 = mBaseMtx;
        if (baseMtx2) {
            x = position->x + baseMtx2->m[0][0] * offset->x;
            position->x = x;
            f32 x2 = x + mBaseMtx->m[0][1] * mOffset->y;
            position->x = x2;
            position->x = x2 + mBaseMtx->m[0][2] * mOffset->z;
            f32 x3 = position->y + mBaseMtx->m[1][0] * mOffset->x;
            position->y = x3;
            f32 x4 = x3 + mBaseMtx->m[1][1] * mOffset->y;
            position->y = x4;
            position->y = x4 + mBaseMtx->m[1][2] * mOffset->z;
            f32 x5 = z + mBaseMtx->m[2][0] * mOffset->x;
            position->z = x5;
            f32 x6 = x5 + mBaseMtx->m[2][1] * mOffset->y;
            position->z = x6;
            x7 = x6 + mBaseMtx->m[2][2] * mOffset->z;
            goto L51;
        }
    }
    position->x += offset->x;
    position->y += mOffset->y;
    x7 = z + mOffset->z;
L51:;
    position->z = x7;
}

sead::Vector3f& al::getOnGroundNormal(al::LiveActor* actor, u32 step)
{
    return actor->mCollider->getRecentOnGroundNormal(step);
}
