#include "Library/Eft/EditorModelParts.hpp"

#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EditorModel.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003B0F00[];
extern u8 data_003DA4A0[];

void nw::eft::EditorModel::reset()
{
    unk1174 = -1;
    unk1178 = 0;
    unk116C = 1;
    unk117C = bits(sead::Vector3f::zero.x);
    unk1180 = bits(sead::Vector3f::zero.y);
    unk1184 = bits(sead::Vector3f::zero.z);
    unk1188 = data_00430670;
    unk118C = data_00430674;
    unk1190 = data_00430678;
    mScale = sead::Vector3f::ones;
    unk1144 = 0;
    unk1148 = -1;
    unk114C = 0;
    unk1150 = -1;
    unk1154 = 0;
    unk1158 = -1;
    copyString(&mEditorText, (const char*)data_003B0F00, -1);
    unk11A0 = 0;
    unk1170 = 1.0f;
}

nw::eft::EditorModel::EditorModel(sead::Heap* heap, nw::eft::EditorSettings* settings, s32 index, nw::eft::EditorPreview* preview, nw::eft::EditorEmitterSetList* emitterSetList)
{
    void* p5;
    func_0039A8B4(&unk28);
    func_0039A8B4(&unk1C0);
    constructArray((void*)unk2CC, (void*)&func_0039A8B4, 0x10C, 4);
    constructArray((void*)unk6FC, (void*)&func_0039A8B4, 0x10C, 2);
    constructArray((void*)unk914, (void*)&func_0039A8B4, 0x10C, 2);
    unkB2C.mStringTop = &unkB2C.mBuffer[0];
    unkB2C.mBufferSize = 0x400;
    ((char*)unkB2C.mStringTop)[1023] = 0;
    *((char*)unkB2C.mStringTop) = 0;
    unkF38.mStringTop = &unkF38.mBuffer[0];
    unkF38.mBufferSize = 0x200;
    ((char*)unkF38.mStringTop)[511] = 0;
    *((char*)unkF38.mStringTop) = 0;
    mHeap = heap;
    void* memory = newFromHeap(0x190, heap, 4);
    if (!memory) {
        p5 = NULL;
    } else {
        func_002F0344((S_002F0344*)memory, heap, settings);
        p5 = memory;
    }
    unkC = (S_002F0344*)p5;
    mIndex = index;
    mPreview = preview;
    mEmitterSetList = emitterSetList;
    unk1164 = 0.0f;
    mSettings = settings;
    unk116C = 1;
    reset();
    copyString(&unk1C0, "", -1);
    for (s32 i = 0; i < 4; i++) {
        copyString(&unk2CC[i], "", -1);
    }
    for (s32 j = 0; j < 2; j++) {
        copyString(&unk6FC[j], "", -1);
    }
    for (s32 k = 0; k < 2; k++) {
        copyString(&unk914[k], "", -1);
    }
    copyString(&unkB2C, "", -1);
    copyString(&unkF38, "", -1);
}

S_002F0344* func_002F0344(S_002F0344* a0, sead::Heap* heap, nw::eft::EditorSettings* settings)
{
    new (&a0->unk4) al::LayoutAllocator(NULL);
    new (&a0->unkC) al::LayoutAllocator(NULL);
    a0->unk24 = 0;
    a0->unk28 = 0;
    a0->unk2C = &a0->unk14;
    a0->unk30 = 0;
    new (&a0->unk14) sead::IDisposer();
    field<s32>(a0, 0x14) = (s32)data_003D9D60;
    a0->unk38 = &a0->unk40;
    a0->unk3C = 32;
    a0->unk38->unk1F = 0;
    a0->unk38->unk0 = 0;
    a0->unk34 = (s32)data_003D9CE4;
    field<s32>(a0, 0x14) = (s32)data_003DA4A0;
    a0->mHeap = heap;
    a0->mSettings = settings;
    a0->unk64 = 0;
    a0->unk74 = 0;
    a0->unk68 = 0;
    a0->unk6C = 0;
    a0->unk70 = 0;
    a0->unk78 = 0;
    a0->unk7C = 0;
    a0->unk80 = 0;
    a0->unk90 = 1;
    a0->unk188 = 0;
    a0->unk18C = 0;
    a0->unk184 = 0;
    return a0;
}
