#include "Library/Eft/EditorCamera.hpp"

#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/Editor.hpp"
#include "Library/Eft/EditorModel.hpp"
#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/ProcessMeterAttach.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003DA3A4[];
extern u8 data_003DA7D0[];
extern u8 data_003DA7E0[];
extern u8 data_003DA7F0[];

// The list and the resource's number: the list is made before the number is set, so the list gets whatever was in the memory.
nw::eft::Editor::Editor(sead::Heap* heap, nw::eft::System* system, s32 resourceIndex)
    : mSettings(this), mMeterBar(&mMeterSections[0], 3, "PtclEditor", sColorYellow)
{
    constructArray((u8*)this + 0xF14, (void*)&func_002EF928, 8, 0x2000);
    field<s32>(this, 0x10F90) = (s32)data_003DA3A4;
    mSystem = system;
    mHeap = heap;
    unkF0C = -1;
    unkF10 = -1;
    unk10F54 = 0;
    unk10F58 = 0xB4;
    unk10F5C = 0;
    unk10F5D = 0;
    unk10F60 = 0;
    unk10F64 = 0;
    unk10F5E = 0;
    field<s32>(this, (0x10F60 | 0x10F60 >> 0xD)) = 0;
    unk10F6C = 0;
    unk10F14 = 0;
    unk10F18 = 0;
    unk10F1C = 0;
    unk10F20 = 0;
    unk10F24 = 0;
    unk10F28 = 0;
    unk10F2C = 0;
    unk10F30 = 0;
    unk10F34 = 0;
    unk10F38 = 0;
    unk10F3C = 0;
    unk10F40 = 0;
    unk10F44 = 0;
    unk10F48 = 0;
    unk10F4C = 0;
    unk10F50 = 0;
    void* emitterSetList = newFromHeap(0x2F8, mHeap, 4);
    if (emitterSetList) new (emitterSetList) nw::eft::EditorEmitterSetList(mHeap, mSystem, this, mResourceIndex);
    mEmitterSetList = (nw::eft::EditorEmitterSetList*)emitterSetList;
    ((nw::eft::EditorEmitterSetList*)emitterSetList)->initTexts();
    nw::eft::ResHeader* resHeader = nw::eft::Editor::createReservedResource(heap, 64);
    mResourceIndex = resourceIndex;
    unk14 = 0;
    mSystem->entryResource(heap, resHeader, mResourceIndex, 0);
    void* values = newFromHeap(0x520, mHeap, 4);
    if (values) func_002EBB98((S_002EBB98*)values, mEmitterSetList, mSystem, mResourceIndex, 0xFF);
    unkF04 = (S_002EBB98*)values;
    __aeabi_memclr((u8*)this + 0x110F0, 0x50);
    unk18 = newFromHeap(1, mHeap, 4);
    void* preview = newFromHeap(0x228, mHeap, 4);
    if (preview) new (preview) nw::eft::EditorPreview(mHeap, &mSettings, mEmitterSetList);
    mPreview = (nw::eft::EditorPreview*)preview;
    void* camera = newFromHeap(0xB4, mHeap, 4);
    if (camera) {
        field<s32>(camera, 0x0) = (s32)data_003DA854;
        nn::math::MTX34Copy((sead::Matrix34f*)((u8*)camera + 0x4), &sIdentityMatrix34);
        field<s32>(camera, 0x0) = (s32)data_003D9628;
        field<f32>(camera, 0x34) = 0.0f;
        field<f32>(camera, 0x38) = 0.0f;
        field<f32>(camera, 0x3C) = 10.0f;
        field<f32>(camera, 0x40) = 0.0f;
        field<f32>(camera, 0x44) = 0.0f;
        field<f32>(camera, 0x48) = 0.0f;
        field<f32>(camera, 0x4C) = 0.0f;
        field<f32>(camera, 0x50) = 1.0f;
        field<f32>(camera, 0x54) = 0.0f;
        field<s32>(camera, 0x58) = (s32)&mSettings.mPositionMax;
        ((nw::eft::EditorCamera*)camera)->reset();
    }
    mCamera = (nw::eft::EditorCamera*)camera;
    mSettings.mCamera = (nw::eft::EditorCamera*)camera;
    unk10F70[0] = allocFromHeap(0x80000, heap, 128);
    unk10F70[1] = allocFromHeap(0x80000, heap, 128);
    mStripeVertexBuffers[0] = allocFromHeap(0x28000, heap, 128);
    mStripeVertexBuffers[1] = allocFromHeap(0x28000, heap, 128);
    mStripeIndexBuffer = (u16*)allocFromHeap(0xC000, heap, 128);
    unk10F78 = 0;
    field<s32>(this, (0x10F78 | 0x10F78 >> 0xE)) = 0;
    unk10F8C = 0;
    nw::eft::initStripeIndexBuffer(mStripeIndexBuffer, 0x1000);
    unk10F6D = 0;
    sead::ProcessMeter* sProcessMeter2 = sProcessMeter;
    if (sProcessMeter2) sProcessMeter2->attachProcessMeterBar(&mMeterBar);
}

nw::eft::EmitterRandom::EmitterRandom()
{
    sead::Random* sGlobalRandom2 = sGlobalRandom;
    mVelocityIndex = sGlobalRandom2->getU32();
    mPositionIndex = sGlobalRandom2->getU32();
    mRandom = sGlobalRandom2->getU32();
}

void nw::eft::EditorPreview::reset(bool isResetAll)
{
    if (isResetAll) unk1C0 = 0;
    mMoveRadius = mSettings->mPositionMax * 0.08f;
    mMoveAngleSpeed = 0xB60B60;
    mMoveAngle = 0;
    copyMatrix(&mMatrix, &sIdentityMatrix34);
    field<s32>(this, 0x200) = 0x38E38E0;
    field<s32>(this, 0x208) = 0;
    field<f32>(this, 0x204) = 0.0f;
    mTrans = sead::Vector3f::zero;
    field<s32>(this, 0x20C) = 0;
    field<s32>(this, 0x21C) = 0;
    f32 r = sColorWhite.r;
    f32 g = sColorWhite.g;
    f32 b = sColorWhite.b;
    mColor.a = sColorWhite.a;
    mColor.r = r;
    mColor.g = g;
    mColor.b = b;
}

nw::eft::EditorPreview::EditorPreview(sead::Heap* heap, nw::eft::EditorSettings* settings, nw::eft::EditorEmitterSetList* emitterSetList)
{
    unk0 = (s32)data_003DA7D0;
    mColor.r = cColorElementMin;
    mColor.g = cColorElementMin;
    mColor.b = cColorElementMin;
    mColor.a = cColorElementMax;
    mSettings = settings;
    mActiveModelNum = 0;
    mHeap = heap;
    mEmitterSetList = emitterSetList;
    s32 i = 0;
    do {
        void* model = newFromHeap(0x11A4, mHeap, 4);
        if (model) new (model) nw::eft::EditorModel(mHeap, settings, i, this, mEmitterSetList);
        s32 modelSlot = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(modelSlot, 0xC) = (s32)model;
    } while (i < 5);
    mActiveModelNum = 0;
    for (s32 j = 0; j < 5; j++) {
        s32 activeSlot = (s32)((u8*)this + j * 4);
        if (((nw::eft::EditorModel*)field<s32>(activeSlot, 0xC))->isActive()) {
            s32 activeModelNum = mActiveModelNum;
            s32 activeModel = field<s32>(activeSlot, 0xC);
            mActiveModelNum = activeModelNum + 1;
            mActiveModels[activeModelNum] = (nw::eft::EditorModel*)activeModel;
        }
    }
    reset(true);
    field<s32>(this, 0x220) = 0xB4;
    field<u8>(this, 0x224) = 0;
}

void nw::eft::EditorEmitterSetList::initTexts()
{
    s32 text[3];
    field<s32>(text, 0x8) = (s32)data_003D9C3C;
    mEditorText.copy("");
    field<s32>(text, 0x0) = field<s32>(text, 0x8);
    field<s32>(text, 0x4) = (s32)"\203\107\203\176\203\142\203\136\203\132\203\142\203\147\210\352\227\227" /* エミッタセット一覧 */;
    mName.copy(*(sead::SafeString*)text);
}

nw::eft::EditorEmitterSetList::EditorEmitterSetList(sead::Heap* heap, nw::eft::System* system, nw::eft::Editor* editor, s32 resourceIndex)
{
    unk0 = (s32)data_003DA7E0;
    mHeap = heap;
    mSystem = system;
    mEditor = editor;
    s32 index = 0;
    mResourceIndex = resourceIndex;
    s32 num = index;
    do {
        num += 2;
        s32 nextSlot = (s32)((u8*)this + index * 4 + 0x4);
        mEmitterSets[index] = NULL;
        index += 2;
        field<s32>(nextSlot, 0x8) = 0;
    } while (num < 64);
}

nw::eft::EditorTexture::EditorTexture()
{
    unk0 = (s32)data_003DA7F0;
    unk14 = 0;
    unk20 = 0;
}

nw::eft::ResHeader* nw::eft::Editor::createReservedResource(sead::Heap* heap, s32 emitterSetNum)
{
    s32 nameTableOffset = (emitterSetNum * 7 << 2) + 0x1C;
    s32 size = nameTableOffset + (emitterSetNum << 3) + 128;
    void* resource = allocFromHeap(size, heap, 128);
    __aeabi_memclr(resource, size);
    memcpy(resource, (void*)"SPBD", 4);
    field<s32>(resource, 0x10) = nameTableOffset;
    field<s32>(resource, 0x4) = 0xB;
    field<s32>(resource, 0x8) = emitterSetNum;
    s32 emitterSet = (s32)((u8*)resource + 0x1C);
    memcpy((u8*)resource + nameTableOffset, (void*)"\203\107\203\146\203\102\203\136\227\134\226\361" /* エディタ予約 */, 0xC);
    s32 nameOffset = 0xD;
    s32 i = 0;
    if (emitterSetNum > 0) {
        do {
            field<s32>(emitterSet, 0x8) = nameOffset;
            sead::FixedSafeString<64> name;
            name.format("set%02d", i);
            void* nameDest = (u8*)resource + nameTableOffset + nameOffset;
            const char* nameText = name.cstr();
            s32 copyLength = name.calcLength();
            memcpy(nameDest, (void*)nameText, copyLength);
            s32 skipLength = name.calcLength();
            i++;
            nameOffset = skipLength + nameOffset + 1;
            emitterSet += 0x1C;
        } while (i < emitterSetNum);
    }
    return (nw::eft::ResHeader*)resource;
}

S_002EBB98* func_002EBB98(S_002EBB98* a0, nw::eft::EditorEmitterSetList* a1, nw::eft::System* a2, s32 a3, s32 a4)
{
    a0->unk8 = 0;
    a0->mResourceIndex = a3;
    a0->unkC = 0xB4;
    a0->mEmitterSetList = a1;
    a0->mSystem = a2;
    a0->unk18 = a4;
    a0->unk1C = 0x7530;
    __aeabi_memclr((void*)a0->mEmitterSetValues, 0x500);
    s32 i = 0;
    do {
        s32 valueIndex = i * 5;
        i++;
        a0->mEmitterSetValues[valueIndex + 2] = 1;
    } while (i < 64);
    return a0;
}

nw::eft::EmitterInstance::EmitterInstance()
{
    new (&mVelocityRandomIndex) nw::eft::EmitterRandom();
}

void nw::eft::EditorCamera::reset()
{
    field<s32>(this, 0x74) = 0;
    field<f32>(this, 0x7C) = 22.0f;
    field<f32>(this, 0x5C) = 22.0f;
    field<f32>(this, 0x60) = 10.0f;
    field<f32>(this, 0x64) = 0.0f;
    field<s32>(this, 0x78) = (s32)(s32)0xF1C71B80;
    field<s32>(this, 0x80) = 0;
    field<f32>(this, 0x84) = 90.0f;
    mTarget = sead::Vector3f::zero;
    field<u8>(this, 0xB0) = 0;
    field<f32>(this, 0x88) = 10.0f;
    field<f32>(this, 0x8C) = 1.0f;
}

nw::eft::EditorSettings::EditorSettings(nw::eft::Editor* editor)
{
    sead::Color4f fogColor;
    sead::Color4f groundColor;
    sead::Color4f skyColor;
    sead::Color4f specular1;
    sead::Color4f specular0;
    sead::Color4f ambient;
    sead::Color4f diffuse;
    s32 stackArgs4[2];
    s32 stackArgs3[2];
    s32 stackArgs2[2];
    s32 stackArgs[2];
    field<s32>(this, 0x34) = 0;
    mPositionMax = 100.0f;
    mRatioMax = 1.0f;
    mValueMax = 10.0f;
    mOtherValueMax = 10.0f;
    mCountMax = 0x3E8;
    field<f64>(stackArgs, 0x0) = 100.0;
    mPositionText.format("Min=%5.1f,Max=%5.1f", -100.0, field<f64>(stackArgs, 0x0));
    f64 positionMax = (f64)mPositionMax;
    mPositionPlusText.format("Min=0,Max=%5.1f", positionMax);
    f32 ratioMax = mRatioMax;
    field<f64>(stackArgs2, 0x0) = (f64)ratioMax;
    mRatioText.format("Min=%5.1f,Max=%5.1f", (f64)-ratioMax, field<f64>(stackArgs2, 0x0));
    f64 ratioMax_ = (f64)mRatioMax;
    mRatioPlusText.format("Min=0,Max=%5.1f", ratioMax_);
    f64 smallRatioMax = (f64)(mRatioMax * 0.1f);
    mSmallRatioText.format("Min=0,Max=%5.1f", smallRatioMax);
    f32 valueMax = mValueMax;
    field<f64>(stackArgs3, 0x0) = (f64)valueMax;
    mValueText.format("Min=%5.1f,Max=%5.1f,Menu=True,MenuDefault=Auto", (f64)-valueMax, field<f64>(stackArgs3, 0x0));
    f64 valueMax_ = (f64)mValueMax;
    mValuePlusText.format("Min=0,Max=%5.1f,Menu=True,MenuDefault=Auto", valueMax_);
    f32 otherValueMax = mOtherValueMax;
    field<f64>(stackArgs4, 0x0) = (f64)otherValueMax;
    mOtherValueText.format("Min=%5.1f,Max=%5.1f,Menu=True,MenuDefault=Auto", (f64)-otherValueMax, field<f64>(stackArgs4, 0x0));
    f64 otherValueMax_ = (f64)mOtherValueMax;
    mOtherValuePlusText.format("Min=0,Max=%5.1f,Menu=True,MenuDefault=Auto", otherValueMax_);
    mCountText.format("Min=0,Max=%d", mCountMax);
    mCountPlusText.format("Min=1,Max=%d", mCountMax);
    mPositionText.assureTermination();
    mPositionOffText.format("%s,IsEnable=False", mPositionText.mStringTop);
    mPositionPlusText.assureTermination();
    mPositionPlusOffText.format("%s,IsEnable=False", mPositionPlusText.mStringTop);
    mRatioPlusText.assureTermination();
    mRatioPlusOffText.format("%s,IsEnable=False", mRatioPlusText.mStringTop);
    mValueText.assureTermination();
    mValueOffText.format("%s,IsEnable=False", mValueText.mStringTop);
    mOtherValueText.assureTermination();
    mOtherValueOffText.format("%s,IsEnable=False", mOtherValueText.mStringTop);
    mOtherValuePlusText.assureTermination();
    mOtherValuePlusOffText.format("%s,IsEnable=False", mOtherValuePlusText.mStringTop);
    mCountText.assureTermination();
    mCountOffText.format("%s,IsEnable=False", mCountText.mStringTop);
    mValuePlusText.assureTermination();
    mValuePlusOffText.format("%s,IsEnable=False", mValuePlusText.mStringTop);
    mCountPlusText.assureTermination();
    mCountPlusOffText.format("%s,IsEnable=False", mCountPlusText.mStringTop);
    mRatioPlusText.assureTermination();
    mRatioMenuText.format("%s,Menu=True,MenuDefault=Auto", mRatioPlusText.mStringTop);
    s32 countMax = mCountMax;
    mLargeCountText.format("Min=0,Max=%d", countMax * 0xA);
    s32 countMax2 = mCountMax;
    mLargeCountPlusText.format("Min=1,Max=%d", countMax2 * 0xA);
    mLargeCountText.assureTermination();
    mLargeCountOffText.format("%s,IsEnable=False", mLargeCountText.mStringTop);
    mLargeCountPlusText.assureTermination();
    mLargeCountPlusOffText.format("%s,IsEnable=False", mLargeCountPlusText.mStringTop);
    mLightDiffuse.r = cColorElementMin;
    mLightDiffuse.g = cColorElementMin;
    mLightDiffuse.b = cColorElementMin;
    mLightDiffuse.a = cColorElementMax;
    mLightAmbient.r = cColorElementMin;
    mLightAmbient.g = cColorElementMin;
    mLightAmbient.b = cColorElementMin;
    mLightAmbient.a = cColorElementMax;
    mLightSpecular0.r = cColorElementMin;
    mLightSpecular0.g = cColorElementMin;
    mLightSpecular0.b = cColorElementMin;
    mLightSpecular0.a = cColorElementMax;
    mLightSpecular1.r = cColorElementMin;
    mLightSpecular1.g = cColorElementMin;
    mLightSpecular1.b = cColorElementMin;
    mLightSpecular1.a = cColorElementMax;
    mHemisphereSkyColor.r = cColorElementMin;
    mHemisphereSkyColor.g = cColorElementMin;
    mHemisphereSkyColor.b = cColorElementMin;
    mHemisphereSkyColor.a = cColorElementMax;
    mHemisphereGroundColor.r = cColorElementMin;
    mHemisphereGroundColor.g = cColorElementMin;
    mHemisphereGroundColor.b = cColorElementMin;
    mHemisphereGroundColor.a = cColorElementMax;
    mFogColor.r = cColorElementMin;
    mFogColor.g = cColorElementMin;
    mFogColor.b = cColorElementMin;
    mFogColor.a = cColorElementMax;
    mLightDirection.x = -0.5f;
    mLightDirection.y = -1.0f;
    mLightDirection.z = -0.5f;
    mLightDirection.normalize();
    diffuse.r = 1.0f;
    diffuse.g = 1.0f;
    diffuse.b = 1.0f;
    diffuse.a = 1.0f;
    diffuse.clamp();
    mLightDiffuse = diffuse;
    ambient.r = 0.2f;
    ambient.g = 0.2f;
    ambient.b = 0.2f;
    ambient.a = 1.0f;
    ambient.clamp();
    mLightAmbient = ambient;
    specular0.r = 1.0f;
    specular0.g = 1.0f;
    specular0.b = 1.0f;
    specular0.a = 1.0f;
    specular0.clamp();
    mLightSpecular0 = specular0;
    specular1.r = 1.0f;
    specular1.g = 1.0f;
    specular1.b = 1.0f;
    specular1.a = 1.0f;
    specular1.clamp();
    mLightSpecular1 = specular1;
    mHemisphereDirection.x = 0.0f;
    mHemisphereDirection.y = 1.0f;
    mHemisphereDirection.z = 0.0f;
    skyColor.r = 0.9f;
    skyColor.g = 1.0f;
    skyColor.b = 1.0f;
    skyColor.a = 1.0f;
    skyColor.clamp();
    mHemisphereSkyColor = skyColor;
    groundColor.r = 0.1f;
    groundColor.g = 0.0f;
    groundColor.b = 0.0f;
    groundColor.a = 1.0f;
    groundColor.clamp();
    mHemisphereGroundColor = groundColor;
    mHemisphereRate = 0.5f;
    fogColor.r = 1.0f;
    fogColor.g = 1.0f;
    fogColor.b = 1.0f;
    fogColor.a = 1.0f;
    fogColor.clamp();
    mFogColor = fogColor;
    mFogNear = 0.0f;
    mFogFar = 200.0f;
    mFogDensity = 2.0f;
    unk950 = 0;
    mEditor = editor;
    copyMatrix(&mEditorMatrix, &sIdentityMatrix34);
    unkEE0 = 1.0f;
    for (s32 i = 0; i < 16; i++) {
        mIndexTexts[i].format("[%d]", i);
    }
    copyString((sead::BufferedSafeString*)mNumberTexts, "\220\224\222\154\202\120" /* 数値１ */, -1);
    copyString(&mNumberTexts[1], "\220\224\222\154\202\121" /* 数値２ */, -1);
}

bool nw::eft::EditorModel::isActive()
{
    s32 result;
    S_002F0344* s_002F0344 = unkC;
    if (s_002F0344->unk7C == 0) {
        result = s_002F0344->unk80;
        if (result == 0) return result;
    }
    result = 1;
    return result;
}
