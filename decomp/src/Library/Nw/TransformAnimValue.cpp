#include "Library/Nw/TransformAnimValue.hpp"

#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/SinCosSample.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::setTransformAnimValue(nw::gfx::CalculatedTransform* target, nw::math::Transform3* value)
{
    target->mScale = value->mScale;
    f32 indexX = value->mRotate.x * 40.743664f;
    f32 indexY = value->mRotate.y * 40.743664f;
    f32 indexZ = value->mRotate.z * 40.743664f;
    f32 positiveIndexX = __builtin_fabsf(indexX);
    s32 isNegativeX = !(indexX < 0.0f) ? 0 : 1;
    f32 positiveIndexY = __builtin_fabsf(indexY);
    s32 isNegativeY = !(indexY < 0.0f) ? 0 : 1;
    f32 positiveIndexZ = __builtin_fabsf(indexZ);
    s32 isNegativeZ = !(indexZ < 0.0f) ? 0 : 1;
    while (positiveIndexX >= 65536.0f) {
        positiveIndexX -= 65536.0f;
    }
    while (positiveIndexY >= 65536.0f) {
        positiveIndexY -= 65536.0f;
    }
    while (positiveIndexZ >= 65536.0f) {
        positiveIndexZ -= 65536.0f;
    }
    nw::math::SinCosSample* sampleX = &sNwSinCosTable[(u8)(u16)toUInt(positiveIndexX)];
    f32 fractionX = positiveIndexX - (f32)(u32)(u16)toUInt(positiveIndexX);
    f32 fractionY = positiveIndexY - (f32)(u32)(u16)toUInt(positiveIndexY);
    f32 fractionZ = positiveIndexZ - (f32)(u32)(u16)toUInt(positiveIndexZ);
    nw::math::SinCosSample* sampleY = &sNwSinCosTable[(u8)(u16)toUInt(positiveIndexY)];
    f32 sinX = sampleX->mSin + fractionX * sampleX->mSinDelta;
    f32 cosX = sampleX->mCos + fractionX * sampleX->mCosDelta;
    nw::math::SinCosSample* sampleZ = &sNwSinCosTable[(u8)(u16)toUInt(positiveIndexZ)];
    f32 sinY = sampleY->mSin + fractionY * sampleY->mSinDelta;
    f32 cosY = sampleY->mCos + fractionY * sampleY->mCosDelta;
    f32 cos = sampleZ->mCos;
    f32 cosDelta = sampleZ->mCosDelta;
    f32 sinZ = sampleZ->mSin + fractionZ * sampleZ->mSinDelta;
    if (isNegativeX != 0) sinX = -sinX;
    f32 cosZ = cos + fractionZ * cosDelta;
    if (isNegativeY != 0) sinY = -sinY;
    f32 sinXCosY = sinX * cosY;
    if (isNegativeZ != 0) sinZ = -sinZ;
    target->mMtx.m[0][0] = cosZ * cosY;
    target->mMtx.m[1][0] = sinZ * cosY;
    target->mMtx.m[2][1] = sinXCosY;
    target->mMtx.m[2][2] = cosX * cosY;
    target->mMtx.m[0][1] = sinX * cosZ * sinY - cosX * sinZ;
    target->mMtx.m[1][2] = cosX * sinZ * sinY - sinX * cosZ;
    target->mMtx.m[0][2] = sinX * sinZ + cosX * cosZ * sinY;
    target->mMtx.m[1][1] = cosX * cosZ + sinX * sinZ * sinY;
    target->mMtx.m[2][0] = -sinY;
    target->mMtx.m[0][3] = 0.0f;
    target->mMtx.m[1][3] = 0.0f;
    target->mMtx.m[2][3] = 0.0f;
    f32 translateY = value->mTranslate.y;
    f32 translateZ = value->mTranslate.z;
    target->mMtx.m[0][3] = value->mTranslate.x;
    target->mMtx.m[1][3] = translateY;
    target->mMtx.m[2][3] = translateZ;
    target->mFlags |= 0x800;
}
