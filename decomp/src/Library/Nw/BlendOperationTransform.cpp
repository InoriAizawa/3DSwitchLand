#include "Library/Nw/BlendOperationTransform.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Nw/AnimResultTransform.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/ResFogUpdater.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/TransformAnimInterpolator.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern f32 data_003C2AF0[];
extern f32 data_003C2B10[];

f32 logF(f32 x)
{
    f32 x3;
    s32 v4;
    s32 v3;
    f32 x2;
    f32 x4;
    s32 v = bits(x) + (s32)(s32)0xFF800000;
    if ((u32)v < 0x7F000000) {
        s32 v2 = (bits(x) + 0x80000 >> 0x17) - 0x7F;
        v3 = (u32)((bits(x) << 9) + 0x10000000) >> 0x1D;
        x2 = flt(bits(x) - (v2 << 0x17));
        x3 = flt((v3 << 0x14) + 0x3F800000);
        v4 = v2;
        if ((v4 | v3) != 0) goto L34;
    } else {
        if ((u32)(s32)(s32)0xFF000000 < (u32)(bits(x) << 1)) return x + x;
        if (bits(x) + (s32)(s32)0xC0000000 == 0x3F800000) return x;
        if (0.0f > x) {
            setErrno(1);
            return 0.0f / 0.0f;
        }
        if (x == 0.0f) {
            setErrno(2);
            return -1.0f / 0.0f;
        }
        s32 v5 = bits(x * 8388608.0f);
        s32 v6 = (v5 + 0x80000 >> 0x17) - 0x7F;
        v3 = (u32)((v5 << 9) + 0x10000000) >> 0x1D;
        x2 = flt(v5 - (v6 << 0x17));
        x3 = flt((v3 << 0x14) + 0x3F800000);
        v4 = v6 - 0x17;
        if ((v4 | v3) != 0) goto L34;
    }
    x4 = x2 - 1.0f;
    return x4 + x4 * x4 * (-0.49999997f + x4 * (0.33334163f + x4 * (-0.25013f + x4 * 0.1903577f)));
L34:;
    f32 x5 = (x2 - x3) / (x2 + x3);
    return data_003C2AF0[v3] + (f32)v4 * 0.69311523f + (data_003C2B10[v3] + (f32)v4 * 0.000031946183f + x5 * (x5 * x5) * (0.6666666f + x5 * x5 * 0.40027922f) + x5 * 2.0f);
}

bool nw::gfx::orthonormalizeRotation(nw::gfx::CalculatedTransform* transform)
{
    if ((s32)(16 & ~transform->mFlags) != 0) {
        f32 m = transform->mMtx.m[0][1];
        f32 m2 = transform->mMtx.m[1][2];
        f32 m3 = transform->mMtx.m[0][2];
        f32 m4 = transform->mMtx.m[1][1];
        f32 m5 = transform->mMtx.m[1][0];
        f32 m6 = transform->mMtx.m[0][0];
        f32 x = m * m2 - m3 * m4;
        transform->mMtx.m[2][0] = x;
        f32 x2 = m3 * m5 - m6 * m2;
        transform->mMtx.m[2][1] = x2;
        f32 x3 = m6 * m4 - m * m5;
        transform->mMtx.m[2][2] = x3;
        f32 m7 = transform->mMtx.m[0][0];
        f32 m8 = transform->mMtx.m[0][1];
        f32 m9 = transform->mMtx.m[0][2];
        f32 x4 = m7 * m7 + m8 * m8 + m9 * m9;
        f32 x5 = x * x + x2 * x2 + x3 * x3;
        if (x4 < sMinAxisLengthSquared || x5 < sMinAxisLengthSquared) return false;
        f32 x6 = 1.0f / __builtin_sqrtf(x4);
        transform->mMtx.m[0][0] = m7 * x6;
        transform->mMtx.m[0][1] *= x6;
        transform->mMtx.m[0][2] *= x6;
        f32 x7 = 1.0f / __builtin_sqrtf(x5);
        f32 x8 = transform->mMtx.m[2][0] * x7;
        transform->mMtx.m[2][0] = x8;
        f32 x9 = transform->mMtx.m[2][1] * x7;
        transform->mMtx.m[2][1] = x9;
        f32 x10 = transform->mMtx.m[2][2] * x7;
        transform->mMtx.m[2][2] = x10;
        f32 m10 = transform->mMtx.m[0][2];
        f32 m11 = transform->mMtx.m[0][1];
        f32 m12 = transform->mMtx.m[0][0];
        transform->mMtx.m[1][0] = x9 * m10 - x10 * m11;
        transform->mMtx.m[1][1] = x10 * m12 - x8 * m10;
        transform->mMtx.m[1][2] = x8 * m11 - x9 * m12;
        transform->mFlags |= 0x800;
    }
    return true;
}

void nw::gfx::blendTranslate(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight)
{
    s32 newFlags;
    s32 v = bits(weight) + 0x40000000;
    if (v + 0x800000 != 0) {
        f32 m = source->mMtx.m[0][3];
        f32 m2 = source->mMtx.m[1][3];
        f32 m3 = source->mMtx.m[2][3];
        if ((s32)(4 & ~out->mFlags) != 0) {
            f32 x = out->mMtx.m[1][3] + m2 * weight;
            f32 x2 = out->mMtx.m[2][3] + m3 * weight;
            out->mMtx.m[0][3] = out->mMtx.m[0][3] + m * weight;
            out->mMtx.m[1][3] = x;
            out->mMtx.m[2][3] = x2;
            newFlags = out->mFlags | 0x800;
        } else {
            out->mMtx.m[0][3] = m * weight;
            out->mMtx.m[1][3] = m2 * weight;
            out->mMtx.m[2][3] = m3 * weight;
            newFlags = out->mFlags & ~4 | 0x800;
        }
        out->mFlags = newFlags;
    }
}

void nw::gfx::blendRotateMatrix(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight)
{
    s32 v = bits(weight) + 0x40000000;
    if (v + 0x800000 != 0) {
        if ((s32)(16 & ~out->mFlags) != 0) {
            out->mMtx.m[0][0] = out->mMtx.m[0][0] + source->mMtx.m[0][0] * weight;
            out->mMtx.m[0][1] = out->mMtx.m[0][1] + source->mMtx.m[0][1] * weight;
            out->mMtx.m[0][2] = out->mMtx.m[0][2] + source->mMtx.m[0][2] * weight;
            out->mMtx.m[1][0] = out->mMtx.m[1][0] + source->mMtx.m[1][0] * weight;
            out->mMtx.m[1][1] = out->mMtx.m[1][1] + source->mMtx.m[1][1] * weight;
            out->mMtx.m[1][2] = out->mMtx.m[1][2] + source->mMtx.m[1][2] * weight;
        } else {
            out->mMtx.m[0][0] = source->mMtx.m[0][0] * weight;
            out->mMtx.m[0][1] = source->mMtx.m[0][1] * weight;
            out->mMtx.m[0][2] = source->mMtx.m[0][2] * weight;
            out->mMtx.m[1][0] = source->mMtx.m[1][0] * weight;
            out->mMtx.m[1][1] = source->mMtx.m[1][1] * weight;
            out->mMtx.m[1][2] = source->mMtx.m[1][2] * weight;
        }
        out->mFlags = out->mFlags & ~16 | 0x800;
    }
}

void nw::gfx::blendScale(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight)
{
    f32 newZ;
    s32 v = bits(weight) + 0x40000000;
    if (v + 0x800000 != 0) {
        u32 flags = out->mFlags;
        f32 x = source->mScale.x * weight;
        s32 isFirst = (s32)(8 & ~flags) != 0 ? 0 : 1;
        if (isFirst == 0) {
            f32 x2 = source->mScale.y * weight;
            f32 x3 = source->mScale.z * weight;
            out->mScale.x += x;
            out->mScale.y += x2;
            newZ = out->mScale.z + x3;
        } else {
            out->mScale.x = x;
            out->mScale.y = source->mScale.y * weight;
            newZ = source->mScale.z * weight;
        }
        out->mScale.z = newZ;
        out->mFlags = flags & ~8 | 0x800;
    }
}

nw::gfx::BlendOperationTransform::~BlendOperationTransform()
{

}

bool nw::gfx::BlendOperationTransform::blend(nw::gfx::AnimResultTransform* result, void* work, nw::gfx::AnimResultTransform* source, f32* weight)
{
    if ((s32)(1 & ~result->mFlags) != 0) {
        result->mTransform.mFlags |= 0x1C;
        result->mFlags |= 1;
    }
    f32 weight2 = *weight;
    nw::gfx::blendScale(&mOperation, &result->mTransform, &source->mTransform, weight2);
    nw::gfx::blendRotateMatrix(&mOperation, &result->mTransform, &source->mTransform, weight2);
    nw::gfx::blendTranslate(&mOperation, &result->mTransform, &source->mTransform, weight2);
    return true;
}

bool nw::gfx::BlendOperationTransform::normalize(nw::gfx::AnimResultTransform* result, void* work)
{
    s32 isNormalized = nw::gfx::orthonormalizeRotation(&result->mTransform);
    u32 flags = result->mTransform.mFlags;
    if ((s32)(8 & ~flags) != 0) {
        result->mTransform.mFlags = flags & ~0x600;
        f32 scaleX = result->mTransform.mScale.x;
        if (scaleX == result->mTransform.mScale.y && scaleX == result->mTransform.mScale.z) {
            s32 uniformFlags = flags & ~0x600 | 0x400;
            result->mTransform.mFlags = uniformFlags;
            if (bits(result->mTransform.mScale.x) == 0x3F800000) result->mTransform.mFlags = uniformFlags | 0x200;
        }
    }
    result->mTransform.updateRotateIdentityFlagByDiagonal();
    result->mTransform.updateTranslateZeroFlag();
    result->mTransform.updateIdentityFlags();
    result->mTransform.mFlags |= 0x801;
    return isNormalized;
}

void nw::gfx::blendScaleLogarithm(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight)
{
    f32 newZ;
    if (bits(weight) + 0x40800000 != 0) {
        f32 x = source->mScale.y;
        f32 x2 = source->mScale.z;
        f32 logX = logF(source->mScale.x);
        f32 logY = logF(x);
        f32 logZ = logF(x2);
        u32 flags = out->mFlags;
        s32 isFirst = (s32)(8 & ~flags) != 0 ? 0 : 1;
        if (isFirst == 0) {
            out->mScale.x = out->mScale.x + logX * weight;
            out->mScale.y = out->mScale.y + logY * weight;
            newZ = out->mScale.z + logZ * weight;
        } else {
            out->mScale.x = logX * weight;
            out->mScale.y = logY * weight;
            newZ = logZ * weight;
        }
        out->mScale.z = newZ;
        out->mFlags = flags & ~8 | 0x800;
    }
}

void nw::gfx::BlendOperationTransform::copyTargetToResult(nw::gfx::AnimResultTransform* result, nw::gfx::CalculatedTransform* target)
{
    copy<4>(&result->mTransform, target);
    copy<4>((void*)result->mTransform.mMtx.m[1], (void*)target->mMtx.m[1]);
    copy<4>((void*)result->mTransform.mMtx.m[2], (void*)target->mMtx.m[2]);
    copy<4>(&result->mTransform.mScale, &target->mScale);
}

void nw::gfx::blendRotateSlerp(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight)
{
    s32 quat[4];
    f32 newX;
    f32 newY;
    f32 newZ;
    f32 newW;
    f32 outX;
    f32 outY;
    f32 outZ;
    f32 outW;
    f32 weightSum;
    f32 rate;
    f32 dot;
    f32 sign;
    f32 outRate;
    f32 sourceRate;
    f32 m;
    f32 halfInverse;
    f32 m11;
    f32 x6;
    f32 x15;
    f32 x16;
    f32 root4;
    f32 m10;
    s32 v = bits(weight) + 0x40000000;
    if (v + 0x800000 != 0) {
        s32 isMatrix = 0x40000000 & ~source->mFlags;
        if (isMatrix != 0) {
            m = source->mMtx.m[0][0];
            f32 m2 = source->mMtx.m[1][1];
            f32 m3 = source->mMtx.m[2][2];
            f32 trace = m + m2 + m3;
            if (!(trace > 0.0f)) {
                if (!(m2 > m)) {
                    if (!(m3 > m)) {
                        f32 root = __builtin_sqrtf(m - (m2 + m3) + 1.0f);
                        f32 x3 = root * 0.5f;
                        if (root != 0.0f) root = 0.5f / root;
                        f32 m4 = source->mMtx.m[2][0];
                        f32 x4 = (source->mMtx.m[2][1] - source->mMtx.m[1][2]) * root;
                        f32 x5 = source->mMtx.m[0][1] + source->mMtx.m[1][0];
                        f32 m5 = source->mMtx.m[0][2];
                        field<f32>(quat, 0x0) = x3;
                        field<f32>(quat, 0xC) = x4;
                        x6 = (m5 + m4) * root;
                        field<f32>(quat, 0x4) = x5 * root;
                        goto L71;
                    }
                } else if (!(m3 > m2)) {
                    f32 root2 = __builtin_sqrtf(m2 - (m3 + m) + 1.0f);
                    f32 x12 = root2 * 0.5f;
                    if (root2 != 0.0f) root2 = 0.5f / root2;
                    f32 m8 = source->mMtx.m[0][1];
                    f32 x13 = source->mMtx.m[0][2] - source->mMtx.m[2][0];
                    f32 x14 = source->mMtx.m[1][2] + source->mMtx.m[2][1];
                    f32 m9 = source->mMtx.m[1][0];
                    field<f32>(quat, 0x4) = x12;
                    field<f32>(quat, 0xC) = x13 * root2;
                    field<f32>(quat, 0x8) = x14 * root2;
                    field<f32>(quat, 0x0) = (m9 + m8) * root2;
                    if ((s32)(16 & ~out->mFlags) != 0) goto L94;
                    goto L8F;
                }
                f32 root3 = __builtin_sqrtf(m3 - (m + m2) + 1.0f);
                f32 x8 = root3 * 0.5f;
                if (root3 != 0.0f) root3 = 0.5f / root3;
                f32 m6 = source->mMtx.m[1][2];
                f32 x9 = (source->mMtx.m[1][0] - source->mMtx.m[0][1]) * root3;
                f32 x10 = source->mMtx.m[2][0] + source->mMtx.m[0][2];
                f32 m7 = source->mMtx.m[2][1];
                field<f32>(quat, 0x8) = x8;
                field<f32>(quat, 0xC) = x9;
                field<f32>(quat, 0x0) = x10 * root3;
                field<f32>(quat, 0x4) = (m7 + m6) * root3;
                if ((s32)(16 & ~out->mFlags) != 0) goto L94;
                goto L8F;
            }
            x15 = source->mMtx.m[2][1] - source->mMtx.m[1][2];
            x16 = source->mMtx.m[0][2] - source->mMtx.m[2][0];
            root4 = __builtin_sqrtf(trace + 1.0f);
            m10 = source->mMtx.m[1][0];
            halfInverse = 0.5f / root4;
            m11 = source->mMtx.m[0][1];
            field<f32>(quat, 0xC) = root4 * 0.5f;
            x6 = (m10 - m11) * halfInverse;
            field<f32>(quat, 0x0) = x15 * halfInverse;
            field<f32>(quat, 0x4) = x16 * halfInverse;
        L71:;
            field<f32>(quat, 0x8) = x6;
            if ((s32)(16 & ~out->mFlags) == 0) goto L8F;
        } else {
            f32 m12 = source->mMtx.m[0][1];
            f32 m13 = source->mMtx.m[0][2];
            f32 m14 = source->mMtx.m[1][0];
            field<f32>(quat, 0x0) = source->mMtx.m[0][0];
            field<f32>(quat, 0x4) = m12;
            field<f32>(quat, 0x8) = m13;
            field<f32>(quat, 0xC) = m14;
            if ((s32)(16 & ~out->mFlags) == 0) goto L8F;
        }
    L94:;
        outX = out->mMtx.m[0][0];
        outY = out->mMtx.m[0][1];
        outZ = out->mMtx.m[0][2];
        outW = out->mMtx.m[1][0];
        weightSum = out->mMtx.m[1][1] + weight;
        out->mMtx.m[1][1] = weightSum;
        rate = weightSum == 0.0f ? 0.0f : weight / weightSum;
        sign = 1.0f;
        dot = outX * field<f32>(quat, 0x0) + outY * field<f32>(quat, 0x4) + outZ * field<f32>(quat, 0x8) + outW * field<f32>(quat, 0xC);
        if (dot < 0.0f) {
            dot = -dot;
            sign = -1.0f;
        }
        if (dot > 0.99999f) {
            outRate = 1.0f - rate;
            sourceRate = sign * rate;
        } else {
            f32 angle = acosF(dot);
            f32 sinAngle = sinF(angle);
            outRate = sinF((1.0f - rate) * angle) / sinAngle;
            sourceRate = sinF(rate * angle) / sinAngle * sign;
        }
        newX = outX * outRate + sourceRate * field<f32>(quat, 0x0);
        newY = outY * outRate + sourceRate * field<f32>(quat, 0x4);
        newZ = outZ * outRate + sourceRate * field<f32>(quat, 0x8);
        newW = outW * outRate + sourceRate * field<f32>(quat, 0xC);
        goto LDF;
    L8F:;
        out->mMtx.m[1][1] = weight;
        newX = field<f32>(quat, 0x0);
        newY = field<f32>(quat, 0x4);
        newZ = field<f32>(quat, 0x8);
        newW = field<f32>(quat, 0xC);
    LDF:;
        out->mMtx.m[0][0] = newX;
        out->mMtx.m[0][1] = newY;
        out->mMtx.m[0][2] = newZ;
        out->mMtx.m[1][0] = newW;
        out->mFlags &= ~16;
        nn::math::MTX34Copy(&out->mMtx, &out->mMtx);
        out->mFlags |= 0x800;
    }
}

bool nw::gfx::convertLogarithmToScale(void* operation, nw::gfx::CalculatedTransform* transform)
{
    transform->mScale.x = expF(transform->mScale.x);
    transform->mScale.y = expF(transform->mScale.y);
    transform->mScale.z = expF(transform->mScale.z);
    transform->mFlags |= 0x800;
    return true;
}

void nw::gfx::BlendOperationTransform::copyResultToTarget(nw::gfx::CalculatedTransform* target, nw::gfx::AnimResultTransform* result)
{
    copy<4>(target, &result->mTransform);
    copy<4>((void*)target->mMtx.m[1], (void*)result->mTransform.mMtx.m[1]);
    copy<4>((void*)target->mMtx.m[2], (void*)result->mTransform.mMtx.m[2]);
    copy<4>(&target->mScale, &result->mTransform.mScale);
}
