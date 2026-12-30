#include "Library/Math/Matrix44AndVector.hpp"

#include "Library/Nw/Matrix44f.hpp"
#include "Library/Sead/Matrix33f.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void sead::Matrix44f::transpose()
{
    f32 m6 = m[2];
    f32 m7 = m[3];
    f32 m8 = m[4];
    f32 m9 = m[6];
    f32 m10 = m[7];
    f32 m11 = m[8];
    f32 m12 = m[9];
    f32 m2 = m[11];
    f32 m3 = m[12];
    f32 m4 = m[13];
    f32 m5 = m[14];
    m[4] = m[1];
    m[8] = m6;
    m[12] = m7;
    m[1] = m8;
    m[9] = m9;
    m[13] = m10;
    m[2] = m11;
    m[6] = m12;
    m[14] = m2;
    m[3] = m3;
    m[7] = m4;
    m[11] = m5;
}

void sead::Matrix44f::setTranspose(const sead::Matrix44f& matrix)
{
    f32 m2 = matrix.m[1];
    f32 m5 = matrix.m[2];
    f32 m6 = matrix.m[3];
    f32 m7 = matrix.m[4];
    f32 m8 = matrix.m[5];
    f32 m9 = matrix.m[6];
    f32 m10 = matrix.m[7];
    f32 m11 = matrix.m[8];
    f32 m12 = matrix.m[9];
    f32 m3 = matrix.m[10];
    f32 m4 = matrix.m[11];
    f32 m13 = matrix.m[12];
    f32 m14 = matrix.m[13];
    f32 m15 = matrix.m[14];
    f32 m16 = matrix.m[15];
    m[0] = matrix.m[0];
    m[4] = m2;
    m[8] = m5;
    m[12] = m6;
    m[1] = m7;
    m[5] = m8;
    m[9] = m9;
    m[13] = m10;
    m[2] = m11;
    m[6] = m12;
    m[10] = m3;
    m[14] = m4;
    m[3] = m13;
    m[7] = m14;
    m[11] = m15;
    m[15] = m16;
}

void sead::Matrix44f::makeZero()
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
    m[9] = 0.0f;
    m[10] = 0.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 0.0f;
}

void sead::Matrix44f::makeIdentity()
{
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
}

f32 normalizeVector(sead::Vector2f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 length = __builtin_sqrtf(x * x + y * y);
    if (!(length > 0.0f)) return length;
    f32 inverseLength = 1.0f / length;
    vector->x = x * inverseLength;
    vector->y = y * inverseLength;
    return length;
}

void sead::Vector3f::setAdd(const sead::Vector3f& a, const sead::Vector3f& b)
{
    f32 x2 = a.y + b.y;
    f32 x3 = a.z + b.z;
    x = a.x + b.x;
    y = x2;
    z = x3;
}

void sead::Vector3f::setSub(const sead::Vector3f& a, const sead::Vector3f& b)
{
    f32 x2 = a.y - b.y;
    f32 x3 = a.z - b.z;
    x = a.x - b.x;
    y = x2;
    z = x3;
}

void multiplyComponents(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b)
{
    f32 x = a->y * b->y;
    f32 x2 = a->z * b->z;
    out->x = a->x * b->x;
    out->y = x;
    out->z = x2;
}

void transformVector(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 x2 = matrix->m[1][3] + matrix->m[1][0] * x + matrix->m[1][1] * y + matrix->m[1][2] * z;
    f32 x3 = matrix->m[2][3] + matrix->m[2][0] * x + matrix->m[2][1] * y + matrix->m[2][2] * z;
    out->x = matrix->m[0][3] + matrix->m[0][0] * x + matrix->m[0][1] * y + matrix->m[0][2] * z;
    out->y = x2;
    out->z = x3;
}

void rotateVector(sead::Vector3f* out, sead::Matrix33f* matrix, sead::Vector3f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 x2 = matrix->m[3] * x + matrix->m[4] * y + matrix->m[5] * z;
    f32 x3 = matrix->m[6] * x + matrix->m[7] * y + matrix->m[8] * z;
    out->x = matrix->m[0] * x + matrix->m[1] * y + matrix->m[2] * z;
    out->y = x2;
    out->z = x3;
}

void rotateVector(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 x2 = matrix->m[1][0] * x + matrix->m[1][1] * y + matrix->m[1][2] * z;
    f32 x3 = matrix->m[2][0] * x + matrix->m[2][1] * y + matrix->m[2][2] * z;
    out->x = matrix->m[0][0] * x + matrix->m[0][1] * y + matrix->m[0][2] * z;
    out->y = x2;
    out->z = x3;
}
