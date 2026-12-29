#include "Library/Nw/AnimInterpolatorParts.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/AnimInterpolator.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

nw::gfx::AnimInterpolator::~AnimInterpolator()
{
    mNormalizedWeightsEnd = mNormalizedWeightsBegin;
    nw::os::IAllocator* normalizedWeightAllocator = mNormalizedWeightAllocator;
    if (normalizedWeightAllocator) {
        f32* normalizedWeightsBegin = mNormalizedWeightsBegin;
        if (normalizedWeightsBegin) vcall<void>(normalizedWeightAllocator, 0xC, (s32)normalizedWeightsBegin);
    }
    mWeightsEnd = mWeightsBegin;
    nw::os::IAllocator* weightAllocator = mWeightAllocator;
    if (weightAllocator) {
        f32* weightsBegin = mWeightsBegin;
        if (weightsBegin) vcall<void>(weightAllocator, 0xC, (s32)weightsBegin);
    }
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::AnimInterpolator::getRuntimeTypeInfo()
{
    return &sAnimInterpolatorTypeInfo;
}

void* nw::gfx::AnimInterpolator::getResult(void* out, s32 memberIndex)
{
    f32 weight;
    s32 work[4];
    s32 memberValue[18];
    void* result;
    s32 blendedValue;
    nw::gfx::AnimGroup* animGroup = mAnimGroup;
    nw::anim::ResAnimGroup* resAnimGroup = animGroup->mResAnimGroup;
    s32 membersOffset = resAnimGroup->mMembersOffset;
    s32 member = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
    if (member != 0) {
        s32 memberNode = member + (memberIndex << 4);
        s32 memberOffset = field<s32>(memberNode, 0x28);
        member = memberOffset == 0 ? 0 : memberNode + memberOffset + 0x28;
    }
    void* blendOperation = animGroup->mBlendOperationsBegin[field<s32>(member, 0xC)];
    s32 animObjectsSize = (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin);
    if (blendOperation && field<u8>(blendOperation, 0x4) != 0) {
        f32 weightScale = 1.0f;
        if (!mIsWeightNormalizedPerMember) {
            s32 animIndex = 0;
            if (0 < animObjectsSize >> 2) {
                for (;;) {
                    void* firstAnimObject = mAnimObjectsBegin[animIndex];
                    if (firstAnimObject && vcall<s32>(firstAnimObject, 0x1C, memberIndex) != 0) break;
                    animIndex++;
                    if (animIndex >= (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin) >> 2) {
                        if (0 != 0) break;
                        goto LD9;
                    }
                }
                s32 v6 = mIsWeightDirty;
                s32 v7 = 0;
                if (v6 != v7) {
                    v6 = mIsNormalizationEnabled;
                    v7 = 0;
                    if (v6 != v7) {
                        f32* weightsBegin = mWeightsBegin;
                        f32 weightSum = 0.0f;
                        s32 i = 0;
                        s32 weightsSize = (s32)((u8*)mWeightsEnd + -(s32)weightsBegin);
                        while (i < weightsSize >> 2) {
                            f32* weightEntry = &weightsBegin[i];
                            i++;
                            weightSum = *weightEntry + weightSum;
                        }
                        f32 normalizeScale = weightScale;
                        if (__builtin_fabsf(weightSum - normalizeScale) > 0.001f && __builtin_fabsf(weightSum - 0.0f) > 0.001f) normalizeScale = normalizeScale / weightSum;
                        s32 j = 0;
                        v6 = j;
                        v7 = weightsSize >> 2;
                        while (v6 < v7) {
                            f32* normalizedWeightEntry = &mNormalizedWeightsBegin[j];
                            f32 ownWeight = mWeightsBegin[j];
                            j++;
                            *normalizedWeightEntry = ownWeight * normalizeScale;
                            v6 = j;
                            v7 = (s32)((u8*)mWeightsEnd + -(s32)mWeightsBegin) >> 2;
                        }
                        mIsWeightDirty = false;
                    }
                }
                s32 oldFlags = field<s32>(out, 0x4);
                field<s32>(out, 0x4) = oldFlags | 0x40000000;
                s32 isNestedBlend = (0x40000000 & ~oldFlags) != 0 ? 0 : 1;
                field<s32>(memberValue, 0x4) = 0;
                field<s32>(memberValue, 0x0) = (s32)data_003D9100;
                s32 blendObjectsSize = (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin);
                s32 blendIndex = (blendObjectsSize >> 2) - 1;
                if ((blendObjectsSize >> 2) - 1 >= 0) {
                    do {
                        f32 normalizedWeight = mNormalizedWeightsBegin[blendIndex];
                        weight = normalizedWeight;
                        s32 isZeroWeight = __builtin_fabsf(normalizedWeight) > 0.001f ? 0 : 1;
                        if (isZeroWeight == 0) {
                            s32 valueFlags = field<s32>(memberValue, 0x4);
                            field<s32>(memberValue, 0x4) = isNestedBlend == 0 ? valueFlags & ~0x40000000 : valueFlags | 0x40000000;
                            void* blendedAnimObject = mAnimObjectsBegin[blendIndex];
                            if (blendedAnimObject) {
                                blendedValue = vcall<s32>(blendedAnimObject, 0x18, (s32)memberValue, memberIndex);
                                if (blendedValue != 0) goto L146;
                            }
                            vcall<void>(blendOperation, 0x18, (s32)memberValue, (s32)mAnimGroup->mOriginalValues[memberIndex]);
                            blendedValue = (s32)memberValue;
                        L146:;
                            s32 isContinued = vcall<s32>(blendOperation, 0x8, (s32)out, (s32)work, blendedValue, (s32)&weight);
                            if (isContinued == 0) break;
                        }
                        blendIndex--;
                    } while (blendIndex >= 0);
                }
                if (isNestedBlend == 0) {
                    field<s32>(out, 0x4) &= ~0x40000000;
                    if (field<u8>(blendOperation, 0x5) != 0) vcall<void>(blendOperation, 0xC, (s32)out, (s32)work);
                }
                result = out;
                return result;
            }
        } else {
            f32 activeWeightSum = 0.0f;
            void* onlyAnimObject = NULL;
            void* activeNum = onlyAnimObject;
            void* objectIndex = onlyAnimObject;
            if ((s32)onlyAnimObject < animObjectsSize >> 2) {
                do {
                    void* checkedAnimObject = mAnimObjectsBegin[(s32)objectIndex];
                    if (checkedAnimObject) {
                        f32 activeWeight = mWeightsBegin[(s32)objectIndex];
                        s32 isZeroActiveWeight = __builtin_fabsf(activeWeight) > 0.001f ? 0 : 1;
                        if (isZeroActiveWeight == 0 && vcall<s32>(checkedAnimObject, 0x1C, memberIndex) != 0) {
                            activeWeightSum += activeWeight;
                            activeNum = (u8*)activeNum + 0x1;
                            onlyAnimObject = mAnimObjectsBegin[(s32)objectIndex];
                        }
                    }
                    objectIndex = (u8*)objectIndex + 0x1;
                } while ((s32)objectIndex < (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin) >> 2);
                if (activeNum) {
                    if ((u32)(s32)activeNum == (u32)1) {
                        result = (void*)vcall<s32>(onlyAnimObject, 0x18, (s32)out, memberIndex);
                        return result;
                    }
                    s32 v24 = bits(__builtin_fabsf(activeWeightSum - weightScale));
                    s32 v25 = 0x3A83126F;
                    if (v24 > v25) {
                        v24 = bits(__builtin_fabsf(activeWeightSum - 0.0f));
                        v25 = 0x3A83126F;
                        if (v24 > v25) weightScale = weightScale / activeWeightSum;
                    }
                    s32 oldOutFlags = field<s32>(out, 0x4);
                    field<s32>(out, 0x4) = oldOutFlags | 0x40000000;
                    field<s32>(memberValue, 0x4) = 0;
                    field<s32>(memberValue, 0x0) = (s32)data_003D9100;
                    s32 isBlended = 0;
                    void** animObjectsEnd = mAnimObjectsEnd;
                    void** animObjectsBegin5 = mAnimObjectsBegin;
                    s32 isNestedActiveBlend = (0x40000000 & ~oldOutFlags) != 0 ? 0 : 1;
                    s32 activeIndex = ((s32)((u8*)animObjectsEnd + -(s32)animObjectsBegin5) >> 2) - 1;
                    if (((s32)((u8*)animObjectsEnd + -(s32)animObjectsBegin5) >> 2) - 1 >= 0) {
                        do {
                            if (mAnimObjectsBegin[activeIndex]) {
                                f32 scaledWeight = mWeightsBegin[activeIndex] * weightScale;
                                weight = scaledWeight;
                                s32 isZeroScaledWeight = __builtin_fabsf(scaledWeight) > 0.001f ? 0 : 1;
                                if (isZeroScaledWeight == 0) {
                                    s32 activeValueFlags = field<s32>(memberValue, 0x4);
                                    field<s32>(memberValue, 0x4) = isNestedActiveBlend == 0 ? activeValueFlags & ~0x40000000 : activeValueFlags | 0x40000000;
                                    void* activeAnimObject = mAnimObjectsBegin[activeIndex];
                                    s32 activeValue = vcall<s32>(activeAnimObject, 0x18, (s32)memberValue, memberIndex);
                                    if (activeValue != 0) {
                                        isBlended = 1;
                                        s32 isActiveContinued = vcall<s32>(blendOperation, 0x8, (s32)out, (s32)work, activeValue, (s32)&weight);
                                        if (isActiveContinued == 0) break;
                                    }
                                }
                            }
                            activeIndex--;
                        } while (activeIndex >= 0);
                    }
                    if (isNestedActiveBlend == 0) field<s32>(out, 0x4) &= ~0x40000000;
                    if (isBlended != 0) {
                        if (isNestedActiveBlend == 0 && field<u8>(blendOperation, 0x5) != 0) vcall<void>(blendOperation, 0xC, (s32)out, (s32)work);
                        result = out;
                        return result;
                    }
                }
            }
        }
    } else {
        s32 overrideIndex = (animObjectsSize >> 2) - 1;
        if ((animObjectsSize >> 2) - 1 >= 0) {
            do {
                void* overrideAnimObject = mAnimObjectsBegin[overrideIndex];
                if (overrideAnimObject) {
                    result = (void*)vcall<s32>(overrideAnimObject, 0x18, (s32)out, memberIndex);
                    if (result) return result;
                }
                overrideIndex--;
            } while (overrideIndex >= 0);
        }
    }
LD9:;
    result = NULL;
    return result;
}
