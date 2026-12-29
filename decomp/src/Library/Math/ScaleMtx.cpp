#include "Library/Math/ScaleMtx.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

void al::scaleMtx(sead::Matrix34f* mtx, const sead::Vector3f& scale)
{
    f32 x = scale.x;
    f32 y = scale.y;
    f32 z = scale.z;
    f32 x2 = mtx->m[1][0] * x;
    f32 x3 = mtx->m[0][1] * y;
    f32 x4 = mtx->m[1][1] * y;
    f32 x5 = mtx->m[0][2] * z;
    f32 x6 = mtx->m[1][2] * z;
    f32 x7 = mtx->m[2][2] * z;
    f32 x8 = mtx->m[2][0] * x;
    f32 x9 = mtx->m[2][1] * y;
    mtx->m[0][0] *= x;
    mtx->m[1][0] = x2;
    mtx->m[0][1] = x3;
    mtx->m[1][1] = x4;
    mtx->m[0][2] = x5;
    mtx->m[1][2] = x6;
    mtx->m[2][0] = x8;
    mtx->m[2][1] = x9;
    mtx->m[2][2] = x7;
}
