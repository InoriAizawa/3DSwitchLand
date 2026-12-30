#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/BlendOperationBool.hpp"
#include "Library/Nw/BlendOperationFloat.hpp"
#include "Library/Nw/BlendOperationInt.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/BlendOperationTexture.hpp"
#include "Library/Nw/BlendOperationTransform.hpp"
#include "Library/Nw/BlendOperationVector2.hpp"
#include "Library/Nw/BlendOperationVector3.hpp"
#include "Library/Nw/IMaterialActivator.hpp"
#include "Library/Nw/TransformBlendOperationAccurateScale.hpp"
#include "Library/Nw/TransformBlendOperationAccurateScaleSlerp.hpp"
#include "Library/Nw/TransformBlendOperationSlerp.hpp"
#include "Library/Nw/TransformBlendOperationStandard.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D83CC[];
extern u8 data_003D84C4[];
extern u8 data_003D8550[];
extern u8 data_003D8574[];
extern u8 data_003D8598[];
extern u8 data_003D9110[];
extern u8 data_003D9134[];
extern u8 data_003D9158[];
extern u8 data_003D917C[];
extern u8 data_003D91A0[];
extern u8 data_003D91C4[];
extern u8 data_003D91F8[];
extern s32 sBlendOperationTransformGuard;
extern s32 sTransformBlendOperationAccurateScaleSlerpGuard;
extern s32 sTransformBlendOperationSlerpGuard;
extern s32 sTransformBlendOperationAccurateScaleGuard;
extern s32 sTransformBlendOperationStandardGuard;
extern s32 sBlendOperationTextureGuard;
extern s32 sBlendOperationRgbaColorGuard;
extern s32 sBlendOperationVector3Guard;
extern s32 sBlendOperationVector2Guard;
extern s32 sBlendOperationFloatGuard;
extern s32 sBlendOperationIntGuard;
extern s32 sBlendOperationBoolGuard;
extern nw::gfx::BlendOperationBool sBlendOperationBool;
extern nw::gfx::BlendOperationInt sBlendOperationInt;
extern nw::gfx::BlendOperationFloat sBlendOperationFloat;
extern nw::gfx::BlendOperationVector2 sBlendOperationVector2;
extern nw::gfx::BlendOperationVector3 sBlendOperationVector3;
extern nw::gfx::BlendOperationRgbaColor sBlendOperationRgbaColor;
extern nw::gfx::BlendOperationTexture sBlendOperationTexture;
extern nw::gfx::TransformBlendOperationStandard sTransformBlendOperationStandard;
extern nw::gfx::TransformBlendOperationAccurateScale sTransformBlendOperationAccurateScale;
extern nw::gfx::TransformBlendOperationSlerp sTransformBlendOperationSlerp;
extern nw::gfx::TransformBlendOperationAccurateScaleSlerp sTransformBlendOperationAccurateScaleSlerp;
extern nw::gfx::BlendOperationTransform sBlendOperationTransform;
extern s32 data_0042A4B8;

// Does nothing.
void nw::gfx::IMaterialActivator::finalize()
{

}

// The blend operations are made once, when the first group needs them.
s32 nw::gfx::AnimGroup::initialize(bool isCreateOriginalValues)
{
    s32 work[17];
    bool v16;
    bool v18;
    bool v20;
    bool v22;
    bool v24;
    bool v26;
    bool v28;
    bool v30;
    bool v32;
    bool v34;
    bool v36;
    nw::gfx::BlendOperationBool* operation;
    s32* newIndicesEnd;
    s32 movedIndex;
    void** newObjectsEnd;
    void* movedObject;
    void** newTargetsEnd;
    void* movedTarget;
    s32 originalValueResult;
    void* movedOriginalValue;
    field<s32>(work, 0x10) = 0;
    s32 blendOperationNum = mResAnimGroup->mBlendOperationNum;
    nw::os::IAllocator* allocator = mAllocator;
    s32 operationMemory = vcall<s32>(allocator, 0x8, blendOperationNum << 2, 4);
    s32 resultFlags = (s32)(s32)0x80000000;
    if (operationMemory != 0) {
        resultFlags = field<s32>(work, 0x10);
    } else {
        field<s32>(work, 0x10) = resultFlags;
    }
    field<s32>(work, 0x40) = resultFlags;
    if ((resultFlags & (s32)0x80000000) < 0) return field<s32>(work, 0x40);
    nw::os::IAllocator* allocator2 = mAllocator;
    field<s32>(work, 0x4) = operationMemory;
    field<s32>(work, 0x8) = operationMemory;
    s32 v4 = field<s32>(work, 0xC);
    field<s32>(work, 0x0) = (s32)allocator2;
    field<s32>(work, 0xC) = (blendOperationNum | v4 & (s32)0xC0000000) & 0x3FFFFFFF;
    if ((u32)(s32)&mBlendOperationAllocator != (u32)(s32)work) {
        s32 v5 = field<s32>(work, 0x4);
        s32 v6 = field<s32>(work, 0x8);
        field<s32>(work, 0x4) = (s32)mBlendOperationsBegin;
        s32 v7 = field<s32>(work, 0xC);
        s32 v8 = field<s32>(work, 0x0);
        field<s32>(work, 0x8) = (s32)mBlendOperationsEnd;
        field<s32>(work, 0xC) = mBlendOperationCapacity;
        field<s32>(work, 0x0) = (s32)mBlendOperationAllocator;
        mBlendOperationsBegin = (void**)v5;
        mBlendOperationsEnd = (void**)v6;
        mBlendOperationCapacity = v7;
        mBlendOperationAllocator = (nw::os::IAllocator*)v8;
    }
    field<s32>(work, 0x8) = field<s32>(work, 0x4);
    if (field<s32>(work, 0x0) != 0) {
        s32 v9 = field<s32>(work, 0x4);
        if (v9 != 0) {
            s32 v10 = field<s32>(work, 0x0);
            vcall<void>(v10, 0xC, v9);
        }
    }
    s32 i = 0;
    if (blendOperationNum > 0) {
        field<s32>(work, 0x3C) = (s32)data_003D9134;
        field<s32>(work, 0x38) = (s32)data_003D9110;
        field<s32>(work, 0x34) = (s32)data_003D9158;
        field<s32>(work, 0x30) = (s32)data_003D91A0;
        field<s32>(work, 0x2C) = (s32)data_003D91C4;
        field<s32>(work, 0x28) = (s32)data_003D91F8;
        field<s32>(work, 0x24) = (s32)data_003D917C;
        field<s32>(work, 0x20) = (s32)data_003D8550;
        field<s32>(work, 0x1C) = (s32)data_003D84C4;
        field<s32>(work, 0x18) = (s32)data_003D8598;
        field<s32>(work, 0x14) = (s32)data_003D83CC;
        do {
            nw::anim::ResAnimGroup* resAnimGroup = mResAnimGroup;
            s32 blendOperationsOffset = resAnimGroup->mBlendOperationsOffset;
            s32 operationType = field<s32>(blendOperationsOffset == 0 ? NULL : (u8*)resAnimGroup + blendOperationsOffset + 0x1C, i * 4);
            if ((sBlendOperationBoolGuard & 1) != 0) {
                if ((sBlendOperationIntGuard & 1) != 0) {
                    if ((sBlendOperationFloatGuard & 1) == 0) goto L8D;
                    if ((sBlendOperationVector2Guard & 1) == 0) goto LA0;
                    if ((sBlendOperationVector3Guard & 1) == 0) goto LB3;
                    if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                bool v14 = __cxa_guard_acquire(&sBlendOperationBoolGuard);
                if (!v14) {
                    if ((sBlendOperationIntGuard & 1) != 0) {
                        if ((sBlendOperationFloatGuard & 1) == 0) goto L8D;
                        if ((sBlendOperationVector2Guard & 1) == 0) goto LA0;
                        if ((sBlendOperationVector3Guard & 1) == 0) goto LB3;
                        if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                        if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                        if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                        if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                        if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                        if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                        if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                        goto L137;
                    }
                } else {
                    sBlendOperationBool.mCanBlend = true;
                    sBlendOperationBool.mNeedsNormalization = false;
                    (s32&)sBlendOperationBool = field<s32>(work, 0x3C);
                    if ((sBlendOperationIntGuard & 1) != 0) {
                        if ((sBlendOperationFloatGuard & 1) == 0) goto L8D;
                        if ((sBlendOperationVector2Guard & 1) == 0) goto LA0;
                        if ((sBlendOperationVector3Guard & 1) == 0) goto LB3;
                        if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                        if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                        if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                        if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                        if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                        if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                        if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                        goto L137;
                    }
                }
            }
            v16 = __cxa_guard_acquire(&sBlendOperationIntGuard);
            if (!v16) {
                if ((sBlendOperationFloatGuard & 1) != 0) {
                    if ((sBlendOperationVector2Guard & 1) == 0) goto LA0;
                    if ((sBlendOperationVector3Guard & 1) == 0) goto LB3;
                    if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sBlendOperationInt.mCanBlend = false;
                sBlendOperationInt.mNeedsNormalization = false;
                (s32&)sBlendOperationInt = field<s32>(work, 0x38);
                if ((sBlendOperationFloatGuard & 1) != 0) {
                    if ((sBlendOperationVector2Guard & 1) == 0) goto LA0;
                    if ((sBlendOperationVector3Guard & 1) == 0) goto LB3;
                    if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        L8D:;
            v18 = __cxa_guard_acquire(&sBlendOperationFloatGuard);
            if (!v18) {
                if ((sBlendOperationVector2Guard & 1) != 0) {
                    if ((sBlendOperationVector3Guard & 1) == 0) goto LB3;
                    if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sBlendOperationFloat.mCanBlend = true;
                sBlendOperationFloat.mNeedsNormalization = false;
                (s32&)sBlendOperationFloat = field<s32>(work, 0x34);
                if ((sBlendOperationVector2Guard & 1) != 0) {
                    if ((sBlendOperationVector3Guard & 1) == 0) goto LB3;
                    if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        LA0:;
            v20 = __cxa_guard_acquire(&sBlendOperationVector2Guard);
            if (!v20) {
                if ((sBlendOperationVector3Guard & 1) != 0) {
                    if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sBlendOperationVector2.mCanBlend = true;
                sBlendOperationVector2.mNeedsNormalization = false;
                (s32&)sBlendOperationVector2 = field<s32>(work, 0x30);
                if ((sBlendOperationVector3Guard & 1) != 0) {
                    if ((sBlendOperationRgbaColorGuard & 1) == 0) goto LC6;
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        LB3:;
            v22 = __cxa_guard_acquire(&sBlendOperationVector3Guard);
            if (!v22) {
                if ((sBlendOperationRgbaColorGuard & 1) != 0) {
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sBlendOperationVector3.mCanBlend = true;
                sBlendOperationVector3.mNeedsNormalization = false;
                (s32&)sBlendOperationVector3 = field<s32>(work, 0x2C);
                if ((sBlendOperationRgbaColorGuard & 1) != 0) {
                    if ((sBlendOperationTextureGuard & 1) == 0) goto LD9;
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        LC6:;
            v24 = __cxa_guard_acquire(&sBlendOperationRgbaColorGuard);
            if (!v24) {
                if ((sBlendOperationTextureGuard & 1) != 0) {
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sBlendOperationRgbaColor.mCanBlend = true;
                sBlendOperationRgbaColor.mNeedsNormalization = false;
                (s32&)sBlendOperationRgbaColor = field<s32>(work, 0x28);
                if ((sBlendOperationTextureGuard & 1) != 0) {
                    if ((sTransformBlendOperationStandardGuard & 1) == 0) goto LEC;
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        LD9:;
            v26 = __cxa_guard_acquire(&sBlendOperationTextureGuard);
            if (!v26) {
                if ((sTransformBlendOperationStandardGuard & 1) != 0) {
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sBlendOperationTexture.mCanBlend = false;
                sBlendOperationTexture.mNeedsNormalization = false;
                (s32&)sBlendOperationTexture = field<s32>(work, 0x24);
                if ((sTransformBlendOperationStandardGuard & 1) != 0) {
                    if ((sTransformBlendOperationAccurateScaleGuard & 1) == 0) goto LFE;
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        LEC:;
            v28 = __cxa_guard_acquire(&sTransformBlendOperationStandardGuard);
            if (!v28) {
                if ((sTransformBlendOperationAccurateScaleGuard & 1) != 0) {
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sTransformBlendOperationStandard.mCanBlend = true;
                sTransformBlendOperationStandard.mNeedsNormalization = true;
                (s32&)sTransformBlendOperationStandard = (s32)data_003D8574;
                if ((sTransformBlendOperationAccurateScaleGuard & 1) != 0) {
                    if ((sTransformBlendOperationSlerpGuard & 1) == 0) goto L111;
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        LFE:;
            v30 = __cxa_guard_acquire(&sTransformBlendOperationAccurateScaleGuard);
            if (!v30) {
                if ((sTransformBlendOperationSlerpGuard & 1) != 0) {
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sTransformBlendOperationAccurateScale.mCanBlend = true;
                sTransformBlendOperationAccurateScale.mNeedsNormalization = true;
                (s32&)sTransformBlendOperationAccurateScale = field<s32>(work, 0x20);
                if ((sTransformBlendOperationSlerpGuard & 1) != 0) {
                    if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) == 0) goto L124;
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        L111:;
            v32 = __cxa_guard_acquire(&sTransformBlendOperationSlerpGuard);
            if (!v32) {
                if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) != 0) {
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            } else {
                sTransformBlendOperationSlerp.mCanBlend = true;
                sTransformBlendOperationSlerp.mNeedsNormalization = true;
                (s32&)sTransformBlendOperationSlerp = field<s32>(work, 0x1C);
                if ((sTransformBlendOperationAccurateScaleSlerpGuard & 1) != 0) {
                    if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
                    goto L137;
                }
            }
        L124:;
            v34 = __cxa_guard_acquire(&sTransformBlendOperationAccurateScaleSlerpGuard);
            if (!v34) {
                if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
            } else {
                sTransformBlendOperationAccurateScaleSlerp.mCanBlend = true;
                sTransformBlendOperationAccurateScaleSlerp.mNeedsNormalization = true;
                (s32&)sTransformBlendOperationAccurateScaleSlerp = field<s32>(work, 0x18);
                if ((sBlendOperationTransformGuard & 1) != 0) goto L14A;
            }
        L137:;
            v36 = __cxa_guard_acquire(&sBlendOperationTransformGuard);
            if (v36) {
                sBlendOperationTransform.mCanBlend = true;
                sBlendOperationTransform.mNeedsNormalization = true;
                (s32&)sBlendOperationTransform = field<s32>(work, 0x14);
                sBlendOperationTransform.mOperation.mCanBlend = true;
                sBlendOperationTransform.mOperation.mNeedsNormalization = true;
                data_0042A4B8 = (s32)data_003D8574;
            }
        L14A:;
            switch (operationType) {
            case 0:
                operation = &sBlendOperationBool;
                break;
            case 1:
                operation = (nw::gfx::BlendOperationBool*)&sBlendOperationInt;
                break;
            case 2:
                operation = (nw::gfx::BlendOperationBool*)&sBlendOperationFloat;
                break;
            case 3:
                operation = (nw::gfx::BlendOperationBool*)&sBlendOperationRgbaColor;
                break;
            case 4:
                operation = (nw::gfx::BlendOperationBool*)&sBlendOperationTransform;
                break;
            case 5:
                operation = (nw::gfx::BlendOperationBool*)&sBlendOperationVector2;
                break;
            case 6:
                operation = (nw::gfx::BlendOperationBool*)&sBlendOperationVector3;
                break;
            case 7:
                operation = (nw::gfx::BlendOperationBool*)&sBlendOperationTexture;
                break;
            case 8:
                operation = (nw::gfx::BlendOperationBool*)&sTransformBlendOperationStandard;
                break;
            case 9:
                operation = (nw::gfx::BlendOperationBool*)&sTransformBlendOperationSlerp;
                break;
            case 10:
                operation = (nw::gfx::BlendOperationBool*)&sTransformBlendOperationAccurateScale;
                break;
            case 11:
                operation = (nw::gfx::BlendOperationBool*)&sTransformBlendOperationAccurateScaleSlerp;
                break;
            default:
                operation = NULL;
                break;
            }
            void** blendOperationsEnd = mBlendOperationsEnd;
            i++;
            mBlendOperationsEnd = &blendOperationsEnd[1];
            if (blendOperationsEnd) *blendOperationsEnd = operation;
        } while (i < blendOperationNum);
    }
    s32 memberNum = mResAnimGroup->mMemberNum;
    nw::os::IAllocator* allocator3 = mAllocator;
    s32 memberBytes = memberNum << 2;
    s32 indexMemory = vcall<s32>(allocator3, 0x8, memberNum << 2, 4);
    if (indexMemory == 0) field<s32>(work, 0x10) = field<s32>(work, 0x40) | (s32)0x80000000;
    s32 result = field<s32>(work, 0x10);
    if ((result & (s32)0x80000000) >= 0) {
        nw::os::IAllocator* allocator4 = mAllocator;
        field<s32>(work, 0x4) = indexMemory;
        field<s32>(work, 0x8) = indexMemory;
        s32 v42 = (field<s32>(work, 0xC) & (s32)0xC0000000 | memberNum) & 0x3FFFFFFF;
        field<s32>(work, 0x0) = (s32)allocator4;
        field<s32>(work, 0xC) = v42;
        if ((u32)(s32)&mTargetIndexAllocator != (u32)(s32)work) {
            s32 v43 = field<s32>(work, 0x4);
            s32 v44 = field<s32>(work, 0x8);
            field<s32>(work, 0x4) = (s32)mTargetIndicesBegin;
            s32 v45 = field<s32>(work, 0xC);
            s32 v46 = field<s32>(work, 0x0);
            field<s32>(work, 0x8) = (s32)mTargetIndicesEnd;
            field<s32>(work, 0xC) = mTargetIndexCapacity;
            field<s32>(work, 0x0) = (s32)mTargetIndexAllocator;
            mTargetIndicesBegin = (s32*)v43;
            mTargetIndicesEnd = (s32*)v44;
            mTargetIndexCapacity = v45;
            mTargetIndexAllocator = (nw::os::IAllocator*)v46;
        }
        field<s32>(work, 0x8) = field<s32>(work, 0x4);
        if (field<s32>(work, 0x0) != 0) {
            s32 v47 = field<s32>(work, 0x4);
            if (v47 != 0) {
                s32 v48 = field<s32>(work, 0x0);
                vcall<void>(v48, 0xC, v47);
            }
        }
        s32* targetIndicesBegin = mTargetIndicesBegin;
        if (memberNum >= (s32)((u8*)mTargetIndicesEnd + -(s32)targetIndicesBegin) >> 2) {
            s32 indexCapacity = memberNum;
            if ((s32)(mTargetIndexCapacity & 0x3FFFFFFF) < memberNum) {
                if (mTargetIndexAllocator && (s32)(mTargetIndexCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* targetIndexAllocator = mTargetIndexAllocator;
                    s32 newIndices = vcall<s32>(targetIndexAllocator, 0x8, memberBytes, 32);
                    s32* targetIndicesEnd = mTargetIndicesEnd;
                    s32* targetIndicesBegin2 = mTargetIndicesBegin;
                    s32 oldIndexNum = 0;
                    if (targetIndicesBegin2 != targetIndicesEnd) {
                        s32 indexDest = newIndices;
                        do {
                            s32 v56 = indexDest;
                            if (v56 != 0) movedIndex = *targetIndicesBegin2;
                            targetIndicesBegin2 = &targetIndicesBegin2[1];
                            if (v56 != 0) field<s32>(indexDest, 0x0) = movedIndex;
                            indexDest += 4;
                        } while (targetIndicesBegin2 != targetIndicesEnd);
                        oldIndexNum = (s32)((u8*)mTargetIndicesEnd + -(s32)mTargetIndicesBegin) >> 2;
                    }
                    s32* targetIndicesBegin3 = mTargetIndicesBegin;
                    if (targetIndicesBegin3) {
                        nw::os::IAllocator* targetIndexAllocator2 = mTargetIndexAllocator;
                        vcall<void>(targetIndexAllocator2, 0xC, (s32)targetIndicesBegin3);
                    }
                    mTargetIndicesBegin = (s32*)newIndices;
                    mTargetIndicesEnd = (s32*)(newIndices + (oldIndexNum << 2));
                    mTargetIndexCapacity = mTargetIndexCapacity & (s32)0xC0000000 | indexCapacity;
                } else {
                    indexCapacity = mTargetIndexCapacity & 0x3FFFFFFF;
                }
            }
            newIndicesEnd = &mTargetIndicesBegin[indexCapacity];
        } else {
            newIndicesEnd = &targetIndicesBegin[(memberNum < 0 ? 0 : memberNum)];
        }
        mTargetIndicesEnd = newIndicesEnd;
        nw::os::IAllocator* allocator5 = mAllocator;
        s32 objectMemory = vcall<s32>(allocator5, 0x8, memberBytes, 4);
        if (objectMemory == 0) field<s32>(work, 0x10) = result | (s32)0x80000000;
        result = field<s32>(work, 0x10);
        if ((result & (s32)0x80000000) >= 0) {
            nw::os::IAllocator* allocator6 = mAllocator;
            field<s32>(work, 0x4) = objectMemory;
            field<s32>(work, 0x8) = objectMemory;
            s32 v61 = (field<s32>(work, 0xC) & (s32)0xC0000000 | memberNum) & 0x3FFFFFFF;
            field<s32>(work, 0x0) = (s32)allocator6;
            field<s32>(work, 0xC) = v61;
            if ((u32)(s32)&mTargetObjectAllocator != (u32)(s32)work) {
                s32 v62 = field<s32>(work, 0x4);
                s32 v63 = field<s32>(work, 0x8);
                field<s32>(work, 0x4) = (s32)mTargetObjectsBegin;
                s32 v64 = field<s32>(work, 0xC);
                s32 v65 = field<s32>(work, 0x0);
                field<s32>(work, 0x8) = (s32)mTargetObjectsEnd;
                field<s32>(work, 0xC) = mTargetObjectCapacity;
                field<s32>(work, 0x0) = (s32)mTargetObjectAllocator;
                mTargetObjectsBegin = (void**)v62;
                mTargetObjectsEnd = (void**)v63;
                mTargetObjectCapacity = v64;
                mTargetObjectAllocator = (nw::os::IAllocator*)v65;
            }
            field<s32>(work, 0x8) = field<s32>(work, 0x4);
            if (field<s32>(work, 0x0) != 0) {
                s32 v66 = field<s32>(work, 0x4);
                if (v66 != 0) {
                    s32 v67 = field<s32>(work, 0x0);
                    vcall<void>(v67, 0xC, v66);
                }
            }
            void** targetObjectsBegin = mTargetObjectsBegin;
            if (memberNum >= (s32)((u8*)mTargetObjectsEnd + -(s32)targetObjectsBegin) >> 2) {
                s32 objectCapacity = memberNum;
                if ((s32)(mTargetObjectCapacity & 0x3FFFFFFF) < memberNum) {
                    if (mTargetObjectAllocator && (s32)(mTargetObjectCapacity >> 0x1E) == 1) {
                        nw::os::IAllocator* targetObjectAllocator = mTargetObjectAllocator;
                        s32 newObjects = vcall<s32>(targetObjectAllocator, 0x8, memberBytes, 32);
                        void** targetObjectsEnd = mTargetObjectsEnd;
                        void** targetObjectsBegin2 = mTargetObjectsBegin;
                        s32 oldObjectNum = 0;
                        if (targetObjectsBegin2 != targetObjectsEnd) {
                            s32 objectDest = newObjects;
                            do {
                                s32 v75 = objectDest;
                                if (v75 != 0) movedObject = *targetObjectsBegin2;
                                targetObjectsBegin2 = &targetObjectsBegin2[1];
                                if (v75 != 0) field<s32>(objectDest, 0x0) = (s32)movedObject;
                                objectDest += 4;
                            } while (targetObjectsBegin2 != targetObjectsEnd);
                            oldObjectNum = (s32)((u8*)mTargetObjectsEnd + -(s32)mTargetObjectsBegin) >> 2;
                        }
                        void** targetObjectsBegin3 = mTargetObjectsBegin;
                        if (targetObjectsBegin3) {
                            nw::os::IAllocator* targetObjectAllocator2 = mTargetObjectAllocator;
                            vcall<void>(targetObjectAllocator2, 0xC, (s32)targetObjectsBegin3);
                        }
                        mTargetObjectsBegin = (void**)newObjects;
                        mTargetObjectsEnd = (void**)(newObjects + (oldObjectNum << 2));
                        mTargetObjectCapacity = mTargetObjectCapacity & (s32)0xC0000000 | objectCapacity;
                    } else {
                        objectCapacity = mTargetObjectCapacity & 0x3FFFFFFF;
                    }
                }
                newObjectsEnd = &mTargetObjectsBegin[objectCapacity];
            } else {
                newObjectsEnd = &targetObjectsBegin[(memberNum < 0 ? 0 : memberNum)];
            }
            mTargetObjectsEnd = newObjectsEnd;
            nw::os::IAllocator* allocator7 = mAllocator;
            s32 targetMemory = vcall<s32>(allocator7, 0x8, memberBytes, 4);
            if (targetMemory == 0) field<s32>(work, 0x10) = result | (s32)0x80000000;
            result = field<s32>(work, 0x10);
            if ((result & (s32)0x80000000) >= 0) {
                nw::os::IAllocator* allocator8 = mAllocator;
                field<s32>(work, 0x4) = targetMemory;
                field<s32>(work, 0x8) = targetMemory;
                s32 v80 = (field<s32>(work, 0xC) & (s32)0xC0000000 | memberNum) & 0x3FFFFFFF;
                field<s32>(work, 0x0) = (s32)allocator8;
                field<s32>(work, 0xC) = v80;
                if ((u32)(s32)&mTargetAllocator != (u32)(s32)work) {
                    s32 v81 = field<s32>(work, 0x4);
                    s32 v82 = field<s32>(work, 0x8);
                    field<s32>(work, 0x4) = (s32)mTargetsBegin;
                    s32 v83 = field<s32>(work, 0xC);
                    s32 v84 = field<s32>(work, 0x0);
                    field<s32>(work, 0x8) = (s32)mTargetsEnd;
                    field<s32>(work, 0xC) = mTargetCapacity;
                    field<s32>(work, 0x0) = (s32)mTargetAllocator;
                    mTargetsBegin = (void**)v81;
                    mTargetsEnd = (void**)v82;
                    mTargetCapacity = v83;
                    mTargetAllocator = (nw::os::IAllocator*)v84;
                }
                field<s32>(work, 0x8) = field<s32>(work, 0x4);
                if (field<s32>(work, 0x0) != 0) {
                    s32 v85 = field<s32>(work, 0x4);
                    if (v85 != 0) {
                        s32 v86 = field<s32>(work, 0x0);
                        vcall<void>(v86, 0xC, v85);
                    }
                }
                void** targetsBegin = mTargetsBegin;
                if (memberNum >= (s32)((u8*)mTargetsEnd + -(s32)targetsBegin) >> 2) {
                    s32 targetCapacity = memberNum;
                    if ((s32)(mTargetCapacity & 0x3FFFFFFF) < memberNum) {
                        if (mTargetAllocator && (s32)(mTargetCapacity >> 0x1E) == 1) {
                            nw::os::IAllocator* targetAllocator = mTargetAllocator;
                            s32 newTargets = vcall<s32>(targetAllocator, 0x8, memberBytes, 32);
                            void** targetsEnd = mTargetsEnd;
                            void** targetsBegin2 = mTargetsBegin;
                            s32 oldTargetNum = 0;
                            if (targetsBegin2 != targetsEnd) {
                                s32 targetDest = newTargets;
                                do {
                                    s32 v94 = targetDest;
                                    if (v94 != 0) movedTarget = *targetsBegin2;
                                    targetsBegin2 = &targetsBegin2[1];
                                    if (v94 != 0) field<s32>(targetDest, 0x0) = (s32)movedTarget;
                                    targetDest += 4;
                                } while (targetsBegin2 != targetsEnd);
                                oldTargetNum = (s32)((u8*)mTargetsEnd + -(s32)mTargetsBegin) >> 2;
                            }
                            void** targetsBegin3 = mTargetsBegin;
                            if (targetsBegin3) {
                                nw::os::IAllocator* targetAllocator2 = mTargetAllocator;
                                vcall<void>(targetAllocator2, 0xC, (s32)targetsBegin3);
                            }
                            mTargetsBegin = (void**)newTargets;
                            mTargetsEnd = (void**)(newTargets + (oldTargetNum << 2));
                            mTargetCapacity = mTargetCapacity & (s32)0xC0000000 | targetCapacity;
                        } else {
                            targetCapacity = mTargetCapacity & 0x3FFFFFFF;
                        }
                    }
                    newTargetsEnd = &mTargetsBegin[targetCapacity];
                } else {
                    newTargetsEnd = &targetsBegin[(memberNum < 0 ? 0 : memberNum)];
                }
                mTargetsEnd = newTargetsEnd;
                if (isCreateOriginalValues) {
                    nw::os::IAllocator* allocator9 = mAllocator;
                    s32 originalValueMemory = vcall<s32>(allocator9, 0x8, memberBytes, 4);
                    if (originalValueMemory != 0) {
                        originalValueResult = field<s32>(work, 0x10);
                    } else {
                        originalValueResult = result | (s32)0x80000000;
                        field<s32>(work, 0x10) = originalValueResult;
                    }
                    if ((originalValueResult & (s32)0x80000000) < 0) return originalValueResult;
                    nw::os::IAllocator* allocator10 = mAllocator;
                    field<s32>(work, 0x4) = originalValueMemory;
                    field<s32>(work, 0x8) = originalValueMemory;
                    s32 v100 = (field<s32>(work, 0xC) & (s32)0xC0000000 | memberNum) & 0x3FFFFFFF;
                    field<s32>(work, 0x0) = (s32)allocator10;
                    field<s32>(work, 0xC) = v100;
                    if ((u32)(s32)&mOriginalValueAllocator != (u32)(s32)work) {
                        s32 v101 = field<s32>(work, 0x4);
                        s32 v102 = field<s32>(work, 0x8);
                        field<s32>(work, 0x4) = (s32)mOriginalValues;
                        s32 v103 = field<s32>(work, 0xC);
                        s32 v104 = field<s32>(work, 0x0);
                        field<s32>(work, 0x8) = (s32)mOriginalValuesEnd;
                        field<s32>(work, 0xC) = mOriginalValueCapacity;
                        field<s32>(work, 0x0) = (s32)mOriginalValueAllocator;
                        mOriginalValues = (void**)v101;
                        mOriginalValuesEnd = (void**)v102;
                        mOriginalValueCapacity = v103;
                        mOriginalValueAllocator = (nw::os::IAllocator*)v104;
                    }
                    field<s32>(work, 0x8) = field<s32>(work, 0x4);
                    if (field<s32>(work, 0x0) != 0) {
                        s32 v105 = field<s32>(work, 0x4);
                        if (v105 != 0) {
                            s32 v106 = field<s32>(work, 0x0);
                            vcall<void>(v106, 0xC, v105);
                        }
                    }
                    void** originalValues = mOriginalValues;
                    if (memberNum >= (s32)((u8*)mOriginalValuesEnd + -(s32)originalValues) >> 2) {
                        if ((s32)(mOriginalValueCapacity & 0x3FFFFFFF) < memberNum) {
                            if (mOriginalValueAllocator && (s32)(mOriginalValueCapacity >> 0x1E) == 1) {
                                nw::os::IAllocator* originalValueAllocator = mOriginalValueAllocator;
                                s32 newOriginalMemory = vcall<s32>(originalValueAllocator, 0x8, memberBytes, 32);
                                void** originalValues2 = mOriginalValues;
                                void** originalValuesEnd = mOriginalValuesEnd;
                                s32 newOriginalValues = newOriginalMemory;
                                s32 oldOriginalValueNum = 0;
                                if (originalValues2 != originalValuesEnd) {
                                    s32 originalValueDest = newOriginalValues;
                                    do {
                                        s32 v114 = originalValueDest;
                                        if (v114 != 0) movedOriginalValue = *originalValues2;
                                        originalValues2 = &originalValues2[1];
                                        if (v114 != 0) field<s32>(originalValueDest, 0x0) = (s32)movedOriginalValue;
                                        originalValueDest += 4;
                                    } while (originalValues2 != originalValuesEnd);
                                    originalValues2 = mOriginalValues;
                                    oldOriginalValueNum = (s32)((u8*)mOriginalValuesEnd + -(s32)originalValues2) >> 2;
                                }
                                if (originalValues2) {
                                    nw::os::IAllocator* originalValueAllocator2 = mOriginalValueAllocator;
                                    vcall<void>(originalValueAllocator2, 0xC, (s32)originalValues2);
                                }
                                mOriginalValues = (void**)newOriginalValues;
                                mOriginalValuesEnd = (void**)(newOriginalValues + (oldOriginalValueNum << 2));
                                mOriginalValueCapacity = mOriginalValueCapacity & (s32)0xC0000000 | memberNum;
                            } else {
                                memberNum = mOriginalValueCapacity & 0x3FFFFFFF;
                            }
                        }
                        mOriginalValuesEnd = &mOriginalValues[memberNum];
                    } else {
                        if (memberNum < 0) memberNum = 0;
                        mOriginalValuesEnd = &originalValues[memberNum];
                    }
                }
                return field<s32>(work, 0x10);
            }
        }
    }
    return result;
}
