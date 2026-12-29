#include "Library/Math/MatrixCalc.hpp"

#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/Matrix22f.hpp"
#include "Library/Sead/Matrix33f.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::Matrix44f::setRotationTranslation(const sead::Matrix33f& rotation, const sead::Vector3f& translation, const sead::Vector4f& lastRow)
{
    f32 m2 = rotation.m[1];
    f32 m3 = rotation.m[2];
    f32 m4 = rotation.m[3];
    f32 m5 = rotation.m[4];
    f32 m6 = rotation.m[5];
    f32 m8 = rotation.m[6];
    f32 m9 = rotation.m[7];
    f32 m7 = rotation.m[8];
    f32 x = translation.x;
    f32 y = translation.y;
    f32 z = translation.z;
    f32 x2 = lastRow.x;
    f32 y2 = lastRow.y;
    f32 z2 = lastRow.z;
    f32 w = lastRow.w;
    m[0] = rotation.m[0];
    m[1] = m2;
    m[2] = m3;
    m[3] = x;
    m[4] = m4;
    m[5] = m5;
    m[6] = m6;
    m[7] = y;
    m[8] = m8;
    m[9] = m9;
    m[10] = m7;
    m[11] = z;
    m[12] = x2;
    m[13] = y2;
    m[14] = z2;
    m[15] = w;
}

void sead::Matrix22f::setMultiply(const sead::Matrix22f& a, const sead::Matrix22f& b)
{
    f32 m2 = a.m[0];
    f32 m3 = a.m[1];
    f32 m4 = a.m[2];
    f32 m5 = a.m[3];
    f32 m6 = b.m[0];
    f32 m7 = b.m[1];
    f32 m8 = b.m[2];
    f32 m9 = b.m[3];
    m[0] = m2 * m6 + m3 * m8;
    m[1] = m2 * m7 + m3 * m9;
    m[2] = m4 * m6 + m5 * m8;
    m[3] = m4 * m7 + m5 * m9;
}

void sead::Matrix33f::setInverse(const sead::Matrix33f& matrix)
{
    f32 m2 = matrix.m[0];
    f32 m3 = matrix.m[1];
    f32 m4 = matrix.m[2];
    f32 m5 = matrix.m[3];
    f32 m6 = matrix.m[4];
    f32 m7 = matrix.m[5];
    f32 m8 = matrix.m[6];
    f32 m9 = matrix.m[7];
    f32 m10 = matrix.m[8];
    f32 determinant = m2 * m6 * m10 - m8 * m6 * m4 + (m3 * m7 * m8 - m5 * m3 * m10) + (m4 * m5 * m9 - m2 * m9 * m7);
    if (bits(determinant) == (s32)(s32)0x80000000 || bits(determinant) == 0) {
        m[0] = 1.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[3] = 0.0f;
        m[4] = 1.0f;
        m[5] = 0.0f;
        m[6] = 0.0f;
        m[7] = 0.0f;
        m[8] = 1.0f;
        return;
    }
    f32 inverseDeterminant = 1.0f / determinant;
    m[0] = (m6 * m10 - m9 * m7) * inverseDeterminant;
    m[1] = -((m3 * m10 - m9 * m4) * inverseDeterminant);
    m[2] = (m3 * m7 - m6 * m4) * inverseDeterminant;
    m[3] = -((m5 * m10 - m8 * m7) * inverseDeterminant);
    m[4] = (m2 * m10 - m8 * m4) * inverseDeterminant;
    m[5] = -((m2 * m7 - m5 * m4) * inverseDeterminant);
    m[6] = (m5 * m9 - m8 * m6) * inverseDeterminant;
    m[7] = -((m2 * m9 - m8 * m3) * inverseDeterminant);
    m[8] = (m2 * m6 - m5 * m3) * inverseDeterminant;
}

void sead::Matrix33f::setInverseTranspose(const sead::Matrix33f& matrix)
{
    f32 m2 = matrix.m[0];
    f32 m3 = matrix.m[1];
    f32 m4 = matrix.m[2];
    f32 m5 = matrix.m[3];
    f32 m6 = matrix.m[4];
    f32 m7 = matrix.m[5];
    f32 m8 = matrix.m[6];
    f32 m9 = matrix.m[7];
    f32 m10 = matrix.m[8];
    f32 determinant = m2 * m6 * m10 - m8 * m6 * m4 + (m3 * m7 * m8 - m5 * m3 * m10) + (m4 * m5 * m9 - m2 * m9 * m7);
    if (bits(determinant) == (s32)(s32)0x80000000 || bits(determinant) == 0) {
        m[0] = 1.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[3] = 0.0f;
        m[4] = 1.0f;
        m[5] = 0.0f;
        m[6] = 0.0f;
        m[7] = 0.0f;
        m[8] = 1.0f;
        return;
    }
    f32 inverseDeterminant = 1.0f / determinant;
    m[0] = (m6 * m10 - m9 * m7) * inverseDeterminant;
    m[1] = -((m5 * m10 - m8 * m7) * inverseDeterminant);
    m[2] = (m5 * m9 - m8 * m6) * inverseDeterminant;
    m[3] = -((m3 * m10 - m9 * m4) * inverseDeterminant);
    m[4] = (m2 * m10 - m8 * m4) * inverseDeterminant;
    m[5] = -((m2 * m9 - m8 * m3) * inverseDeterminant);
    m[6] = (m3 * m7 - m6 * m4) * inverseDeterminant;
    m[7] = -((m2 * m7 - m5 * m4) * inverseDeterminant);
    m[8] = (m2 * m6 - m5 * m3) * inverseDeterminant;
}

void sead::Matrix33f::setMultiply(const sead::Matrix33f& a, const sead::Matrix33f& b)
{
    f32 m2 = b.m[0];
    f32 m3 = b.m[1];
    f32 m4 = b.m[2];
    f32 m5 = b.m[3];
    f32 m6 = b.m[4];
    f32 m7 = b.m[5];
    f32 m8 = a.m[0];
    f32 m9 = a.m[3];
    f32 m10 = a.m[6];
    f32 m11 = a.m[1];
    f32 m12 = a.m[4];
    f32 m13 = b.m[6];
    f32 m14 = b.m[7];
    f32 m15 = b.m[8];
    f32 m16 = a.m[7];
    f32 m17 = a.m[2];
    f32 m18 = a.m[5];
    f32 m19 = a.m[8];
    m[0] = m2 * m8 + m5 * m11 + m13 * m17;
    m[1] = m3 * m8 + m6 * m11 + m14 * m17;
    m[2] = m4 * m8 + m7 * m11 + m15 * m17;
    m[3] = m2 * m9 + m5 * m12 + m13 * m18;
    m[4] = m3 * m9 + m6 * m12 + m14 * m18;
    m[5] = m4 * m9 + m7 * m12 + m15 * m18;
    m[6] = m2 * m10 + m5 * m16 + m13 * m19;
    m[7] = m3 * m10 + m6 * m16 + m14 * m19;
    m[8] = m4 * m10 + m7 * m16 + m15 * m19;
}

void sead::Matrix33f::setTranspose(const sead::Matrix33f& matrix)
{
    f32 m2 = matrix.m[1];
    f32 m3 = matrix.m[2];
    f32 m4 = matrix.m[3];
    f32 m5 = matrix.m[4];
    f32 m6 = matrix.m[5];
    f32 m7 = matrix.m[6];
    f32 m8 = matrix.m[7];
    f32 m9 = matrix.m[8];
    m[0] = matrix.m[0];
    m[3] = m2;
    m[6] = m3;
    m[1] = m4;
    m[4] = m5;
    m[7] = m6;
    m[2] = m7;
    m[5] = m8;
    m[8] = m9;
}

void sead::Matrix33f::makeZero()
{
    m[0] = 0.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 0.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
}

void invertMatrix(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][0];
    f32 m2 = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m9 = in->m[2][2];
    f32 determinant = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(determinant) == (s32)(s32)0x80000000 || bits(determinant) == 0) {
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[0][3] = 0.0f;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 1.0f;
        out->m[1][2] = 0.0f;
        out->m[1][3] = 0.0f;
        out->m[2][0] = 0.0f;
        out->m[2][1] = 0.0f;
        out->m[2][2] = 1.0f;
        out->m[2][3] = 0.0f;
        return;
    }
    f32 inverseDeterminant = 1.0f / determinant;
    f32 x3 = (m5 * m9 - m8 * m6) * inverseDeterminant;
    f32 x4 = -((m2 * m9 - m8 * m3) * inverseDeterminant);
    f32 x5 = (m2 * m6 - m5 * m3) * inverseDeterminant;
    f32 x6 = -((m4 * m9 - m7 * m6) * inverseDeterminant);
    f32 x7 = (m * m9 - m7 * m3) * inverseDeterminant;
    f32 x8 = -((m * m6 - m4 * m3) * inverseDeterminant);
    f32 x9 = (m4 * m8 - m7 * m5) * inverseDeterminant;
    f32 m10 = in->m[0][3];
    f32 x10 = -((m * m8 - m7 * m2) * inverseDeterminant);
    f32 x11 = (m * m5 - m4 * m2) * inverseDeterminant;
    f32 m11 = in->m[1][3];
    f32 m12 = in->m[2][3];
    out->m[0][0] = x3;
    out->m[0][1] = x4;
    out->m[0][2] = x5;
    out->m[0][3] = -(x3 * m10) - x4 * m11 - x5 * m12;
    out->m[1][0] = x6;
    out->m[1][1] = x7;
    out->m[1][2] = x8;
    out->m[1][3] = -(x6 * m10) - x7 * m11 - x8 * m12;
    out->m[2][0] = x9;
    out->m[2][1] = x10;
    out->m[2][2] = x11;
    out->m[2][3] = -(x9 * m10) - x10 * m11 - x11 * m12;
}

void invertTransposeMatrix(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][0];
    f32 m2 = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m9 = in->m[2][2];
    f32 determinant = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(determinant) == (s32)(s32)0x80000000 || bits(determinant) == 0) {
        out->m[0][0] = 1.0f;
        out->m[0][1] = 0.0f;
        out->m[0][2] = 0.0f;
        out->m[0][3] = 0.0f;
        out->m[1][0] = 0.0f;
        out->m[1][1] = 1.0f;
        out->m[1][2] = 0.0f;
        out->m[1][3] = 0.0f;
        out->m[2][0] = 0.0f;
        out->m[2][1] = 0.0f;
        out->m[2][2] = 1.0f;
        out->m[2][3] = 0.0f;
        return;
    }
    f32 inverseDeterminant = 1.0f / determinant;
    out->m[0][0] = (m5 * m9 - m8 * m6) * inverseDeterminant;
    out->m[0][1] = -((m4 * m9 - m7 * m6) * inverseDeterminant);
    out->m[0][2] = (m4 * m8 - m7 * m5) * inverseDeterminant;
    out->m[0][3] = 0.0f;
    out->m[1][0] = -((m2 * m9 - m8 * m3) * inverseDeterminant);
    out->m[1][1] = (m * m9 - m7 * m3) * inverseDeterminant;
    out->m[1][2] = -((m * m8 - m7 * m2) * inverseDeterminant);
    out->m[1][3] = 0.0f;
    out->m[2][0] = (m2 * m6 - m5 * m3) * inverseDeterminant;
    out->m[2][1] = -((m * m6 - m4 * m3) * inverseDeterminant);
    out->m[2][2] = (m * m5 - m4 * m2) * inverseDeterminant;
    out->m[2][3] = 0.0f;
}

void al::multMtx(sead::Matrix34f* out, const sead::Matrix34f& a, const sead::Matrix34f& b)
{
    f32 m = b.m[0][0];
    f32 m2 = b.m[0][1];
    f32 m3 = b.m[0][2];
    f32 m4 = b.m[0][3];
    f32 m5 = a.m[0][0];
    f32 m6 = a.m[1][0];
    f32 m7 = a.m[2][0];
    f32 m8 = b.m[1][0];
    f32 m9 = b.m[1][1];
    f32 m10 = b.m[1][2];
    f32 m11 = b.m[1][3];
    f32 m12 = a.m[0][1];
    f32 m13 = b.m[2][0];
    f32 m14 = b.m[2][1];
    f32 m15 = b.m[2][2];
    f32 m16 = b.m[2][3];
    f32 m17 = a.m[1][1];
    f32 m18 = a.m[2][1];
    f32 m19 = a.m[0][2];
    f32 m20 = a.m[1][2];
    f32 x = a.m[0][3] + m4 * m5 + m11 * m12 + m16 * m19;
    f32 m21 = a.m[2][2];
    f32 x2 = a.m[1][3] + m4 * m6 + m11 * m17 + m16 * m20;
    f32 x3 = a.m[2][3] + m4 * m7 + m11 * m18 + m16 * m21;
    out->m[0][0] = m * m5 + m8 * m12 + m13 * m19;
    out->m[0][1] = m2 * m5 + m9 * m12 + m14 * m19;
    out->m[0][2] = m3 * m5 + m10 * m12 + m15 * m19;
    out->m[0][3] = x;
    out->m[1][0] = m * m6 + m8 * m17 + m13 * m20;
    out->m[1][1] = m2 * m6 + m9 * m17 + m14 * m20;
    out->m[1][2] = m3 * m6 + m10 * m17 + m15 * m20;
    out->m[1][3] = x2;
    out->m[2][0] = m * m7 + m8 * m18 + m13 * m21;
    out->m[2][1] = m2 * m7 + m9 * m18 + m14 * m21;
    out->m[2][2] = m3 * m7 + m10 * m18 + m15 * m21;
    out->m[2][3] = x3;
}

void transposeMatrix(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m2 = in->m[2][2];
    out->m[0][0] = in->m[0][0];
    out->m[1][0] = m;
    out->m[2][0] = m3;
    out->m[0][3] = 0.0f;
    out->m[0][1] = m4;
    out->m[1][1] = m5;
    out->m[2][1] = m6;
    out->m[1][3] = 0.0f;
    out->m[0][2] = m7;
    out->m[1][2] = m8;
    out->m[2][2] = m2;
    out->m[2][3] = 0.0f;
}
