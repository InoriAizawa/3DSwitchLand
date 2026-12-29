#include "Library/Fog/ViewUpdater.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Effect/FogType.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/Fog/FogAreaParam.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Fog/FogParam.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/Fog.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Library/Nw/ResFogUpdater.hpp"
#include "Library/Nw/SceneNodeDescription.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

al::FogAreaParam* al::FogDirector::findAreaParam(s32 areaId)
{
    al::FogAreaParam* fogAreaParam;
    s32 i = 0;
    s32 areaParamNum = mAreaParamNum;
    if (areaParamNum > 0) {
        al::FogAreaParam* areaParams = mAreaParams;
        s32 areaParamNum2 = mAreaParamNum;
        for (;;) {
            if ((u32)areaParamNum2 <= (u32)i) {
                fogAreaParam = areaParams;
            } else {
                s32 maxAreaParamNum = mMaxAreaParamNum;
                s32 v = mFirstAreaParamIndex + i;
                if (maxAreaParamNum <= v) v -= maxAreaParamNum;
                fogAreaParam = &areaParams[v];
            }
            if (fogAreaParam->mAreaId == areaId) break;
            i++;
            if (areaParamNum <= i) return NULL;
        }
        if ((u32)areaParamNum2 > (u32)i) {
            s32 maxAreaParamNum2 = mMaxAreaParamNum;
            s32 v2 = mFirstAreaParamIndex + i;
            if (maxAreaParamNum2 <= v2) v2 -= maxAreaParamNum2;
            return &areaParams[v2];
        }
    }
    return NULL;
}

void al::FogDirector::registerAreas(const char* areaName)
{
    s32 b54[8];
    al::FogAreaParam* areaParam;
    al::AreaObjGroup* areaObjGroup = al::getAreaObjGroup(areaName);
    al::AreaObjGroup* areaGroup = areaObjGroup;
    if (areaGroup) {
        s32 areaObjNum = areaGroup->mAreaObjNum;
        for (s32 i = 0; i < areaObjNum; i++) {
            areaObjGroup = (al::AreaObjGroup*)al::getAreaObjArg0(areaGroup->getAreaObj(i));
            al::AreaObjGroup* areaId = areaObjGroup;
            if ((s32)areaObjGroup != -1) {
                s32 areaParamNum = mAreaParamNum;
                s32 j = 0;
                if (areaParamNum > 0) {
                    al::FogAreaParam* areaParams = mAreaParams;
                    s32 areaParamNum2 = mAreaParamNum;
                    for (;;) {
                        if ((u32)areaParamNum2 <= (u32)j) {
                            areaParam = areaParams;
                        } else {
                            s32 maxAreaParamNum = mMaxAreaParamNum;
                            s32 ringIndex = mFirstAreaParamIndex + j;
                            if (maxAreaParamNum <= ringIndex) ringIndex -= maxAreaParamNum;
                            areaParam = &areaParams[ringIndex];
                        }
                        if ((u32)areaParam->mAreaId == (u32)(s32)areaId) break;
                        j++;
                        if (areaParamNum <= j) goto L3C;
                    }
                    if ((u32)areaParamNum2 > (u32)j) {
                        s32 maxAreaParamNum2 = mMaxAreaParamNum;
                        s32 ringIndex2 = j + mFirstAreaParamIndex;
                        if (maxAreaParamNum2 <= ringIndex2) ringIndex2 -= maxAreaParamNum2;
                        s32 v5 = ringIndex2 * 9;
                        areaObjGroup = (al::AreaObjGroup*)((u8*)areaParams + v5 * 4);
                        if ((s32)((u8*)areaParams + v5 * 4) != 0) goto L59;
                    }
                }
            L3C:;
                field<f32>(b54, 0x0) = 1.0f;
                field<f32>(b54, 0x4) = 1.0f;
                field<f32>(b54, 0x8) = 1.0f;
                field<f32>(b54, 0xC) = 1.0f;
                ((sead::Color4f*)b54)->clamp();
                areaObjGroup = (al::AreaObjGroup*)&mAreaParams;
                field<f32>(b54, 0x10) = 0.0f;
                field<f32>(b54, 0x14) = 30000.0f;
                field<f32>(b54, 0x18) = 0.0f;
                field<s32>(b54, 0x1C) = 0;
                s32 areaParamNum3 = mAreaParamNum;
                s32 maxAreaParamNum3 = mMaxAreaParamNum;
                if (maxAreaParamNum3 > areaParamNum3) {
                    areaObjGroup->mMaxAreaObjNum = areaParamNum3 + 1;
                    const char* name = areaObjGroup->mName;
                    s32 newIndex = areaParamNum3 + areaObjGroup->mAreaObjNum;
                    f32 x5 = field<f32>(b54, 0x0);
                    f32 x6 = field<f32>(b54, 0x4);
                    f32 x7 = field<f32>(b54, 0x8);
                    f32 x8 = field<f32>(b54, 0xC);
                    f32 x9 = field<f32>(b54, 0x10);
                    f32 x10 = field<f32>(b54, 0x14);
                    f32 x11 = field<f32>(b54, 0x18);
                    if (maxAreaParamNum3 <= newIndex) newIndex -= maxAreaParamNum3;
                    areaObjGroup = (al::AreaObjGroup*)&name[newIndex * 36];
                    areaObjGroup->mName = (const char*)areaId;
                    (f32&)areaObjGroup->mAreaObjs = x5;
                    (f32&)areaObjGroup->mAreaObjNum = x6;
                    (f32&)areaObjGroup->mMaxAreaObjNum = x7;
                    field<f32>(areaObjGroup, 0x10) = x8;
                    field<f32>(areaObjGroup, 0x14) = x9;
                    field<f32>(areaObjGroup, 0x18) = x10;
                    field<f32>(areaObjGroup, 0x1C) = x11;
                    field<s32>(areaObjGroup, 0x20) = field<s32>(b54, 0x1C);
                }
            }
        L59:;
        }
    }
}

void al::FogDirector::setCamera(nw::gfx::Camera* camera)
{
    nw::gfx::Fog* fog = mFog;
    if (!fog) return;
    fog->update(camera);
}

void al::FogDirector::endInit()
{
    s32 b28;
    al::FogAreaParam* fogAreaParam;
    registerAreas("FogArea");
    registerAreas("FogAreaCameraPos");
    s32 size = mFogAreas.getSize();
    s32 v5 = 0;
    s32 v6 = v5;
    if (size > 0) {
        do {
            al::ByamlIter byamlIter;
            mFogAreas.tryGetIterByIndex(&byamlIter, v6);
            b28 = -1;
            byamlIter.tryGetIntByKey(&b28, "Area Id");
            s32 areaParamNum = mAreaParamNum;
            s32 v12 = b28;
            s32 i = 0;
            if (areaParamNum > 0) {
                al::FogAreaParam* areaParams = mAreaParams;
                s32 areaParamNum2 = mAreaParamNum;
                for (;;) {
                    if ((u32)areaParamNum2 <= (u32)i) {
                        fogAreaParam = areaParams;
                    } else {
                        s32 maxAreaParamNum = mMaxAreaParamNum;
                        s32 v13 = mFirstAreaParamIndex + i;
                        if (maxAreaParamNum <= v13) v13 -= maxAreaParamNum;
                        fogAreaParam = &areaParams[v13];
                    }
                    if (fogAreaParam->mAreaId == v12) break;
                    i++;
                    if (areaParamNum <= i) goto L57;
                }
                if ((u32)areaParamNum2 > (u32)i) {
                    s32 maxAreaParamNum2 = mMaxAreaParamNum;
                    s32 v14 = i + mFirstAreaParamIndex;
                    if (maxAreaParamNum2 <= v14) v14 -= maxAreaParamNum2;
                    s32 v15 = v14 * 9;
                    s32 v16 = (s32)((u8*)areaParams + v15 * 4);
                    if ((s32)((u8*)areaParams + v15 * 4) != 0) {
                        byamlIter.tryGetFloatByKey((f32*)(v16 + 0x14), "Density");
                        byamlIter.tryGetFloatByKey((f32*)(v16 + 0x18), "MinDepth");
                        byamlIter.tryGetFloatByKey((f32*)(v16 + 0x1C), "MaxDepth");
                        byamlIter.tryGetIntByKey((s32*)(v16 + 32), "InterpFrame");
                        byamlIter.tryGetFloatByKey((f32*)(v16 + 4), "ColorR");
                        byamlIter.tryGetFloatByKey((f32*)(v16 + 8), "ColorG");
                        byamlIter.tryGetFloatByKey((f32*)(v16 + 0xC), "ColorB");
                    }
                }
            }
        L57:;
            v6++;
        } while (size > v6);
    }
    FogType fogType = mFogType;
    nw::gfx::ResTransformNode* resource = mFog->mResource;
    copy<4>((u8*)resource + 0xB4, (void*)&sDefaultFogParam);
    s32 v31 = field<s32>(resource, 0xC8);
    if (v31 != 0) v5 = (s32)((u8*)resource + v31 + 0xC8);
    field<s32>(v5, 0x0) = (u8)fogType;
    field<s32>(v5, 0xC) = bits(sDefaultFogParam.mDensity);
    field<s32>(v5, 0x4) = bits(sDefaultFogParam.mMinDepth);
    field<s32>(v5, 0x8) = bits(sDefaultFogParam.mMaxDepth);
}

void al::FogDirector::execute()
{
    sead::Vector3f cameraPos;
    f32 g;
    f32 b;
    f32 a;
    f32 g3;
    f32 b3;
    f32 a3;
    f32 density3;
    f32 minDepth3;
    f32 maxDepth3;
    f32 r;
    sead::Vector3f* vector3f = al::getSceneCameraPos();
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    al::LiveActor* z = (al::LiveActor*)bits(vector3f->z);
    cameraPos.z = flt((s32)z);
    cameraPos.x = x;
    cameraPos.y = y;
    al::AreaObj* area = al::findAreaObj("FogArea", rp::tryGetPlayerTrans(z));
    al::AreaObj* cameraArea = al::findAreaObj("FogAreaCameraPos", cameraPos);
    if (!area || (cameraArea && cameraArea->mPriority > area->mPriority)) area = cameraArea;
    s32 v3 = 0;
    if (!mIsStopUpdate) {
        if (area) {
            s32 areaId = al::getAreaObjArg0(area);
            if (areaId >= 0) {
                mTargetParam = &findAreaParam(areaId)->mParam;
                goto L2A;
            }
        }
        if (mTargetParam == &mDefaultParam) goto L3D;
        g = mCurrentParam.mColor.g;
        b = mCurrentParam.mColor.b;
        a = mCurrentParam.mColor.a;
        f32 density = mCurrentParam.mDensity;
        f32 minDepth = mCurrentParam.mMinDepth;
        f32 maxDepth = mCurrentParam.mMaxDepth;
        f32 interpoleFrame = flt(mCurrentParam.mInterpoleFrame);
        mStartParam.mColor.r = mCurrentParam.mColor.r;
        mStartParam.mColor.g = g;
        mStartParam.mColor.b = b;
        mStartParam.mColor.a = a;
        mStartParam.mDensity = density;
        mStartParam.mMinDepth = minDepth;
        mStartParam.mMaxDepth = maxDepth;
        (f32&)mStartParam.mInterpoleFrame = interpoleFrame;
        mTargetParam = &mDefaultParam;
        mInterpoleStep = v3;
        goto L3D;
    }
    mIsStopUpdate = v3;
L2A:;
    if (mPrevTargetParam != mTargetParam) {
        f32 g2 = mCurrentParam.mColor.g;
        f32 b2 = mCurrentParam.mColor.b;
        f32 a2 = mCurrentParam.mColor.a;
        f32 density2 = mCurrentParam.mDensity;
        f32 minDepth2 = mCurrentParam.mMinDepth;
        f32 maxDepth2 = mCurrentParam.mMaxDepth;
        f32 interpoleFrame2 = flt(mCurrentParam.mInterpoleFrame);
        mStartParam.mColor.r = mCurrentParam.mColor.r;
        mStartParam.mColor.g = g2;
        mStartParam.mColor.b = b2;
        mStartParam.mColor.a = a2;
        mStartParam.mDensity = density2;
        mStartParam.mMinDepth = minDepth2;
        mStartParam.mMaxDepth = maxDepth2;
        (f32&)mStartParam.mInterpoleFrame = interpoleFrame2;
        mInterpoleStep = v3;
    }
L3D:;
    al::FogParam* targetParam = mTargetParam;
    s32 interpoleFrame3 = targetParam->mInterpoleFrame;
    if (interpoleFrame3 != 0) {
        s32 interpoleStep = mInterpoleStep;
        if (interpoleFrame3 > interpoleStep) {
            s32 nextStep = interpoleStep + 1;
            s32 v8 = nextStep;
            r = mStartParam.mColor.r;
            if (v8 < 0) nextStep = 0;
            f32 rate = (f32)interpoleStep / (f32)interpoleFrame3;
            f32 startRate = 1.0f - rate;
            mCurrentParam.mColor.r = r * startRate + targetParam->mColor.r * rate;
            mCurrentParam.mColor.g = mStartParam.mColor.g * startRate + targetParam->mColor.g * rate;
            mCurrentParam.mColor.b = mStartParam.mColor.b * startRate + targetParam->mColor.b * rate;
            mCurrentParam.mColor.a = mStartParam.mColor.a * startRate + targetParam->mColor.a * rate;
            mCurrentParam.mDensity = mStartParam.mDensity * startRate + targetParam->mDensity * rate;
            mCurrentParam.mMinDepth = mStartParam.mMinDepth * startRate + targetParam->mMinDepth * rate;
            mCurrentParam.mMaxDepth = mStartParam.mMaxDepth * startRate + targetParam->mMaxDepth * rate;
            s32 interpoleFrame4 = targetParam->mInterpoleFrame;
            if (v8 >= 0 && interpoleFrame4 < nextStep) nextStep = interpoleFrame4;
            mInterpoleStep = nextStep;
            goto L7B;
        }
    }
    g3 = targetParam->mColor.g;
    b3 = targetParam->mColor.b;
    a3 = targetParam->mColor.a;
    density3 = targetParam->mDensity;
    minDepth3 = targetParam->mMinDepth;
    maxDepth3 = targetParam->mMaxDepth;
    mCurrentParam.mColor.r = targetParam->mColor.r;
    mCurrentParam.mColor.g = g3;
    mCurrentParam.mColor.b = b3;
    mCurrentParam.mColor.a = a3;
    mCurrentParam.mDensity = density3;
    mCurrentParam.mMinDepth = minDepth3;
    mCurrentParam.mMaxDepth = maxDepth3;
    mCurrentParam.mInterpoleFrame = interpoleFrame3;
L7B:;
    mPrevTargetParam = targetParam;
    s32 g4 = bits(mCurrentParam.mColor.g);
    nw::gfx::ResTransformNode* resource = mFog->mResource;
    FogType fogType = mFogType;
    f32 b4 = mCurrentParam.mColor.b;
    f32 a4 = mCurrentParam.mColor.a;
    field<f32>(resource, 0xB4) = mCurrentParam.mColor.r;
    field<s32>(resource, 0xB8) = g4;
    field<f32>(resource, 0xBC) = b4;
    field<f32>(resource, 0xC0) = a4;
    s32 fogDataOffset = field<s32>(resource, 0xC8);
    if (fogDataOffset != 0) v3 = (s32)((u8*)resource + fogDataOffset + 0xC8);
    field<s32>(v3, 0x0) = (u8)fogType;
    field<s32>(v3, 0xC) = bits(mCurrentParam.mDensity);
    field<s32>(v3, 0x4) = bits(mCurrentParam.mMinDepth);
    field<s32>(v3, 0x8) = bits(mCurrentParam.mMaxDepth);
}

al::FogDirector::FogDirector()
{
    nw::gfx::SceneNodeDescription sceneNodeDescription;
    mFog = NULL;
    mCurrentParam.mColor.r = 1.0f;
    mCurrentParam.mColor.g = 1.0f;
    mCurrentParam.mColor.b = 1.0f;
    mCurrentParam.mColor.a = 1.0f;
    mCurrentParam.mColor.clamp();
    mCurrentParam.mDensity = 0.0f;
    mCurrentParam.mMinDepth = 30000.0f;
    mCurrentParam.mMaxDepth = 0.0f;
    mCurrentParam.mInterpoleFrame = 0;
    mStartParam.mColor.r = 1.0f;
    mStartParam.mColor.g = 1.0f;
    mStartParam.mColor.b = 1.0f;
    mStartParam.mColor.a = 1.0f;
    mStartParam.mColor.clamp();
    mStartParam.mDensity = 0.0f;
    mStartParam.mMinDepth = 30000.0f;
    mStartParam.mMaxDepth = 0.0f;
    mStartParam.mInterpoleFrame = 0;
    mDefaultParam.mColor.r = 1.0f;
    mDefaultParam.mColor.g = 1.0f;
    mDefaultParam.mColor.b = 1.0f;
    mDefaultParam.mColor.a = 1.0f;
    mDefaultParam.mColor.clamp();
    mDefaultParam.mDensity = 0.0f;
    mDefaultParam.mMinDepth = 30000.0f;
    mDefaultParam.mMaxDepth = 0.0f;
    mDefaultParam.mInterpoleFrame = 0;
    mTargetParam = NULL;
    mPrevTargetParam = NULL;
    mFogType = cFogType_ExponentSquare;
    mInterpoleStep = 0;
    mIsSuspended = false;
    mIsInvalid = false;
    mIsStopUpdate = false;
    mAreaParams = NULL;
    mMaxAreaParamNum = 0;
    mFirstAreaParamIndex = 0;
    mAreaParamNum = 0;
    if (mAreaParamBuffer) {
        mAreaParamNum = 0;
        mAreaParams = &mAreaParamBuffer[0];
        mMaxAreaParamNum = 64;
        mFirstAreaParamIndex = 0;
    }
    al::LayoutAllocator layoutAllocator(sead::Heap::getCurrent());
    sceneNodeDescription.mIsFixedSizeMemory = true;
    sceneNodeDescription.mIsAnimationEnabled = true;
    sceneNodeDescription.mMaxAnimObjectNumPerGroup = 1;
    sceneNodeDescription.mMaxCallbackNum = 0;
    sceneNodeDescription.mMaxChildNum = 0;
    mFog = nw::gfx::Fog::createDynamic(sceneNodeDescription, (nw::os::IAllocator*)&layoutAllocator);
    al::registerExecutorUser(this, "\203\164\203\110\203\117\203\146\203\102\203\214\203\116\203\136\201\133" /* フォグディレクター */);
}

nw::gfx::Fog* nw::gfx::Fog::createDynamic(const nw::gfx::SceneNodeDescription& description, nw::os::IAllocator* allocator)
{
    nw::os::IAllocator* v18;
    s32 v1c;
    nw::gfx::ResFog* resFog = nw::gfx::createResFog(allocator, NULL);
    nw::gfx::TransformNode* transformNode = (nw::gfx::TransformNode*)vcall<s32>(allocator, 0x8, 0x16C, 4);
    s32 v3 = 0;
    s32 v4 = v3;
    if (transformNode) {
        v3 = 1;
        nw::gfx::ResFog* resFog2 = resFog;
        resFog = (nw::gfx::ResFog*)v4;
        v18 = allocator;
        new (transformNode) nw::gfx::TransformNode(allocator, resFog2, description);
        field<s32>(transformNode, 0x0) = (s32)data_003D85BC;
        field<s32>(transformNode, 0x148) = (s32)resFog2;
        field<s32>(transformNode, 0x14C) = (s32)v18;
        v1c = v4;
        field<s32>(transformNode, 0x150) = v4;
        field<s32>(transformNode, 0x154) = v4;
        field<f32>(transformNode, 0x158) = 0.0f;
        field<f32>(transformNode, 0x15C) = 0.0f;
        field<f32>(transformNode, 0x160) = 0.0f;
        field<s32>(transformNode, 0x164) = v4;
        field<s32>(transformNode, 0x168) = v4;
    }
    nw::gfx::TransformNode* transformNode2 = transformNode;
    if (v3 != 0) {
        nw::gfx::ResFog* resFog3 = (nw::gfx::ResFog*)v1c;
        if (resFog3) nw::gfx::destroyResFog(v18, resFog3);
    }
    transformNode2->initialize(allocator);
    nw::gfx::ResFog* resFog4 = resFog;
    if (resFog4) nw::gfx::destroyResFog(allocator, resFog4);
    return (nw::gfx::Fog*)transformNode2;
}

void al::FogDirector::vf04()
{

}
