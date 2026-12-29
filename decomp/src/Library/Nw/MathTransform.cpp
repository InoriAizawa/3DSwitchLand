#include "Library/Nw/MathTransform.hpp"

#include "Library/Nw/SinCosSample.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::math::VEC3Transform(sead::Vector3f* out, nn::math::MTX33* mtx, sead::Vector3f* vec)
{
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;
    f32 resultY = mtx->m[3] * x + mtx->m[4] * y + mtx->m[5] * z;
    f32 resultZ = mtx->m[6] * x + mtx->m[7] * y + mtx->m[8] * z;
    out->x = mtx->m[0] * x + mtx->m[1] * y + mtx->m[2] * z;
    out->y = resultY;
    out->z = resultZ;
}

void nw::math::MTX34RotXYZRad(sead::Matrix34f* out, f32 x, f32 y, f32 z)
{
    f32 scaledX = x * 40.743664f;
    f32 scaledZ = z * 40.743664f;
    f32 scaledY = y * 40.743664f;
    f32 indexX = __builtin_fabsf(scaledX);
    s32 isNegativeX = !(scaledX < 0.0f) ? 0 : 1;
    f32 x6 = __builtin_fabsf(scaledY);
    s32 isNegativeY = !(scaledY < 0.0f) ? 0 : 1;
    f32 x7 = __builtin_fabsf(scaledZ);
    s32 isNegativeZ = !(scaledZ < 0.0f) ? 0 : 1;
    while (indexX >= 65536.0f) {
        indexX -= 65536.0f;
    }
    while (x6 >= 65536.0f) {
        x6 -= 65536.0f;
    }
    while (x7 >= 65536.0f) {
        x7 -= 65536.0f;
    }
    nw::math::SinCosSample* sampleX = &sNwSinCosTable[(u8)(u16)toUInt(indexX)];
    f32 x8 = indexX - (f32)(u32)(u16)toUInt(indexX);
    f32 fractionY = x6 - (f32)(u32)(u16)toUInt(x6);
    f32 x10 = x7 - (f32)(u32)(u16)toUInt(x7);
    nw::math::SinCosSample* sampleY = &sNwSinCosTable[(u8)(u16)toUInt(x6)];
    f32 x11 = sampleX->mSin + x8 * sampleX->mSinDelta;
    f32 cosX = sampleX->mCos + x8 * sampleX->mCosDelta;
    nw::math::SinCosSample* sampleZ = &sNwSinCosTable[(u8)(u16)toUInt(x7)];
    f32 sinY = sampleY->mSin + fractionY * sampleY->mSinDelta;
    f32 cosY = sampleY->mCos + fractionY * sampleY->mCosDelta;
    f32 cos = sampleZ->mCos;
    f32 sinZ = sampleZ->mSin + x10 * sampleZ->mSinDelta;
    f32 cosDelta = sampleZ->mCosDelta;
    if (isNegativeX != 0) x11 = -x11;
    f32 cosZ = cos + x10 * cosDelta;
    if (isNegativeY != 0) sinY = -sinY;
    f32 sinXCosY = x11 * cosY;
    if (isNegativeZ != 0) sinZ = -sinZ;
    out->m[0][0] = cosZ * cosY;
    out->m[1][0] = sinZ * cosY;
    out->m[2][1] = sinXCosY;
    out->m[2][2] = cosX * cosY;
    out->m[0][1] = x11 * cosZ * sinY - cosX * sinZ;
    out->m[1][2] = cosX * sinZ * sinY - x11 * cosZ;
    out->m[0][2] = x11 * sinZ + cosX * cosZ * sinY;
    out->m[1][1] = cosX * cosZ + x11 * sinZ * sinY;
    out->m[2][0] = -sinY;
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
}

void nw::math::MTX34ToMTX33(nn::math::MTX33* out, sead::Matrix34f* mtx)
{
    f32 m = mtx->m[0][1];
    f32 m3 = mtx->m[0][2];
    f32 m4 = mtx->m[1][0];
    f32 m5 = mtx->m[1][1];
    f32 m6 = mtx->m[1][2];
    f32 m7 = mtx->m[2][0];
    f32 m8 = mtx->m[2][1];
    f32 m2 = mtx->m[2][2];
    out->m[0] = mtx->m[0][0];
    out->m[1] = m;
    out->m[2] = m3;
    out->m[3] = m4;
    out->m[4] = m5;
    out->m[5] = m6;
    out->m[6] = m7;
    out->m[7] = m8;
    out->m[8] = m2;
}
