#include "Library/Model/AnimPlayerSklParts.hpp"

#include "Library/Animation/AnimInterpTableStart.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Model/EmptyResAnim.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Model/JointFunctorCallback.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/AnimInterpolator.hpp"
#include "Library/Nw/C_003D91E8.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Library/Nw/PlayPolicyLoop.hpp"
#include "Library/Nw/PlayPolicyOnetime.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/SkeletalModel.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern f32 data_003AEB90;
extern f32 data_003AEB94;
extern u8 data_003D8008[];
extern u8 data_003D82A4[];
extern u8 data_003D830C[];
extern u8 data_003D8414[];
extern u8 data_003D8500[];
extern u8 data_003D9388[];

bool al::AnimPlayerSkl::updatePlaying()
{
    nw::gfx::TransformAnimEvaluator* animObj12;
    bool isPlaying = mIsPlaying;
    if (isPlaying) {
        if (mAnimObj) {
            nw::gfx::TransformAnimEvaluator* animObj = getAnimObj(0);
            if ((u32)(s32)animObj->mAnimFrameController.mPlayPolicy == (u32)(s32)&nw::gfx::playPolicyOnetime) {
                C_003D91E8* c_003D91E8 = &getAnimObj(0)->unk30;
                if (field<f32>(c_003D91E8, 0x18) <= field<f32>(c_003D91E8, 0x8)) goto L20;
            }
            animObj12 = getAnimObj(0);
            if (!(animObj12->mAnimFrameController.mStepFrame <= 0.0f)) return true;
        L20:;
            nw::gfx::SkeletalModel* gfxModel = mGfxModel;
            nw::gfx::AnimBinding* animBinding = gfxModel->mAnimBinding;
            s32 skeletalAnimGroupIndex = gfxModel->mSkeletalAnimGroupIndex;
            if (skeletalAnimGroupIndex >= 0 && skeletalAnimGroupIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2) {
                s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
                if (maxAnimObjectNumPerGroup > 0) animBinding->mAnimObjectsBegin[skeletalAnimGroupIndex * maxAnimObjectNumPerGroup] = NULL;
            }
            isPlaying = false;
            mIsPlaying = isPlaying;
            return isPlaying;
        }
        return true;
    }
    return isPlaying;
}

void al::AnimPlayerSkl::calcAnim()
{
    if (!mIsPlaying || mIsUpdated) return;
    mInterpTable->update();
    nw::gfx::TransformAnimEvaluator* animObj = mAnimObj;
    if (!animObj) animObj = (nw::gfx::TransformAnimEvaluator*)mBlender;
    animObj->updateFrame();
}

al::AnimPlayerSkl* al::AnimPlayerSkl::tryCreate(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator, s32 blendAnimMax)
{
    void* p;
    if (resModel->unk98->unk0->unk64 <= 0) {
        p = NULL;
    } else {
        p = new al::AnimPlayerSkl(resModel, (nw::gfx::SkeletalModel*)gfxModel, allocator, blendAnimMax);
    }
    return (al::AnimPlayerSkl*)p;
}

al::AnimPlayerSkl::AnimPlayerSkl(S_001C34A0_* resModel, nw::gfx::SkeletalModel* gfxModel, nw::os::IAllocator* allocator, s32 blendAnimMax)
{
    S_002A63D0 description;
    S_002A63D0 blendDescription;
    s32 b50[5];
    s32 animBlender;
    void* animObjectsBegin2;
    void** animObjectsEnd2;
    void* anim;
    s32 v2 = 0;
    mGfxModel = gfxModel;
    mAnimObj = (nw::gfx::TransformAnimEvaluator*)v2;
    mBlender = (nw::gfx::AnimInterpolator*)v2;
    mBlendAnimObjs.mPtrNum = v2;
    mBlendAnimObjs.mPtrNumMax = v2;
    mBlendAnimObjs.mPtrs = (void**)v2;
    mInterpTable = (al::AnimInterpTable*)v2;
    void* p = operator new(0x18);
    void* p2 = p;
    if (p2) {
        nw::gfx::SkeletalModel* gfxModel2 = mGfxModel;
        nw::gfx::Skeleton* skeleton = gfxModel2->mSkeleton;
        nw::gfx::ResTransformNode* resource = gfxModel2->mResource;
        if (resource && (0x40000092 & ~resource->mTypeInfo) != 0) resource = NULL;
        s32 v4 = field<s32>(resource, 0xE0);
        new (p2) al::AnimInterpTable(allocator, field<s32>(v4 != 0 ? (u8*)resource + v4 + 0xE0 : (u8*)(void*)v2, 0x18), skeleton);
        p = p2;
    }
    mInterpTable = (al::AnimInterpTable*)p;
    s32 animNum = resModel->unk98->unk0->unk64;
    al::AnimResourceTable* p4 = new al::AnimResourceTable(animNum);
    s32 maxMemberNum = 0;
    s32 v10 = maxMemberNum;
    mResourceTable = p4;
    if (animNum > 0) {
        do {
            S_001C34A0__98_0* s_001C34A0__98_0 = resModel->unk98->unk0;
            const char* animName = (const char*)field<s32>(s_001C34A0__98_0, 0x68);
            s32 v11 = (s32)(animName ? (u8*)s_001C34A0__98_0 + (s32)animName + 0x68 : (u8*)(void*)v2);
            if (v11 == 0) {
                anim = NULL;
            } else {
                s32 v12 = v11 + (v10 << 4);
                animName = (const char*)field<s32>(v12, 0x28);
                anim = animName ? (void*)&animName[v12 + 40] : (void*)v2;
            }
            s32 v13 = (s32)((u8*)anim + 0x8);
            s32 v14 = field<s32>(anim, 0x8);
            if (v14 != 0) animName = (const char*)(v14 + v13);
            al::AnimResourceTable* resourceTable = mResourceTable;
            if (v14 == 0) animName = NULL;
            resourceTable->add(animName, anim);
            s32 v17 = field<s32>(anim, 0x18);
            v10++;
            if (maxMemberNum < v17) maxMemberNum = v17;
        } while (v10 < animNum);
    }
    nw::gfx::AnimGroup* skeletalAnimGroup = gfxModel->mSkeletalAnimGroup;
    nw::anim::ResAnim* resAnim = al::createEmptyResAnim(allocator, "SkeletalAnimation");
    field<s32>(b50, 0x10) = (s32)resAnim;
    if (blendAnimMax <= 1) {
        description.unk4 = 64;
        description.unk8 = 64;
        description.unkC = v2;
        description.unk0 = field<s32>(b50, 0x10);
        description.unk4 = skeletalAnimGroup->mResAnimGroup->mMemberNum;
        description.unk8 = maxMemberNum;
        description.unkC = 1;
        nw::gfx::TransformAnimEvaluator* evaluator = nw::gfx::createTransformAnimEvaluator(&description, allocator);
        mAnimObj = evaluator;
        nw::gfx::ResTransformNode* resource2 = mGfxModel->mResource;
        if (resource2 && (0x40000092 & ~resource2->mTypeInfo) != 0) resource2 = NULL;
        s32 v20 = field<s32>(resource2, 0xE0);
        s32 v21 = (s32)((u8*)resource2 + 0xE0);
        if (v20 != 0) v2 = v20 + v21;
        if ((2 & ~field<s32>(v2, 0x28)) != 0) evaluator->mIsIgnoreTranslate = true;
        nw::gfx::TransformAnimEvaluator* animObj = mAnimObj;
        animObj->tryBind(skeletalAnimGroup);
    } else {
        s32 v24 = (s32)resAnim & ~0xFF | v2;
        s32 v25 = vcall<s32>(allocator, 0x8, 0x44, 4);
        if (v25 == 0) {
            animBlender = v2;
        } else {
            field<s32>(v25, 0xC) = 2;
            animBlender = v25;
            field<s32>(v25, 0x0) = (s32)data_003D8008;
            field<s32>(v25, 0x4) = (s32)allocator;
            field<s32>(v25, 0x8) = v2;
            s32 v28 = 0;
            field<s32>(v25, 0x10) = v2;
            field<s32>(v25, 0x14) = v2;
            field<s32>(v25, 0x18) = v2;
            field<s32>(v25, 0x1C) &= 0;
            field<s32>(animBlender, 0x0) = (s32)data_003D82A4;
            field<s32>(animBlender, 0x20) = v2;
            field<s32>(animBlender, 0x24) = v2;
            field<s32>(animBlender, 0x28) = v2;
            field<s32>(animBlender, 0x2C) &= 0;
            field<s32>(animBlender, 0x30) = v2;
            field<s32>(animBlender, 0x34) = v2;
            field<s32>(animBlender, 0x38) = v2;
            field<s32>(animBlender, 0x3C) &= 0;
            field<u8>(animBlender, 0x40) = v2;
            field<u8>(animBlender, 0x41) = v2;
            field<u8>(animBlender, 0x42) = 1;
            field<s32>(animBlender, 0x0) = (s32)data_003D8500;
            s32 v29 = field<s32>(animBlender, 0x4);
            s32 v30 = vcall<s32>(v29, 0x8, blendAnimMax << 2, 4);
            if (v30 == 0) v28 |= (s32)0x80000000;
            if ((v28 & (s32)0x80000000) >= 0) {
                f32 x41 = field<f32>(animBlender, 0x4);
                s32 v32 = animBlender + 16;
                field<f32>(b50, 0x0) = x41;
                field<s32>(b50, 0x4) = v30;
                field<s32>(b50, 0x8) = v30;
                field<s32>(b50, 0xC) = (field<s32>(b50, 0xC) & (s32)0xC0000000 | blendAnimMax) & 0x3FFFFFFF;
                if (v32 != (s32)b50) {
                    f32 x42 = field<f32>(b50, 0x4);
                    f32 x43 = field<f32>(b50, 0x8);
                    f32 x44 = field<f32>(b50, 0xC);
                    field<s32>(b50, 0x4) = field<s32>(v32, 0x4);
                    field<s32>(b50, 0x8) = field<s32>(v32, 0x8);
                    field<s32>(b50, 0xC) = field<s32>(v32, 0xC);
                    field<s32>(b50, 0x0) = field<s32>(v32, 0x0);
                    field<f32>(v32, 0x0) = x41;
                    field<f32>(v32, 0x4) = x42;
                    field<f32>(v32, 0x8) = x43;
                    field<f32>(v32, 0xC) = x44;
                }
                field<s32>(b50, 0x8) = field<s32>(b50, 0x4);
                if (field<s32>(b50, 0x0) != 0 && field<s32>(b50, 0x4) != 0) {
                    s32 v33 = field<s32>(b50, 0x0);
                    vcall<void>(v33, 0xC, field<s32>(b50, 0x4));
                }
            }
            if ((v28 & (s32)0x80000000) >= 0) {
                s32 v36 = field<s32>(animBlender, 0x4);
                s32 v38 = vcall<s32>(v36, 0x8, blendAnimMax << 2, 4);
                if (v38 == 0) {
                    v28 |= (s32)0x80000000;
                    if ((v28 & (s32)0x80000000) < 0) goto L158;
                }
                s32 v39 = animBlender + 32;
                field<s32>(b50, 0x0) = field<s32>(animBlender, 0x4);
                s32 v40 = field<s32>(b50, 0xC);
                field<s32>(b50, 0x4) = v38;
                s32 v41 = (v40 & (s32)0xC0000000 | blendAnimMax) & 0x3FFFFFFF;
                field<s32>(b50, 0x8) = v38;
                field<s32>(b50, 0xC) = v41;
                if (v39 != (s32)b50) {
                    f32 x53 = field<f32>(b50, 0x4);
                    f32 x54 = field<f32>(b50, 0x8);
                    f32 x55 = field<f32>(b50, 0x0);
                    field<s32>(b50, 0x4) = field<s32>(v39, 0x4);
                    field<s32>(b50, 0x8) = field<s32>(v39, 0x8);
                    field<s32>(b50, 0xC) = field<s32>(v39, 0xC);
                    field<s32>(b50, 0x0) = field<s32>(v39, 0x0);
                    field<f32>(v39, 0x0) = x55;
                    field<f32>(v39, 0x4) = x53;
                    field<f32>(v39, 0x8) = x54;
                    field<s32>(v39, 0xC) = v41;
                }
                field<s32>(b50, 0x8) = field<s32>(b50, 0x4);
                if (field<s32>(b50, 0x0) != 0 && field<s32>(b50, 0x4) != 0) {
                    s32 v42 = field<s32>(b50, 0x0);
                    vcall<void>(v42, 0xC, field<s32>(b50, 0x4));
                }
                s32 i = 0;
                if (blendAnimMax > 0) {
                    s32 v45 = animBlender + 32;
                    for (;;) {
                        f32 x60 = 1.0f;
                        for (;;) {
                            s32 v46 = field<s32>(v45, 0x8);
                            i++;
                            field<s32>(v45, 0x8) = v46 + 4;
                            if (v46 != 0) field<f32>(v46, 0x0) = x60;
                            if (i >= blendAnimMax) goto L107;
                            v45 = animBlender + 32;
                            if (i == 0) break;
                            x60 = 0.0f;
                        }
                    }
                }
            L107:;
                s32 v47 = field<s32>(animBlender, 0x4);
                s32 v49 = vcall<s32>(v47, 0x8, blendAnimMax << 2, 4);
                if (v49 == 0) v28 |= (s32)0x80000000;
                if ((v28 & (s32)0x80000000) >= 0) {
                    s32 v50 = field<s32>(animBlender, 0x4);
                    field<s32>(b50, 0x4) = v49;
                    field<s32>(b50, 0x8) = v49;
                    s32 v51 = animBlender + 0x30;
                    s32 v52 = (field<s32>(b50, 0xC) & (s32)0xC0000000 | blendAnimMax) & 0x3FFFFFFF;
                    field<s32>(b50, 0x0) = v50;
                    field<s32>(b50, 0xC) = v52;
                    if (v51 != (s32)b50) {
                        f32 x65 = field<f32>(b50, 0x4);
                        f32 x66 = field<f32>(b50, 0x8);
                        f32 x67 = field<f32>(b50, 0xC);
                        field<s32>(b50, 0x4) = field<s32>(v51, 0x4);
                        field<s32>(b50, 0x8) = field<s32>(v51, 0x8);
                        field<s32>(b50, 0xC) = field<s32>(v51, 0xC);
                        field<s32>(b50, 0x0) = field<s32>(v51, 0x0);
                        field<s32>(v51, 0x0) = v50;
                        field<f32>(v51, 0x4) = x65;
                        field<f32>(v51, 0x8) = x66;
                        field<f32>(v51, 0xC) = x67;
                    }
                    field<s32>(b50, 0x8) = field<s32>(b50, 0x4);
                    if (field<s32>(b50, 0x0) != 0 && field<s32>(b50, 0x4) != 0) {
                        s32 v53 = field<s32>(b50, 0x0);
                        vcall<void>(v53, 0xC, field<s32>(b50, 0x4));
                    }
                    s32 j = 0;
                    if (blendAnimMax > 0) {
                        s32 v56 = animBlender + 0x30;
                        for (;;) {
                            f32 x72 = 1.0f;
                            for (;;) {
                                s32 v57 = field<s32>(v56, 0x8);
                                j++;
                                field<s32>(v56, 0x8) = v57 + 4;
                                if (v57 != 0) field<f32>(v57, 0x0) = x72;
                                if (j >= blendAnimMax) goto L156;
                                v56 = animBlender + 0x30;
                                if (j == 0) break;
                                x72 = 0.0f;
                            }
                        }
                    }
                L156:;
                    field<u8>(animBlender, 0x40) = v24;
                }
            }
        }
    L158:;
        mBlender = (nw::gfx::AnimInterpolator*)animBlender;
        vcall<void>(animBlender, 0xC, (s32)skeletalAnimGroup);
        sead::allocatePtrArrayBuffer(&mBlendAnimObjs, blendAnimMax, sead::Heap::getCurrent(), 4);
        for (s32 k = 0; k < blendAnimMax; k++) {
            blendDescription.unk4 = 64;
            blendDescription.unk8 = 64;
            s32 v61 = field<s32>(b50, 0x10);
            s32 v62 = 0;
            blendDescription.unkC = v62;
            blendDescription.unk0 = v61;
            blendDescription.unk4 = skeletalAnimGroup->mResAnimGroup->mMemberNum;
            blendDescription.unk8 = maxMemberNum;
            blendDescription.unkC = 1;
            nw::gfx::TransformAnimEvaluator* blendEvaluator = nw::gfx::createTransformAnimEvaluator(&blendDescription, allocator);
            nw::gfx::ResTransformNode* resource3 = mGfxModel->mResource;
            if (resource3 && (0x40000092 & ~resource3->mTypeInfo) != 0) resource3 = NULL;
            s32 v64 = field<s32>(resource3, 0xE0);
            s32 v65 = (s32)((u8*)resource3 + 0xE0);
            if (v64 != 0) v62 = v64 + v65;
            s32 v66 = field<s32>(v62, 0x28) & 2;
            if ((s32)((u32)v66 >> 1) == 0) blendEvaluator->mIsIgnoreTranslate = true;
            blendEvaluator->tryBind(skeletalAnimGroup);
            s32 ptrNum = mBlendAnimObjs.mPtrNum;
            if (ptrNum < mBlendAnimObjs.mPtrNumMax) {
                mBlendAnimObjs.mPtrs[ptrNum] = blendEvaluator;
                mBlendAnimObjs.mPtrNum++;
            }
            nw::gfx::AnimInterpolator* blender = mBlender;
            u32 animObjectCapacity = blender->mAnimObjectCapacity;
            if ((s32)(animObjectCapacity & 0x3FFFFFFF) <= (s32)((u8*)blender->mAnimObjectsEnd + -(s32)blender->mAnimObjectsBegin) >> 2) {
                s32 v69 = (s32)(animObjectCapacity & 0x3FFFFFFF) != 0 ? (s32)((animObjectCapacity & 0x3FFFFFFF) << 1) : 1;
                if ((s32)(animObjectCapacity & 0x3FFFFFFF) < v69) {
                    if (!blender->mAnimObjectAllocator || (s32)(animObjectCapacity & (s32)0xC0000000) != 0x40000000) goto L1DC;
                    nw::os::IAllocator* animObjectAllocator = blender->mAnimObjectAllocator;
                    s32 description2 = vcall<s32>(animObjectAllocator, 0x8, v69 << 2, 32);
                    void** animObjectsBegin = blender->mAnimObjectsBegin;
                    void** animObjectsEnd = blender->mAnimObjectsEnd;
                    s32 v72 = 0;
                    if (animObjectsBegin != animObjectsEnd) {
                        s32 v73 = description2;
                        do {
                            s32 v74 = v73;
                            if (v74 != 0) animObjectsBegin2 = *animObjectsBegin;
                            animObjectsBegin = &animObjectsBegin[1];
                            if (v74 != 0) field<s32>(v73, 0x0) = (s32)animObjectsBegin2;
                            v73 += 4;
                        } while (animObjectsBegin != animObjectsEnd);
                        v72 = (s32)((u8*)blender->mAnimObjectsEnd + -(s32)blender->mAnimObjectsBegin) >> 2;
                    }
                    void** animObjectsBegin3 = blender->mAnimObjectsBegin;
                    if (animObjectsBegin3) {
                        nw::os::IAllocator* animObjectAllocator2 = blender->mAnimObjectAllocator;
                        vcall<void>(animObjectAllocator2, 0xC, (s32)animObjectsBegin3);
                    }
                    blender->mAnimObjectsBegin = (void**)description2;
                    blender->mAnimObjectsEnd = (void**)(description2 + (v72 << 2));
                    blender->mAnimObjectCapacity = blender->mAnimObjectCapacity & (s32)0xC0000000 | v69;
                }
            }
            animObjectsEnd2 = blender->mAnimObjectsEnd;
            if (animObjectsEnd2) *animObjectsEnd2 = blendEvaluator;
            blender->mAnimObjectsEnd = &blender->mAnimObjectsEnd[1];
        L1DC:;
        }
        nw::gfx::SkeletalModel* gfxModel3 = mGfxModel;
        nw::gfx::AnimInterpolator* blender2 = mBlender;
        nw::gfx::AnimBinding* animBinding = gfxModel3->mAnimBinding;
        s32 skeletalAnimGroupIndex = gfxModel3->mSkeletalAnimGroupIndex;
        if (skeletalAnimGroupIndex >= 0 && skeletalAnimGroupIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2) {
            s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
            if (maxAnimObjectNumPerGroup > 0) animBinding->mAnimObjectsBegin[skeletalAnimGroupIndex * maxAnimObjectNumPerGroup] = blender2;
        }
    }
}

// Goes from the pose the joint had when the new animation started to the new one's.
bool al::AnimInterpTable::interpJoint(sead::Matrix34f* transform, s32 jointIndex)
{
    s32 be0[45];
    sead::Matrix34f* prevTransform;
    f32 prevQuatRate;
    s32 isNegativeDot;
    s32 restInterpFrame = mRestInterpFrame;
    if (restInterpFrame <= 0) return false;
    s32 interpFrameMax = mInterpFrameMax;
    s32 prevTransforms = field<s32>(this, 0x0);
    s32 jointNum = field<s32>(prevTransforms, 0x0);
    s32 m = bits(transform->m[1][3]);
    if ((u32)jointNum > (u32)jointIndex) prevTransform = (sead::Matrix34f*)(field<s32>(prevTransforms, 0x4) + (jointIndex << 6));
    s32 m2 = bits(transform->m[0][3]);
    s32 m3 = bits(transform->m[2][3]);
    if ((u32)jointNum <= (u32)jointIndex) prevTransform = NULL;
    field<s32>(be0, 0x88) = m2;
    field<s32>(be0, 0x8C) = m;
    field<s32>(be0, 0x90) = m3;
    f32 rate = (f32)(interpFrameMax - restInterpFrame + 1) / (f32)interpFrameMax;
    s32 m4 = bits(prevTransform->m[1][3]);
    s32 m5 = bits(prevTransform->m[2][3]);
    field<s32>(be0, 0x38) = bits(prevTransform->m[0][3]);
    field<s32>(be0, 0x3C) = m4;
    field<s32>(be0, 0x40) = m5;
    f32 prevRate = 1.0f - rate;
    ((sead::Vector3f*)((s32)be0 + 4))->setMul(*(sead::Vector3f*)((s32)be0 + 0x38), prevRate);
    copy<3>((void*)((s32)be0 + 0x2C), (void*)((s32)be0 + 4));
    ((sead::Vector3f*)be0)->setMul(*(sead::Vector3f*)((s32)be0 + 0x88), rate);
    copy<3>((void*)((s32)be0 + 0x18), be0);
    ((sead::Vector3f*)be0)->setAdd(*(sead::Vector3f*)((s32)be0 + 0x2C), *(sead::Vector3f*)((s32)be0 + 0x18));
    f32 x13 = field<f32>(be0, 0x4);
    f32 x14 = field<f32>(be0, 0x8);
    transform->m[0][3] = field<f32>(be0, 0x0);
    transform->m[1][3] = x13;
    transform->m[2][3] = x14;
    field<s32>(transform, 0x3C) |= 0x800;
    makeQuat((sead::Quatf*)be0, prevTransform);
    makeQuat((sead::Quatf*)((s32)be0 + 0x48), transform);
    f32 quatRate = rate;
    f32 dot = field<f32>(be0, 0x0) * field<f32>(be0, 0x48) + field<f32>(be0, 0x4) * field<f32>(be0, 0x4C) + field<f32>(be0, 0x8) * field<f32>(be0, 0x50) + field<f32>(be0, 0xC) * field<f32>(be0, 0x54);
    if (dot > 1.0f) {
        dot = 1.0f;
    } else if (dot < -1.0f) {
        dot = -1.0f;
    }
    if (dot < 0.0f) {
        dot = -dot;
        isNegativeDot = 1;
    } else {
        isNegativeDot = 0;
    }
    f32 angle = acosF(dot);
    f32 sinAngle = sinF(angle);
    f32 absSinAngle = sinAngle;
    if (!(sinAngle > 0.0f)) absSinAngle = -absSinAngle;
    if (absSinAngle < 1.1920929e-7f) {
        prevQuatRate = prevRate;
    } else {
        f32 x35 = 1.0f / sinAngle;
        prevQuatRate = sinF(angle - quatRate * angle) * x35;
        quatRate = sinF(quatRate * angle) * x35;
    }
    f32 x42 = field<f32>(be0, 0x48);
    f32 x43 = field<f32>(be0, 0x0) * prevQuatRate;
    if (isNegativeDot != 0) quatRate = -quatRate;
    field<f32>(be0, 0x98) = x43 + quatRate * x42;
    field<f32>(be0, 0x9C) = field<f32>(be0, 0x4) * prevQuatRate + quatRate * field<f32>(be0, 0x4C);
    field<f32>(be0, 0xA0) = field<f32>(be0, 0x8) * prevQuatRate + quatRate * field<f32>(be0, 0x50);
    field<f32>(be0, 0xA4) = field<f32>(be0, 0xC) * prevQuatRate + quatRate * field<f32>(be0, 0x54);
    makeRotation((sead::Matrix34f*)((s32)be0 + 0x58), (sead::Quatf*)((s32)be0 + 0x98));
    transform->m[0][0] = field<f32>(be0, 0x58);
    transform->m[1][0] = field<f32>(be0, 0x68);
    transform->m[2][0] = field<f32>(be0, 0x78);
    transform->m[0][1] = field<f32>(be0, 0x5C);
    transform->m[1][1] = field<f32>(be0, 0x6C);
    transform->m[2][1] = field<f32>(be0, 0x7C);
    transform->m[0][2] = field<f32>(be0, 0x60);
    transform->m[1][2] = field<f32>(be0, 0x70);
    transform->m[2][2] = field<f32>(be0, 0x80);
    field<s32>(transform, 0x3C) |= 0x800;
    ((sead::Vector3f*)((s32)be0 + 4))->setMul(*(sead::Vector3f*)((u8*)prevTransform + 0x30), prevRate);
    copy<3>((void*)((s32)be0 + 0x2C), (void*)((s32)be0 + 4));
    ((sead::Vector3f*)be0)->setMul(*(sead::Vector3f*)((u8*)transform + 0x30), rate);
    copy<3>((void*)((s32)be0 + 0x18), be0);
    ((sead::Vector3f*)be0)->setAdd(*(sead::Vector3f*)((s32)be0 + 0x2C), *(sead::Vector3f*)((s32)be0 + 0x18));
    copy<3>((u8*)transform + 0x30, be0);
    field<s32>(transform, 0x3C) |= 0x800;
    return true;
}

void al::AnimInterpTable::update()
{
    s32 restInterpFrame = mRestInterpFrame;
    if (restInterpFrame > 0) mRestInterpFrame = restInterpFrame - 1;
}

al::AnimInterpTable::AnimInterpTable(nw::os::IAllocator* allocator, s32 jointNum, nw::gfx::Skeleton* skeleton)
{
    void* begin2;
    void* prevTransforms;
    void* p = operator new(8);
    if (!p) {
        prevTransforms = NULL;
    } else {
        prevTransforms = p;
        void* p3 = operator new[](jointNum << 6);
        if (p3) constructArray(p3, (void*)&construct<nw::gfx::CalculatedTransform>, 64, jointNum);
        if (jointNum > 0 && p3) {
            field<s32>(prevTransforms, 0x4) = (s32)p3;
            field<s32>(prevTransforms, 0x0) = jointNum;
        }
    }
    field<s32>(this, 0x0) = (s32)prevTransforms;
    void* interpFrames = operator new(0x14);
    if (interpFrames) {
        field<s32>(interpFrames, 0x0) = 0;
        field<s32>(interpFrames, 0x4) = 0;
        field<s32>(interpFrames, 0x8) = 0;
        field<s32>(interpFrames, 0xC) = 0;
        field<s32>(interpFrames, 0x10) = 0;
    }
    mInterpFrames = (sead::StrTreeMap*)interpFrames;
    al::JointFunctorCallback* jointCallback = new al::JointFunctorCallback(allocator, skeleton);
    field<s32>(this, 0x8) = (s32)jointCallback;
    mRestInterpFrame = 0;
    mInterpFrameMax = 0;
    mDefaultInterpFrame = 0;
    f32 x21 = data_003AEB90;
    f32 x22 = data_003AEB94;
    void* delegate = operator new(16);
    if (delegate) {
        field<s32>(delegate, 0x4) = (s32)this;
        field<f32>(delegate, 0x8) = x21;
        field<f32>(delegate, 0xC) = x22;
        field<s32>(delegate, 0x0) = (s32)data_003D9388;
    }
    field<s32>(jointCallback, 0xC) = (s32)delegate;
    nw::ut::MoveArray* callbacks = skeleton->mPreCalculateCallbacks;
    f32 x27 = field<f32>(this, 0x8);
    u32 capacity = callbacks->mCapacity;
    if ((s32)(capacity & 0x3FFFFFFF) <= (s32)((u8*)callbacks->mEnd + -(s32)callbacks->mBegin) >> 2) {
        s32 v8 = (s32)(capacity & 0x3FFFFFFF) != 0 ? (s32)((capacity & 0x3FFFFFFF) << 1) : 1;
        if ((s32)(capacity & 0x3FFFFFFF) < v8) {
            if (!callbacks->mAllocator || (s32)(capacity & (s32)0xC0000000) != 0x40000000) return;
            nw::os::IAllocator* allocator2 = callbacks->mAllocator;
            s32 v10 = vcall<s32>(allocator2, 0x8, v8 << 2, 32);
            s32 v11 = 0;
            void** begin = callbacks->mBegin;
            void** end = callbacks->mEnd;
            if (begin != end) {
                s32 v12 = v10;
                do {
                    s32 v13 = v12;
                    if (v13 != 0) begin2 = *begin;
                    begin = &begin[1];
                    if (v13 != 0) field<s32>(v12, 0x0) = (s32)begin2;
                    v12 += 4;
                } while (begin != end);
                v11 = (s32)((u8*)callbacks->mEnd + -(s32)callbacks->mBegin) >> 2;
            }
            void** begin3 = callbacks->mBegin;
            if (begin3) {
                nw::os::IAllocator* allocator3 = callbacks->mAllocator;
                vcall<void>(allocator3, 0xC, (s32)begin3);
            }
            callbacks->mEnd = (void**)(v10 + (v11 << 2));
            callbacks->mBegin = (void**)v10;
            callbacks->mCapacity = callbacks->mCapacity & (s32)0xC0000000 | v8;
        }
    }
    void** end2 = callbacks->mEnd;
    if (end2) (f32&)*end2 = x27;
    callbacks->mEnd = &callbacks->mEnd[1];
}

nw::gfx::TransformAnimEvaluator* al::AnimPlayerSkl::getAnimObj(s32 index)
{
    nw::gfx::TransformAnimEvaluator* animObj = mAnimObj;
    if (animObj) return animObj;
    void* animObjectsBegin = mBlender->mAnimObjectsBegin[index];
    if (animObjectsBegin) {
        s32 v = vcall<s32>(animObjectsBegin, 0x8);
        while ((u32)v != (u32)(s32)&sTransformAnimEvaluatorTypeInfo) {
            v = field<s32>(v, 0x0);
            if (v == 0) return NULL;
        }
        return (nw::gfx::TransformAnimEvaluator*)animObjectsBegin;
    }
    return NULL;
}

nw::gfx::TransformAnimEvaluator* nw::gfx::createTransformAnimEvaluator(S_002A63D0* description, nw::os::IAllocator* allocator)
{
    s32 b38[4];
    s32 v71;
    s32 v11;
    s32 v = vcall<s32>(allocator, 0x8, 0x70, 4);
    if (v != 0) {
        s32 v3 = v;
        field<s32>(v3, 0xC) = 1;
        field<s32>(v3, 0x8) = 0;
        field<s32>(v3, 0x0) = (s32)data_003D830C;
        field<s32>(v3, 0x4) = (s32)allocator;
        field<s32>(v3, 0x10) = 0;
        field<s32>(v3, 0x14) = 0;
        field<s32>(v3, 0x18) = 0;
        s32 v4 = field<s32>(v3, 0x1C);
        field<s32>(v3, 0x20) = 0;
        field<s32>(v3, 0x1C) = v4 & 0;
        field<s32>(v3, 0x24) = 0;
        field<s32>(v3, 0x28) = 0;
        field<s32>(v3, 0x2C) &= 0;
        field<s32>(v3, 0x30) = (s32)data_003D91E8;
        field<s32>(v3, 0x34) = (s32)data_003D921C;
        field<f32>(v3, 0x3C) = 0.0f;
        field<f32>(v3, 0x38) = 0.0f;
        field<f32>(v3, 0x40) = 1.0f;
        s32 v5 = 0;
        field<f32>(v3, 0x44) = 0.0f;
        field<f32>(v3, 0x48) = 1.0f;
        field<s32>(v3, 0x50) = 0;
        field<s32>(v3, 0x4C) = (s32)&nw::gfx::playPolicyOnetime;
        field<s32>(v3, 0x54) = 0;
        field<u8>(v3, 0x58) = 1;
        field<u8>(v3, 0x59) = 0;
        field<u8>(v3, 0x5A) = 0;
        field<s32>(v3, 0x0) = (s32)data_003D8414;
        field<u8>(v3, 0x5B) = 0;
        field<u8>(v3, 0x5C) = 0;
        field<u8>(v3, 0x5D) = 0;
        field<s32>(v3, 0x60) = 0;
        field<s32>(v3, 0x64) = 0;
        field<s32>(v3, 0x68) = 0;
        field<s32>(v3, 0x6C) &= 0;
        s32 v6 = description->unk0;
        s32 v7 = description->unk8;
        s32 v8 = description->unk4;
        s32 v9 = (s8)description->unkC;
        field<s32>(v3, 0x54) = v6;
        field<f32>(v3, 0x40) = 1.0f;
        field<f32>(v3, 0x44) = 0.0f;
        field<s32>(v3, 0x48) = field<s32>(v6, 0x14);
        field<f32>(v3, 0x3C) = 0.0f;
        field<f32>(v3, 0x38) = 0.0f;
        u8 v10 = field<u8>(v6, 0x10);
        if (v10 == 0) {
            v11 = (s32)&nw::gfx::playPolicyOnetime;
        } else {
            if (v10 != 1) goto L55;
            v11 = (s32)&nw::gfx::playPolicyLoop;
        }
        field<s32>(v3, 0x4C) = v11;
    L55:;
        field<u8>(v3, 0x58) = 1;
        s32 v12 = field<s32>(v3, 0x4);
        s32 v14 = vcall<s32>(v12, 0x8, v8 << 2, 4);
        if (v14 == 0) v5 |= (s32)0x80000000;
        if ((v5 & (s32)0x80000000) >= 0) {
            s32 v15 = field<s32>(v3, 0x4);
            field<s32>(b38, 0x4) = v14;
            field<s32>(b38, 0x8) = v14;
            s32 v16 = (field<s32>(b38, 0xC) & (s32)0xC0000000 | v8) & 0x3FFFFFFF;
            field<s32>(b38, 0x0) = v15;
            field<s32>(b38, 0xC) = v16;
            if (v3 + 16 != (s32)b38) {
                s32 v17 = field<s32>(b38, 0x0);
                s32 v19 = field<s32>(b38, 0x4);
                s32 v20 = field<s32>(b38, 0x8);
                s32 v18 = field<s32>(b38, 0xC);
                field<s32>(b38, 0x4) = field<s32>(v3, 0x14);
                field<s32>(b38, 0x8) = field<s32>(v3, 0x18);
                field<s32>(b38, 0xC) = field<s32>(v3, 0x1C);
                field<s32>(b38, 0x0) = field<s32>(v3, 0x10);
                field<s32>(v3, 0x10) = v17;
                field<s32>(v3, 0x14) = v19;
                field<s32>(v3, 0x18) = v20;
                field<s32>(v3, 0x1C) = v18;
            }
            field<s32>(b38, 0x8) = field<s32>(b38, 0x4);
            if (field<s32>(b38, 0x0) != 0 && field<s32>(b38, 0x4) != 0) {
                s32 v21 = field<s32>(b38, 0x0);
                vcall<void>(v21, 0xC, field<s32>(b38, 0x4));
            }
            s32 v24 = field<s32>(v3, 0x4);
            s32 v26 = vcall<s32>(v24, 0x8, v7 << 2, 4);
            if (v26 == 0) v5 |= (s32)0x80000000;
            if ((v5 & (s32)0x80000000) >= 0) {
                s32 v27 = field<s32>(v3, 0x4);
                field<s32>(b38, 0x4) = v26;
                field<s32>(b38, 0x8) = v26;
                s32 v28 = (field<s32>(b38, 0xC) & (s32)0xC0000000 | v7) & 0x3FFFFFFF;
                field<s32>(b38, 0x0) = v27;
                field<s32>(b38, 0xC) = v28;
                if (v3 + 32 != (s32)b38) {
                    f32 x17 = field<f32>(b38, 0x4);
                    f32 x18 = field<f32>(b38, 0x8);
                    field<f32>(b38, 0x4) = field<f32>(v3, 0x24);
                    field<f32>(b38, 0x8) = field<f32>(v3, 0x28);
                    field<f32>(b38, 0xC) = field<f32>(v3, 0x2C);
                    field<f32>(b38, 0x0) = field<f32>(v3, 0x20);
                    field<f32>(v3, 0x24) = x17;
                    field<f32>(v3, 0x28) = x18;
                    field<s32>(v3, 0x2C) = v28;
                    field<s32>(v3, 0x20) = v27;
                }
                field<s32>(b38, 0x8) = field<s32>(b38, 0x4);
                if (field<s32>(b38, 0x0) != 0 && field<s32>(b38, 0x4) != 0) {
                    s32 v29 = field<s32>(b38, 0x0);
                    vcall<void>(v29, 0xC, field<s32>(b38, 0x4));
                }
            }
        }
        if ((v5 & (s32)0x80000000) >= 0 && v9 != 0) {
            s32 v32 = field<s32>(v3, 0x4);
            s32 v34 = vcall<s32>(v32, 0x8, v7 << 6, 4);
            if (v34 != 0) {
                s32 v35 = field<s32>(v3, 0x4);
                field<s32>(b38, 0x4) = v34;
                field<s32>(b38, 0x8) = v34;
                s32 v36 = (field<s32>(b38, 0xC) & (s32)0xC0000000 | v7) & 0x3FFFFFFF;
                field<s32>(b38, 0x0) = v35;
                field<s32>(b38, 0xC) = v36;
                if (v3 + 0x60 != (s32)b38) {
                    s32 v37 = field<s32>(b38, 0x0);
                    s32 v39 = field<s32>(b38, 0x4);
                    s32 v40 = field<s32>(b38, 0x8);
                    s32 v38 = field<s32>(b38, 0xC);
                    field<s32>(b38, 0x4) = field<s32>(v3, 0x64);
                    field<s32>(b38, 0x8) = field<s32>(v3, 0x68);
                    field<s32>(b38, 0xC) = field<s32>(v3, 0x6C);
                    field<s32>(b38, 0x0) = field<s32>(v3, 0x60);
                    field<s32>(v3, 0x60) = v37;
                    field<s32>(v3, 0x64) = v39;
                    field<s32>(v3, 0x68) = v40;
                    field<s32>(v3, 0x6C) = v38;
                }
                s32 v41 = field<s32>(b38, 0x4);
                s32 v42 = field<s32>(b38, 0x8);
                s32 v43 = (s32)((u32)v42 > (u32)v41 ? (s32)((u32)((v42 - v41) * 0x2000000) >> 0x1F) : 0) + 1;
                s32 v44 = (v42 - v41 >> 6) + 1;
                while (v44 > v43) {
                    v43 += 2;
                }
                field<s32>(b38, 0x8) = v41;
                s32 v45 = field<s32>(b38, 0x0);
                if (v45 != 0) {
                    s32 v46 = field<s32>(b38, 0x4);
                    if (v46 != 0) vcall<void>(v45, 0xC, v46);
                }
                s32 v49 = field<s32>(v3, 0x64);
                s32 v50 = field<s32>(description->unk0, 0x18);
                s32 v51 = field<s32>(v3, 0x68) - v49;
                if (v50 >= v51 >> 6) {
                    if ((field<s32>(v3, 0x6C) & 0x3FFFFFFF) < v50) {
                        if (field<s32>(v3, 0x60) != 0 && (field<s32>(v3, 0x6C) & (s32)0xC0000000) == 0x40000000) {
                            s32 v52 = field<s32>(v3, 0x60);
                            s32 v54 = vcall<s32>(v52, 0x8, v50 << 6, 32);
                            s32 v55 = field<s32>(v3, 0x64);
                            s32 v56 = field<s32>(v3, 0x68);
                            s32 v57 = 0;
                            s32 v58 = v55;
                            s32 v59 = v56;
                            if (v58 != v59) {
                                s32 v60 = v54;
                                do {
                                    sead::Matrix34f* matrix34f = (sead::Matrix34f*)v60;
                                    if (matrix34f) {
                                        nn::math::MTX34Copy(matrix34f, (sead::Matrix34f*)v55);
                                        s32 v62 = field<s32>(v55, 0x34);
                                        s32 v63 = field<s32>(v55, 0x38);
                                        field<s32>(v60, 0x30) = field<s32>(v55, 0x30);
                                        field<s32>(v60, 0x34) = v62;
                                        field<s32>(v60, 0x38) = v63;
                                        field<s32>(v60, 0x3C) = field<s32>(v55, 0x3C);
                                    }
                                    v55 += 64;
                                    v58 = v55;
                                    v59 = v56;
                                    v60 += 64;
                                } while (v58 != v59);
                                v57 = field<s32>(v3, 0x68) - field<s32>(v3, 0x64) >> 6;
                            }
                            s32 v64 = field<s32>(v3, 0x64);
                            if (v64 != 0) {
                                s32 v65 = field<s32>(v3, 0x60);
                                vcall<void>(v65, 0xC, v64);
                            }
                            field<s32>(v3, 0x68) = v54 + (v57 << 6);
                            field<s32>(v3, 0x64) = v54;
                            field<s32>(v3, 0x6C) = field<s32>(v3, 0x6C) & (s32)0xC0000000 | v50;
                        } else {
                            v50 = field<s32>(v3, 0x6C) & 0x3FFFFFFF;
                        }
                    }
                    s32 v68 = field<s32>(v3, 0x68) - field<s32>(v3, 0x64) >> 6;
                    while (v68 < v50) {
                        s32 v69 = field<s32>(v3, 0x64);
                        sead::Matrix34f* matrix34f2 = (sead::Matrix34f*)(v69 + (v68 << 6));
                        if (v69 + (v68 << 6) != 0) {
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
                            nn::math::MTX34Copy(matrix34f2, &sIdentityMtx34);
                            field<f32>(matrix34f2, 0x30) = 1.0f;
                            field<f32>(matrix34f2, 0x34) = 1.0f;
                            field<f32>(matrix34f2, 0x38) = 1.0f;
                            field<s32>(matrix34f2, 0x3C) = 0x801;
                        }
                        v68++;
                    }
                    v71 = field<s32>(v3, 0x64) + (v50 << 6);
                } else {
                    if (v50 < 0) v50 = 0;
                    s32 v72 = (v50 < v51 >> 6 ? (v51 >> 6) - v50 & 1 : 0) + v50;
                    s32 v73 = v50;
                    while (v72 < v51 >> 6) {
                        v72 += 2;
                    }
                    v71 = v49 + (v73 << 6);
                }
                field<s32>(v3, 0x68) = v71;
            }
        }
        v = v3;
    }
    return (nw::gfx::TransformAnimEvaluator*)v;
}
