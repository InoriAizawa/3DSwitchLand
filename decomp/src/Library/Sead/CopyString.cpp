#include "Library/Sead/CopyString.hpp"

#include "Library/Layout/LayoutStereoCameraMatrix.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/AnimTransform.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 al::getInvalidResult()
{
    return (s32)(s32)0xDFE3FFFF;
}

// A copyLength below 0 stands for the whole text; returns how many characters were copied.
s32 copyString(sead::BufferedSafeString* dst, const sead::SafeString& src, s32 copyLength)
{
    s32 copiedLength;
    if ((u32)(s32)dst == (u32)(s32)&src) {
        copiedLength = 0;
    } else {
        *((char*)dst->mStringTop) = 0;
        copiedLength = dst->copyAt(0, src, copyLength);
    }
    return copiedLength;
}

bool al::tryGetArgS32(s32* arg, const al::ByamlIter& iter, const char* key)
{
    s32 value;
    bool isExist = ((al::ByamlIter&)iter).isValid();
    if (isExist) {
        isExist = ((al::ByamlIter&)iter).tryGetIntByKey(&value, key);
        if (isExist) {
            s32 argValue = value;
            if (argValue != -1) {
                *arg = argValue;
                isExist = true;
            } else {
                isExist = false;
            }
        }
    }
    return isExist;
}

void nn::math::MTX44Mult(sead::Matrix44f* out, sead::Matrix44f* a, sead::Matrix44f* b)
{
    f32 m = b->m[0];
    f32 m2 = b->m[1];
    f32 m3 = b->m[2];
    f32 m4 = b->m[3];
    f32 m5 = b->m[4];
    f32 m6 = b->m[5];
    f32 m7 = b->m[6];
    f32 m8 = b->m[7];
    f32 m9 = a->m[0];
    f32 m10 = a->m[4];
    f32 m11 = a->m[8];
    f32 m12 = a->m[12];
    f32 m13 = a->m[1];
    f32 m14 = a->m[5];
    f32 m15 = b->m[8];
    f32 m16 = b->m[9];
    f32 m17 = b->m[10];
    f32 m18 = b->m[11];
    f32 m19 = a->m[9];
    f32 m20 = a->m[13];
    f32 m21 = a->m[2];
    f32 m22 = a->m[6];
    f32 m23 = b->m[12];
    f32 m24 = b->m[13];
    f32 m25 = b->m[14];
    f32 m26 = b->m[15];
    f32 m27 = a->m[10];
    f32 m28 = a->m[14];
    f32 m29 = a->m[3];
    f32 m30 = a->m[7];
    f32 m31 = a->m[11];
    f32 m32 = a->m[15];
    out->m[0] = m9 * m + m13 * m5 + m21 * m15 + m29 * m23;
    out->m[1] = m9 * m2 + m13 * m6 + m21 * m16 + m29 * m24;
    out->m[2] = m9 * m3 + m13 * m7 + m21 * m17 + m29 * m25;
    out->m[3] = m9 * m4 + m13 * m8 + m21 * m18 + m29 * m26;
    out->m[4] = m10 * m + m14 * m5 + m22 * m15 + m30 * m23;
    out->m[5] = m10 * m2 + m14 * m6 + m22 * m16 + m30 * m24;
    out->m[6] = m10 * m3 + m14 * m7 + m22 * m17 + m30 * m25;
    out->m[7] = m10 * m4 + m14 * m8 + m22 * m18 + m30 * m26;
    out->m[8] = m11 * m + m19 * m5 + m27 * m15 + m31 * m23;
    out->m[9] = m11 * m2 + m19 * m6 + m27 * m16 + m31 * m24;
    out->m[10] = m11 * m3 + m19 * m7 + m27 * m17 + m31 * m25;
    out->m[11] = m11 * m4 + m19 * m8 + m27 * m18 + m31 * m26;
    out->m[12] = m12 * m + m20 * m5 + m28 * m15 + m32 * m23;
    out->m[13] = m12 * m2 + m20 * m6 + m28 * m16 + m32 * m24;
    out->m[14] = m12 * m3 + m20 * m7 + m28 * m17 + m32 * m25;
    out->m[15] = m12 * m4 + m20 * m8 + m28 * m18 + m32 * m26;
}

void nn::math::MTX44Copy(sead::Matrix44f* out, sead::Matrix44f* matrix)
{
    if (matrix == out) return;
    f32 m = matrix->m[1];
    f32 m8 = matrix->m[2];
    f32 m9 = matrix->m[3];
    f32 m10 = matrix->m[4];
    f32 m11 = matrix->m[5];
    f32 m12 = matrix->m[6];
    f32 m13 = matrix->m[7];
    f32 m14 = matrix->m[8];
    f32 m15 = matrix->m[9];
    f32 m2 = matrix->m[10];
    f32 m3 = matrix->m[11];
    f32 m4 = matrix->m[12];
    f32 m5 = matrix->m[13];
    f32 m6 = matrix->m[14];
    f32 m7 = matrix->m[15];
    out->m[0] = matrix->m[0];
    out->m[1] = m;
    out->m[2] = m8;
    out->m[3] = m9;
    out->m[4] = m10;
    out->m[5] = m11;
    out->m[6] = m12;
    out->m[7] = m13;
    out->m[8] = m14;
    out->m[9] = m15;
    out->m[10] = m2;
    out->m[11] = m3;
    out->m[12] = m4;
    out->m[13] = m5;
    out->m[14] = m6;
    out->m[15] = m7;
}

void al::LayoutSystem::resetProjection()
{
    mDrawInfo->setProjectionMtx(mProjection);
}

void nw::lyt::DrawInfo::setProjectionMtx(const sead::Matrix44f& mtx)
{
    nn::math::MTX44Copy(&mProjectionMtx, (sead::Matrix44f*)&mtx);
}

u16 nw::lyt::AnimTransform::getFrameSize()
{
    return mResource->mFrameSize;
}
