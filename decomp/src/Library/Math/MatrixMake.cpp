#include "Library/Math/MatrixMake.hpp"

#include "Library/Sead/Matrix33f.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void makeMatrix(sead::Matrix34f* out, sead::Matrix33f* rotation, sead::Vector3f* translation)
{
    f32 m = rotation->m[1];
    f32 m2 = rotation->m[2];
    f32 m3 = rotation->m[3];
    f32 m4 = rotation->m[4];
    f32 m5 = rotation->m[5];
    f32 m7 = rotation->m[6];
    f32 m8 = rotation->m[7];
    f32 m6 = rotation->m[8];
    f32 x = translation->x;
    f32 y = translation->y;
    f32 z = translation->z;
    out->m[0][0] = rotation->m[0];
    out->m[0][1] = m;
    out->m[0][2] = m2;
    out->m[0][3] = x;
    out->m[1][0] = m3;
    out->m[1][1] = m4;
    out->m[1][2] = m5;
    out->m[1][3] = y;
    out->m[2][0] = m7;
    out->m[2][1] = m8;
    out->m[2][2] = m6;
    out->m[2][3] = z;
}

void sead::copyMatrix(sead::Matrix34f* out, sead::Matrix34f* matrix)
{
    f32 m = matrix->m[0][1];
    f32 m4 = matrix->m[0][2];
    f32 m5 = matrix->m[0][3];
    f32 m6 = matrix->m[1][0];
    f32 m7 = matrix->m[1][1];
    f32 m8 = matrix->m[1][2];
    f32 m9 = matrix->m[1][3];
    f32 m10 = matrix->m[2][0];
    f32 m11 = matrix->m[2][1];
    f32 m2 = matrix->m[2][2];
    f32 m3 = matrix->m[2][3];
    out->m[0][0] = matrix->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m4;
    out->m[0][3] = m5;
    out->m[1][0] = m6;
    out->m[1][1] = m7;
    out->m[1][2] = m8;
    out->m[1][3] = m9;
    out->m[2][0] = m10;
    out->m[2][1] = m11;
    out->m[2][2] = m2;
    out->m[2][3] = m3;
}
