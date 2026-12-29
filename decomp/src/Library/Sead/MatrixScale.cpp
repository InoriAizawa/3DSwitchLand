#include "Library/Sead/MatrixScale.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void makeScaleTranslationMatrix(sead::Matrix34f* out, sead::Vector3f* scale, sead::Vector3f* translation)
{
    out->m[0][0] = scale->x;
    out->m[1][0] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[0][1] = 0.0f;
    out->m[1][1] = scale->y;
    out->m[2][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[1][2] = 0.0f;
    out->m[2][2] = scale->z;
    out->m[0][3] = translation->x;
    out->m[1][3] = translation->y;
    out->m[2][3] = translation->z;
}

void makeSrtMatrix(sead::Matrix34f* out, sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* translation)
{
    f32 sinX = sinF(rotation->x);
    f32 sinY = sinF(rotation->y);
    f32 x12 = sinF(rotation->z);
    f32 cosX = cosF(rotation->x);
    f32 cosY = cosF(rotation->y);
    f32 cosZ = cosF(rotation->z);
    f32 scaleX = scale->x;
    f32 scaleY = scale->y;
    f32 scaleZ = scale->z;
    out->m[0][0] = cosY * cosZ * scaleX;
    out->m[1][0] = cosY * x12 * scaleX;
    out->m[2][0] = -(scaleX * sinY);
    out->m[1][1] = scaleY * (cosX * cosZ + sinX * sinY * x12);
    out->m[2][1] = sinX * cosY * scaleY;
    out->m[1][2] = (sinY * (cosX * x12) - sinX * cosZ) * scaleZ;
    out->m[2][2] = cosX * cosY * scaleZ;
    out->m[0][1] = scaleY * (sinX * sinY * cosZ - cosX * x12);
    out->m[0][2] = (sinX * x12 + cosX * cosZ * sinY) * scaleZ;
    out->m[0][3] = translation->x;
    out->m[1][3] = translation->y;
    out->m[2][3] = translation->z;
}
