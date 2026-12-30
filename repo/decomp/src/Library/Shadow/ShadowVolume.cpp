#include "Library/Shadow/ShadowVolume.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::ShadowVolume::control()
{
    sead::Vector3f rotatedFront;
    sead::Vector3f offsetTrans;
    sead::Vector3f vector;
    sead::Vector3f dropDir;
    sead::Vector3f axisY;
    sead::Vector3f axisZ;
    sead::Vector3f offset;
    sead::Vector3f frontDir;
    sead::Vector3f trans;
    sead::Vector3f axisX;
    sead::Matrix34f poseMtx;
    sead::Vector3f scale;
    sead::Vector3f upDir;
    f32 z;
    f32 y;
    scale.x = 0.0f;
    scale.y = 0.0f;
    scale.z = 0.0f;
    calcShadowScale(&scale);
    offset = mOffset;
    sead::Vector3f* scalePtr = mScalePtr;
    if (scalePtr) multiplyComponents(&offset, &offset, scalePtr);
    sead::Matrix34f* baseMtx = mBaseMtx;
    if (!baseMtx) {
        sead::Vector3f* transPtr = mTransPtr;
        if (transPtr) {
            vector.setAdd(*transPtr, offset);
            offsetTrans = vector;
            al::setTrans(this, offsetTrans);
            al::setQuat(this, mRotateQuat);
            al::setScale(this, scale);
        }
    } else {
        axisX.x = baseMtx->m[0][0];
        axisX.y = baseMtx->m[1][0];
        axisX.z = baseMtx->m[2][0];
        sead::Matrix34f* baseMtx2 = mBaseMtx;
        axisY.x = baseMtx2->m[0][1];
        axisY.y = baseMtx2->m[1][1];
        axisY.z = baseMtx2->m[2][1];
        sead::Matrix34f* baseMtx3 = mBaseMtx;
        axisZ.x = baseMtx3->m[0][2];
        axisZ.y = baseMtx3->m[1][2];
        axisZ.z = baseMtx3->m[2][2];
        al::normalizeOrZero(&axisX);
        al::normalizeOrZero(&axisY);
        if (!al::normalizeOrZero(&axisZ)) {
            sead::Matrix34f* baseMtx4 = mBaseMtx;
            trans.x = baseMtx4->m[0][3];
            trans.y = baseMtx4->m[1][3];
            trans.z = baseMtx4->m[2][3];
            trans.setMulAdd(offset.x, axisX, trans);
            trans.setMulAdd(offset.y, axisY, trans);
            trans.setMulAdd(offset.z, axisZ, trans);
            sead::Vector3f* vector3f = &al::getGravity(this);
            f32 x46 = vector3f->x;
            y = vector3f->y;
            dropDir.z = vector3f->z;
            dropDir.x = x46;
            dropDir.y = y;
            s32 v12 = unk78;
            if (v12 != 0) vcall<void>(v12, 0x6C, (s32)&dropDir, (s32)&trans);
            trans.setMulAdd(mDropLength, dropDir, trans);
            if (!al::isParallelDirection(dropDir, axisZ, 0.01f)) {
                frontDir = axisZ;
                if (al::isParallelDirection(frontDir, dropDir, 0.01f)) frontDir = axisY;
                z = frontDir.z;
                f32 x60 = frontDir.x;
                f32 x61 = mRotateQuat.x;
                f32 y2 = frontDir.y;
                f32 w = mRotateQuat.w;
                f32 y3 = mRotateQuat.y;
                f32 z2 = mRotateQuat.z;
                f32 x62 = -(x61 * x60) - y3 * y2 - z2 * z;
                f32 x63 = x61 * y2 - y3 * x60 + w * z;
                f32 x64 = y3 * z - z2 * y2 + w * x60;
                f32 x65 = z2 * x60 - x61 * z + w * y2;
                rotatedFront.x = x64 * w - x65 * z2 + x63 * y3 - x62 * x61;
                rotatedFront.y = x65 * w + x64 * z2 - x63 * x61 - x62 * y3;
                rotatedFront.z = x65 * mRotateQuat.x - x64 * mRotateQuat.y + x63 * mRotateQuat.w - x62 * mRotateQuat.z;
                al::normalizeOrZero(&rotatedFront);
                if (!al::isParallelDirection(rotatedFront, dropDir, 0.01f)) {
                    f32 x73 = -dropDir.z;
                    f32 x74 = -dropDir.y;
                    upDir.x = -dropDir.x;
                    upDir.y = x74;
                    upDir.z = x73;
                    al::makeMtxUpSidePos(&poseMtx, upDir, rotatedFront, trans);
                    al::updatePoseMtx(this, &poseMtx);
                    al::setScale(this, scale);
                }
            }
        }
    }
}
