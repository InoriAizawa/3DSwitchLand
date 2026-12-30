#include "Library/Nw/TransformAnimInterpolator.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SinCosSample.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern f32 data_003B6694;

bool nw::gfx::isWeightZero(f32 weight)
{
    return __builtin_fabsf(weight - 0.0f) > 0.001f ? 0 : 1;
}

// For a rotation with an axis of no length after the blend (opposite rotations cancel each other out).
void nw::gfx::restoreDegenerateRotation(nw::gfx::CalculatedTransform* transform, bool hasFallback, sead::Matrix34f* fallback)
{
    u32 flags = transform->mFlags;
    if ((s32)(16 & ~flags) != 0) {
        f32 m = transform->mMtx.m[0][0];
        f32 m2 = transform->mMtx.m[0][1];
        f32 m3 = transform->mMtx.m[0][2];
        if (!(m * m + m2 * m2 + m3 * m3 < sMinAxisLengthSquared)) {
            f32 m4 = transform->mMtx.m[1][0];
            f32 m5 = transform->mMtx.m[1][1];
            f32 m6 = transform->mMtx.m[1][2];
            if (!(m4 * m4 + m5 * m5 + m6 * m6 < sMinAxisLengthSquared)) {
                f32 m7 = transform->mMtx.m[2][0];
                f32 m8 = transform->mMtx.m[2][1];
                f32 m9 = transform->mMtx.m[2][2];
                if (!(m7 * m7 + m8 * m8 + m9 * m9 < sMinAxisLengthSquared)) return;
            }
        }
        if (!hasFallback) {
            transform->mMtx.m[0][0] = 1.0f;
            transform->mMtx.m[1][0] = 0.0f;
            transform->mMtx.m[2][0] = 0.0f;
            transform->mMtx.m[0][1] = 0.0f;
            transform->mMtx.m[1][1] = 1.0f;
            transform->mMtx.m[2][1] = 0.0f;
            transform->mMtx.m[0][2] = 0.0f;
            transform->mMtx.m[1][2] = 0.0f;
            transform->mMtx.m[2][2] = 1.0f;
            transform->mFlags = flags | 0x800;
            return;
        }
        transform->mMtx.m[0][0] = fallback->m[0][0];
        transform->mMtx.m[1][0] = fallback->m[1][0];
        transform->mMtx.m[2][0] = fallback->m[2][0];
        transform->mMtx.m[0][1] = fallback->m[0][1];
        transform->mMtx.m[1][1] = fallback->m[1][1];
        transform->mMtx.m[2][1] = fallback->m[2][1];
        transform->mMtx.m[0][2] = fallback->m[0][2];
        transform->mMtx.m[1][2] = fallback->m[1][2];
        transform->mMtx.m[2][2] = fallback->m[2][2];
        transform->mFlags = flags | 0x800;
    }
}

bool nw::gfx::convertQuaternionToRotation(nw::gfx::CalculatedTransform* transform)
{
    if ((s32)(16 & ~transform->mFlags) != 0) {
        f32 m = transform->mMtx.m[0][0];
        f32 m2 = transform->mMtx.m[0][1];
        f32 m3 = transform->mMtx.m[0][2];
        f32 m4 = transform->mMtx.m[1][0];
        f32 m5 = transform->mMtx.m[0][3];
        f32 m6 = transform->mMtx.m[1][3];
        f32 m7 = transform->mMtx.m[2][3];
        f32 x = 2.0f / (m * m + m2 * m2 + m3 * m3 + m4 * m4);
        f32 x2 = m4 * (m2 * x);
        f32 x3 = m * (m2 * x);
        f32 x4 = m2 * (m2 * x);
        f32 x5 = m3 * (m3 * x);
        f32 x6 = m4 * (m * x);
        f32 x7 = m * (m * x);
        f32 x8 = m * (m3 * x);
        f32 x9 = m4 * (m3 * x);
        f32 x10 = m2 * (m3 * x);
        f32 x11 = 1.0f - (x7 + x4);
        transform->mMtx.m[0][0] = 1.0f - (x4 + x5);
        transform->mMtx.m[0][1] = x3 - x9;
        transform->mMtx.m[0][2] = x8 + x2;
        transform->mMtx.m[1][0] = x3 + x9;
        transform->mMtx.m[1][1] = 1.0f - (x7 + x5);
        transform->mMtx.m[1][2] = x10 - x6;
        transform->mMtx.m[2][0] = x8 - x2;
        transform->mMtx.m[2][1] = x10 + x6;
        transform->mMtx.m[2][2] = x11;
        transform->mMtx.m[0][3] = m5;
        transform->mMtx.m[1][3] = m6;
        transform->mMtx.m[2][3] = m7;
        f32 m8 = transform->mMtx.m[0][0];
        if (!(m8 * m8 + transform->mMtx.m[0][1] * transform->mMtx.m[0][1] + transform->mMtx.m[0][2] * transform->mMtx.m[0][2] < sMinAxisLengthSquared)) {
            f32 m9 = transform->mMtx.m[1][0];
            f32 m10 = transform->mMtx.m[1][1];
            f32 m11 = transform->mMtx.m[1][2];
            if (!(m9 * m9 + m10 * m10 + m11 * m11 < sMinAxisLengthSquared)) {
                f32 m12 = transform->mMtx.m[2][0];
                f32 m13 = transform->mMtx.m[2][1];
                if (!(m12 * m12 + m13 * m13 + x11 * x11 < sMinAxisLengthSquared)) {
                    transform->mFlags |= 0x800;
                    return true;
                }
            }
        }
        return false;
    }
    return true;
}

void nw::gfx::CalculatedTransform::updateRotateIdentityFlag()
{
    u32 flags = mFlags;
    if ((s32)(16 & ~flags) != 0) mFlags = bits(mMtx.m[0][0]) == 0x3F800000 && mMtx.m[0][1] == 0.0f && mMtx.m[0][2] == 0.0f && mMtx.m[1][0] == 0.0f && bits(mMtx.m[1][1]) == 0x3F800000 && mMtx.m[1][2] == 0.0f && mMtx.m[2][0] == 0.0f && mMtx.m[2][1] == 0.0f && bits(mMtx.m[2][2]) == 0x3F800000 ? (s32)(flags | 128) : (s32)(flags & ~128);
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::TransformAnimInterpolator::getRuntimeTypeInfo()
{
    return &sTransformAnimInterpolatorTypeInfo;
}

// Blends the transforms that the animations give for one bone, by their weights. With the weights normalized for each member, an animation without the member (or that leaves out its scale, rotation or translation) doesn't count; otherwise the bone's original value takes its place.
void* nw::gfx::TransformAnimInterpolator::getResult(void* out, s32 memberIndex)
{
    s32 work[41];
    f32 scaleWeightRate;
    f32 rotateWeightRate;
    f32 translateWeightRate;
    s32 isTransformEvaluator2;
    void* returnValue;
    s32 resultFlags;
    s32 result;
    s32 isWeightZero;
    s32 source;
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    f32 absAngleX;
    void* originalValue;
    s32 isNegativeX;
    f32 absAngleY;
    f32 absAngleZ;
    nw::math::SinCosSample* sinCosSample;
    f32 x19;
    f32 x20;
    f32 x21;
    nw::math::SinCosSample* sinCosSample2;
    f32 cosX;
    f32 sinX;
    nw::math::SinCosSample* sinCosSample3;
    f32 sinY;
    f32 cosY;
    f32 cos;
    f32 cosDelta;
    f32 sinZ;
    s32 isNegativeY;
    f32 cosZ;
    s32 isNegativeZ;
    f32 x28;
    f32 translateY;
    f32 translateZ;
    s32 isNoScale;
    s32 isTransformEvaluator;
    nw::gfx::AnimGroup* group = mAnimGroup;
    nw::anim::ResAnimGroup* resAnimGroup = group->mResAnimGroup;
    s32 membersOffset = resAnimGroup->mMembersOffset;
    s32 member = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
    if (member != 0) {
        s32 v2 = member + (memberIndex << 4);
        s32 v3 = field<s32>(v2, 0x28);
        member = v3 == 0 ? 0 : v2 + v3 + 0x28;
    }
    void* operation = group->mBlendOperationsBegin[field<s32>(member, 0xC)];
    if (!mIsWeightNormalizedPerMember) {
        void** animObjectsBegin = mAnimObjectsBegin;
        s32 v4 = 0;
        if (0 < (s32)((u8*)mAnimObjectsEnd + -(s32)animObjectsBegin) >> 2) {
            for (;;) {
                void* animObject = animObjectsBegin[v4];
                if (animObject && vcall<s32>(animObject, 0x1C, memberIndex) != 0) break;
                animObjectsBegin = mAnimObjectsBegin;
                v4++;
                if (v4 >= (s32)((u8*)mAnimObjectsEnd + -(s32)animObjectsBegin) >> 2) {
                    if (0 != 0) break;
                    goto L1BA;
                }
            }
            s32 v5 = mIsWeightDirty;
            s32 v6 = 0;
            if (v5 != v6) {
                v5 = mIsNormalizationEnabled;
                v6 = 0;
                if (v5 != v6) {
                    f32* weightsBegin = mWeightsBegin;
                    f32 weightSum = 0.0f;
                    s32 i = 0;
                    s32 v7 = (s32)((u8*)mWeightsEnd + -(s32)weightsBegin);
                    while (i < v7 >> 2) {
                        f32* p = &weightsBegin[i];
                        i++;
                        weightSum = *p + weightSum;
                    }
                    f32 inverseSum = 1.0f;
                    f32 x3 = weightSum;
                    if (__builtin_fabsf(weightSum - inverseSum) > 0.001f && !nw::gfx::isWeightZero(x3)) inverseSum = inverseSum / x3;
                    s32 j = 0;
                    v5 = j;
                    v6 = (s32)((u8*)mWeightsEnd + -(s32)mWeightsBegin) >> 2;
                    while (v5 < v6) {
                        f32* p2 = &mNormalizedWeightsBegin[j];
                        f32 weightsBegin2 = mWeightsBegin[j];
                        j++;
                        *p2 = weightsBegin2 * inverseSum;
                        v5 = j;
                        v6 = (s32)((u8*)mWeightsEnd + -(s32)mWeightsBegin) >> 2;
                    }
                    mIsWeightDirty = false;
                }
            }
            field<s32>(work, 0x94) = (s32)out;
            s32 outFlags = field<s32>(out, 0x3C);
            field<s32>(work, 0x90) = (0x40000000 & ~outFlags) != 0 ? 0 : 1;
            field<s32>(field<s32>(work, 0x94), 0x3C) = outFlags | 0x4000001C;
            if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
                sIdentityMtx34.m[0][0] = 1.0f;
                sIdentityMtx34.m[0][1] = 0.0f;
                sIdentityMtx34.m[0][2] = 0.0f;
                sIdentityMtx34.m[0][3] = 0.0f;
                sIdentityMtx34.m[1][0] = 0.0f;
                sIdentityMtx34.m[1][1] = 1.0f;
                sIdentityMtx34.m[1][2] = 0.0f;
                sIdentityMtx34.m[1][3] = 0.0f;
                sIdentityMtx34.m[2][0] = 0.0f;
                sIdentityMtx34.m[2][1] = 0.0f;
                sIdentityMtx34.m[2][2] = 1.0f;
                sIdentityMtx34.m[2][3] = 0.0f;
            }
            nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 0x50), &sIdentityMtx34);
            s32 isNoRotationYet = 1;
            s32 commonFlags = 0x7E0;
            field<f32>(work, 0x80) = 1.0f;
            field<f32>(work, 0x84) = 1.0f;
            field<f32>(work, 0x88) = 1.0f;
            field<s32>(work, 0x8C) = 0x801;
            s32 v12 = (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin);
            s32 animIndex = (v12 >> 2) - 1;
            if ((v12 >> 2) - 1 >= 0) {
                field<s32>(work, 0xA0) = (s32)work + 128;
                do {
                    f32 weight = mNormalizedWeightsBegin[animIndex];
                    void* animObject2 = mAnimObjectsBegin[animIndex];
                    field<f32>(work, 0x14) = weight;
                    field<f32>(work, 0x18) = weight;
                    field<f32>(work, 0x1C) = weight;
                    f32 x8 = __builtin_fabsf(weight - 0.0f);
                    isWeightZero = x8 <= 0.001f && x8 <= 0.001f && x8 <= 0.001f ? 1 : 0;
                    if (isWeightZero == 0) {
                        s32 v15 = field<s32>(work, 0x8C);
                        field<s32>(work, 0x8C) = field<s32>(work, 0x90) == 0 ? v15 & ~0x40000000 : v15 | 0x40000000;
                        if (animObject2) {
                            source = vcall<s32>(animObject2, 0x18, (s32)work + 0x50, memberIndex);
                            if (source != 0) goto L30F;
                        }
                        originalValue = mAnimGroup->mOriginalValues[memberIndex];
                        copy<3>((void*)field<s32>(work, 0xA0), originalValue);
                        angleX = field<f32>(originalValue, 0xC) * 40.743664f;
                        angleY = field<f32>(originalValue, 0x10) * 40.743664f;
                        angleZ = field<f32>(originalValue, 0x14) * 40.743664f;
                        absAngleX = __builtin_fabsf(angleX);
                        isNegativeX = !(angleX < 0.0f) ? 0 : 1;
                        absAngleY = __builtin_fabsf(angleY);
                        field<s32>(work, 0x9C) = !(angleY < 0.0f) ? 0 : 1;
                        absAngleZ = __builtin_fabsf(angleZ);
                        field<s32>(work, 0x98) = !(angleZ < 0.0f) ? 0 : 1;
                        while (absAngleX >= 65536.0f) {
                            absAngleX -= 65536.0f;
                        }
                        while (absAngleY >= 65536.0f) {
                            absAngleY -= 65536.0f;
                        }
                        while (absAngleZ >= 65536.0f) {
                            absAngleZ -= 65536.0f;
                        }
                        sinCosSample = &sNwSinCosTable[(u8)(u16)toUInt(absAngleX)];
                        x19 = absAngleX - (f32)(u32)(u16)toUInt(absAngleX);
                        x20 = absAngleZ - (f32)(u32)(u16)toUInt(absAngleZ);
                        x21 = absAngleY - (f32)(u32)(u16)toUInt(absAngleY);
                        sinCosSample2 = &sNwSinCosTable[(u8)(u16)toUInt(absAngleY)];
                        cosX = sinCosSample->mCos + x19 * sinCosSample->mCosDelta;
                        sinX = sinCosSample->mSin + x19 * sinCosSample->mSinDelta;
                        sinCosSample3 = &sNwSinCosTable[(u8)(u16)toUInt(absAngleZ)];
                        sinY = sinCosSample2->mSin + x21 * sinCosSample2->mSinDelta;
                        cosY = sinCosSample2->mCos + x21 * sinCosSample2->mCosDelta;
                        cos = sinCosSample3->mCos;
                        cosDelta = sinCosSample3->mCosDelta;
                        sinZ = sinCosSample3->mSin + x20 * sinCosSample3->mSinDelta;
                        isNegativeY = field<s32>(work, 0x9C);
                        if (isNegativeX != 0) sinX = -sinX;
                        cosZ = cos + x20 * cosDelta;
                        isNegativeZ = field<s32>(work, 0x98);
                        if (isNegativeY != 0) sinY = -sinY;
                        x28 = sinX * cosY;
                        if (isNegativeZ != 0) sinZ = -sinZ;
                        field<f32>(work, 0x50) = cosZ * cosY;
                        field<f32>(work, 0x60) = sinZ * cosY;
                        field<f32>(work, 0x74) = x28;
                        field<f32>(work, 0x78) = cosX * cosY;
                        field<f32>(work, 0x54) = sinX * cosZ * sinY - cosX * sinZ;
                        field<f32>(work, 0x68) = cosX * sinZ * sinY - sinX * cosZ;
                        field<f32>(work, 0x58) = sinX * sinZ + cosX * cosZ * sinY;
                        field<f32>(work, 0x64) = cosX * cosZ + sinX * sinZ * sinY;
                        field<f32>(work, 0x70) = -sinY;
                        field<s32>(work, 0x5C) = 0;
                        field<s32>(work, 0x6C) = 0;
                        field<s32>(work, 0x7C) = 0;
                        translateY = field<f32>(originalValue, 0x1C);
                        translateZ = field<f32>(originalValue, 0x20);
                        field<f32>(work, 0x5C) = field<f32>(originalValue, 0x18);
                        field<f32>(work, 0x6C) = translateY;
                        field<f32>(work, 0x7C) = translateZ;
                        field<s32>(work, 0x8C) |= 0x800;
                        isNoScale = (8 & ~field<s32>(work, 0x8C)) != 0 ? 0 : 1;
                        if (isNoScale == 0) {
                            s32 scaleFlags = field<s32>(work, 0x8C) & ~0x600;
                            field<s32>(work, 0x8C) = scaleFlags;
                            f32 scaleX = field<f32>(work, 0x80);
                            if (scaleX == field<f32>(work, 0x84) && scaleX == field<f32>(work, 0x88)) {
                                field<s32>(work, 0x8C) = scaleFlags | 0x400;
                                if (bits(scaleX) == 0x3F800000) field<s32>(work, 0x8C) |= 0x200;
                            }
                        }
                        ((nw::gfx::CalculatedTransform*)((s32)work + 0x50))->updateRotateIdentityFlag();
                        ((nw::gfx::CalculatedTransform*)((s32)work + 0x50))->updateTranslateZeroFlag();
                        ((nw::gfx::CalculatedTransform*)((s32)work + 0x50))->updateIdentityFlags();
                        source = (s32)work + 0x50;
                    L30F:;
                        void* p3 = animObject2;
                        s32 v26 = 0;
                        if ((u32)(s32)p3 != (u32)v26) {
                            s32 typeInfo2 = vcall<s32>(animObject2, 0x8);
                            while ((u32)typeInfo2 != (u32)(s32)&sTransformAnimEvaluatorTypeInfo) {
                                typeInfo2 = field<s32>(typeInfo2, 0x0);
                                p3 = (void*)typeInfo2;
                                v26 = 0;
                                if ((u32)(s32)p3 == (u32)v26) goto L324;
                            }
                            p3 = animObject2;
                            v26 = 0;
                            if ((u32)(s32)p3 != (u32)v26) {
                                isTransformEvaluator = 1;
                                goto L325;
                            }
                        }
                    L324:;
                        isTransformEvaluator = 0;
                    L325:;
                        if ((isTransformEvaluator & isNoRotationYet) != 0 && (16 & ~field<s32>(work, 0x8C)) != 0) {
                            isNoRotationYet = 0;
                            copy<6>((void*)((s32)work + 32), (void*)((s32)work + 0x50));
                            copy<6>((void*)((s32)work + 0x38), (void*)((s32)work + 0x68));
                        }
                        s32 isContinue = vcall<s32>(operation, 0x8, field<s32>(work, 0x94), 0, source, (s32)work + 0x14);
                        if (isContinue == 0) break;
                        commonFlags &= field<s32>(work, 0x8C);
                    }
                    animIndex--;
                } while (animIndex >= 0);
            }
            if (field<s32>(work, 0x90) == 0) {
                field<s32>(field<s32>(work, 0x94), 0x3C) &= ~0x40000000;
                if (field<u8>(operation, 0x5) != 0 && vcall<s32>(operation, 0xC, field<s32>(work, 0x94), 0) == 0) nw::gfx::restoreDegenerateRotation((nw::gfx::CalculatedTransform*)field<s32>(work, 0x94), isNoRotationYet ^ 1, (sead::Matrix34f*)((s32)work + 32));
            }
            resultFlags = commonFlags & 0x7E0 | field<s32>(field<s32>(work, 0x94), 0x3C) & ~0x7E0;
            result = field<s32>(work, 0x94);
            goto L35E;
        }
    } else {
        field<s32>(work, 0x8C) = 0;
        field<s32>(work, 0x90) = 0;
        field<s32>(work, 0x94) = 0;
        for (s32 animIndex2 = 0; animIndex2 < (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin) >> 2; animIndex2++) {
            void* animObject3 = mAnimObjectsBegin[animIndex2];
            if (animObject3) {
                f32 weight2 = mWeightsBegin[animIndex2];
                s32 isWeightZero2 = __builtin_fabsf(weight2) > 0.001f ? 0 : 1;
                if (isWeightZero2 == 0 && vcall<s32>(animObject3, 0x1C, memberIndex) != 0) {
                    s32 typeInfo = vcall<s32>(animObject3, 0x8);
                    while ((u32)typeInfo != (u32)(s32)&sTransformAnimEvaluatorTypeInfo) {
                        typeInfo = field<s32>(typeInfo, 0x0);
                        if (typeInfo == 0) {
                            animObject3 = NULL;
                            break;
                        }
                    }
                    if (!animObject3) {
                        field<f32>(work, 0x8C) += weight2;
                        field<f32>(work, 0x90) += weight2;
                    } else {
                        if (field<u8>(animObject3, 0x5B) == 0) field<f32>(work, 0x8C) += weight2;
                        if (field<u8>(animObject3, 0x5C) == 0) field<f32>(work, 0x90) += weight2;
                        if (field<u8>(animObject3, 0x5D) != 0) goto L5A;
                    }
                    field<f32>(work, 0x94) += weight2;
                }
            }
        L5A:;
        }
        bool isNoScaleWeight = nw::gfx::isWeightZero(field<f32>(work, 0x8C));
        if (!isNoScaleWeight || !nw::gfx::isWeightZero(field<f32>(work, 0x90)) || !nw::gfx::isWeightZero(field<f32>(work, 0x94))) {
            f32 scaleWeightSum = field<f32>(work, 0x8C);
            if (__builtin_fabsf(scaleWeightSum - 1.0f) > 0.001f && !nw::gfx::isWeightZero(scaleWeightSum)) {
                scaleWeightRate = 1.0f / scaleWeightSum;
            } else {
                scaleWeightRate = 1.0f;
            }
            f32 rotateWeightSum = field<f32>(work, 0x90);
            if (__builtin_fabsf(rotateWeightSum - 1.0f) > 0.001f && !nw::gfx::isWeightZero(rotateWeightSum)) {
                rotateWeightRate = 1.0f / rotateWeightSum;
            } else {
                rotateWeightRate = 1.0f;
            }
            f32 translateWeightSum = field<f32>(work, 0x94);
            s32 v41 = bits(__builtin_fabsf(translateWeightSum - 1.0f));
            s32 v42 = 0x3A83126F;
            if (v41 > v42) {
                v41 = nw::gfx::isWeightZero(translateWeightSum);
                v42 = 0;
                if (v41 == v42) {
                    translateWeightRate = 1.0f / translateWeightSum;
                    goto LA3;
                }
            }
            translateWeightRate = 1.0f;
        LA3:;
            field<s32>(work, 0x88) = (s32)out;
            s32 outFlags2 = field<s32>(out, 0x3C);
            field<s32>(work, 0x80) = (0x40000000 & ~outFlags2) != 0 ? 0 : 1;
            s32 v45 = field<s32>(work, 0x88);
            field<s32>(work, 0x84) = outFlags2;
            field<s32>(v45, 0x3C) = outFlags2 | 0x4000001C;
            if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
                sIdentityMtx34.m[0][0] = 1.0f;
                sIdentityMtx34.m[0][1] = 0.0f;
                sIdentityMtx34.m[0][2] = 0.0f;
                sIdentityMtx34.m[0][3] = 0.0f;
                sIdentityMtx34.m[1][0] = 0.0f;
                sIdentityMtx34.m[1][1] = 1.0f;
                sIdentityMtx34.m[1][2] = 0.0f;
                sIdentityMtx34.m[1][3] = 0.0f;
                sIdentityMtx34.m[2][0] = 0.0f;
                sIdentityMtx34.m[2][1] = 0.0f;
                sIdentityMtx34.m[2][2] = 1.0f;
                sIdentityMtx34.m[2][3] = 0.0f;
            }
            nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 64), &sIdentityMtx34);
            s32 isNoRotationYet2 = 1;
            s32 commonFlags2 = 0x7E0;
            field<f32>(work, 0x70) = 1.0f;
            field<f32>(work, 0x74) = 1.0f;
            field<f32>(work, 0x78) = 1.0f;
            field<s32>(work, 0x7C) = 0x801;
            field<s32>(work, 0x3C) = 0;
            s32 v49 = (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin);
            s32 animIndex3 = (v49 >> 2) - 1;
            if ((v49 >> 2) - 1 >= 0) {
                do {
                    void* animObject4 = mAnimObjectsBegin[animIndex3];
                    if (animObject4) {
                        f32 weight3 = mWeightsBegin[animIndex3];
                        field<f32>(work, 0x0) = scaleWeightRate * weight3;
                        field<f32>(work, 0x4) = rotateWeightRate * weight3;
                        field<f32>(work, 0x8) = translateWeightRate * weight3;
                        void* transformEvaluator = (void*)vcall<s32>(animObject4, 0x8);
                        do {
                            if ((s32)transformEvaluator == (s32)&sTransformAnimEvaluatorTypeInfo) {
                                transformEvaluator = animObject4;
                                break;
                            }
                            transformEvaluator = (void*)field<s32>(transformEvaluator, 0x0);
                        } while (transformEvaluator);
                        if (transformEvaluator) {
                            if (field<u8>(transformEvaluator, 0x5B) != 0) field<f32>(work, 0x0) = data_003B6694;
                            if (field<u8>(transformEvaluator, 0x5C) != 0) field<f32>(work, 0x4) = data_003B6694;
                            if (field<u8>(transformEvaluator, 0x5D) != 0) field<f32>(work, 0x8) = data_003B6694;
                        }
                        s32 isWeightZero3 = __builtin_fabsf(field<f32>(work, 0x0) - 0.0f) <= 0.001f && __builtin_fabsf(field<f32>(work, 0x4) - 0.0f) <= 0.001f && __builtin_fabsf(field<f32>(work, 0x8) - 0.0f) <= 0.001f ? 1 : 0;
                        if (isWeightZero3 == 0) {
                            s32 v53 = field<s32>(work, 0x7C);
                            field<s32>(work, 0x7C) = field<s32>(work, 0x80) == 0 ? v53 & ~0x40000000 : v53 | 0x40000000;
                            s32 source2 = vcall<s32>(animObject4, 0x18, (s32)work + 64, memberIndex);
                            if (source2 != 0) {
                                void* p6 = animObject4;
                                s32 v56 = 0;
                                field<s32>(work, 0x3C) = 1;
                                if ((u32)(s32)p6 != (u32)v56) {
                                    s32 typeInfo3 = vcall<s32>(animObject4, 0x8);
                                    while ((u32)typeInfo3 != (u32)(s32)&sTransformAnimEvaluatorTypeInfo) {
                                        typeInfo3 = field<s32>(typeInfo3, 0x0);
                                        p6 = (void*)typeInfo3;
                                        v56 = 0;
                                        if ((u32)(s32)p6 == (u32)v56) goto L154;
                                    }
                                    p6 = animObject4;
                                    v56 = 0;
                                    if ((u32)(s32)p6 != (u32)v56) {
                                        isTransformEvaluator2 = 1;
                                        goto L155;
                                    }
                                }
                            L154:;
                                isTransformEvaluator2 = 0;
                            L155:;
                                if ((isTransformEvaluator2 & isNoRotationYet2) != 0 && (16 & ~field<s32>(work, 0x7C)) != 0) {
                                    isNoRotationYet2 = 0;
                                    copy<6>((void*)((s32)work + 0xC), (void*)((s32)work + 64));
                                    copy<6>((void*)((s32)work + 0x24), (void*)((s32)work + 0x58));
                                }
                                s32 isContinue2 = vcall<s32>(operation, 0x8, field<s32>(work, 0x88), 0, source2, (s32)work);
                                if (isContinue2 == 0) break;
                                commonFlags2 &= field<s32>(work, 0x7C);
                            }
                        }
                    }
                    animIndex3--;
                } while (animIndex3 >= 0);
            }
            if (field<s32>(work, 0x80) == 0) field<s32>(field<s32>(work, 0x88), 0x3C) &= ~0x40000000;
            if (field<s32>(work, 0x3C) == 0) {
                field<s32>(field<s32>(work, 0x88), 0x3C) = field<s32>(field<s32>(work, 0x88), 0x3C) & ~0x1C | field<s32>(work, 0x84) & 0x1C;
                returnValue = NULL;
                return returnValue;
            }
            if (field<s32>(work, 0x80) == 0 && field<u8>(operation, 0x5) != 0 && vcall<s32>(operation, 0xC, field<s32>(work, 0x88), 0) == 0) nw::gfx::restoreDegenerateRotation((nw::gfx::CalculatedTransform*)field<s32>(work, 0x88), isNoRotationYet2 ^ 1, (sead::Matrix34f*)((s32)work + 0xC));
            resultFlags = commonFlags2 & 0x7E0 | field<s32>(field<s32>(work, 0x88), 0x3C) & ~0x7E0;
            result = field<s32>(work, 0x88);
            goto L35E;
        }
    }
L1BA:;
    returnValue = NULL;
    return returnValue;
L35E:;
    field<s32>(result, 0x3C) = resultFlags;
    returnValue = out;
    return returnValue;
}
