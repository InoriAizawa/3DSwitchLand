#include "Library/Nn/Matrix34Translate.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

void nn::math::MTX34MultTranslate(sead::Matrix34f* out, sead::Matrix34f* mtx, sead::Vector3f* translate)
{
    f32 m = mtx->m[0][0];
    f32 m2 = mtx->m[0][1];
    f32 m4 = mtx->m[0][2];
    f32 m5 = mtx->m[1][0];
    f32 m6 = mtx->m[1][1];
    f32 m7 = mtx->m[1][2];
    f32 m8 = mtx->m[2][0];
    f32 m9 = mtx->m[2][1];
    f32 m3 = mtx->m[2][2];
    f32 x = translate->x;
    f32 y = translate->y;
    f32 z = translate->z;
    f32 x2 = mtx->m[0][3] + m * x + m2 * y + m4 * z;
    f32 x3 = mtx->m[1][3] + m5 * x + m6 * y + m7 * z;
    f32 x4 = mtx->m[2][3] + m8 * x + m9 * y + m3 * z;
    out->m[0][0] = m;
    out->m[0][1] = m2;
    out->m[0][2] = m4;
    out->m[0][3] = x2;
    out->m[1][0] = m5;
    out->m[1][1] = m6;
    out->m[1][2] = m7;
    out->m[1][3] = x3;
    out->m[2][0] = m8;
    out->m[2][1] = m9;
    out->m[2][2] = m3;
    out->m[2][3] = x4;
}
