#include "Library/Eft/EmitterSetBackup.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/Eft/ParticleCalc.hpp"
#include "Library/Eft/Resource.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nw/ResEmitterSet.hpp"
#include "Library/Nw/ResEmitterSetData.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

nn::gr::Texture* nw::eft::createTexture(sead::Heap* heap, void* image, nw::eft::ResTexture* info)
{
    s32 wrapT;
    s32 magFilter;
    s32 minFilter;
    void* memory = newFromHeap(0xB4, heap, 4);
    if (memory) {
        u8 mipmapNum = info->mMipmapNum;
        u16 width = info->mWidth;
        u16 height = info->mHeight;
        u8 wrapModes = info->mWrapModes;
        u8 filterType = info->mFilterType;
        s32 format = (u8)info->mFormat;
        new (memory) nn::gr::Texture();
        void* texture = memory;
        field<u8>(memory, 0x1C) = 0;
        s32 wrapS = nngxGetPhysicalAddr(image);
        field<s32>(texture, 0x0) = wrapS;
        field<u16>(texture, 0x4) = width;
        field<u16>(texture, 0x6) = height;
        field<u8>(texture, 0x8) = format;
        if ((wrapModes & 0xF) == 0) {
            wrapS = 3;
        } else if ((wrapModes & 0xF) == 1) {
            wrapS = 2;
        } else if ((wrapModes & 0xF) == 2) {
            wrapS = 0;
        }
        if ((s32)(wrapModes >> 4) == 0) {
            wrapT = 3;
        } else if ((s32)(wrapModes >> 4) == 1) {
            wrapT = 2;
        } else if ((s32)(wrapModes >> 4) == 2) {
            wrapT = 0;
        }
        if (filterType == 0) {
            magFilter = 2;
            minFilter = 1;
        } else {
            magFilter = 0;
            minFilter = 0;
        }
        field<s32>(texture, 0xA8) = magFilter | minFilter << 2 | (format == 0xC ? 2 : 0) << 4 | wrapT << 8 | wrapS << 0xC;
        field<s32>(texture, 0xAC) = ror(field<s32>(texture, 0x4), 16);
        if (mipmapNum <= 0) {
            field<s32>(texture, 0xB0) = 0;
        } else {
            s32 maxLod = (u8)(mipmapNum - 1);
            field<u8>(texture, 0x14) = 0;
            field<u8>(texture, 0x15) = maxLod;
            field<f32>(texture, 0x10) = 0.0f;
            field<s32>(texture, 0xB0) = 0 | maxLod << 16;
        }
        memory = texture;
    }
    return (nn::gr::Texture*)memory;
}

void nw::eft::Resource::unbindEmitterSet(nw::eft::EmitterSetBackup* backup, bool isRecreated, bool isKilled)
{
    nw::eft::EmitterData* oldDatas[8];
    s32 emitterSetId = backup->mEmitterSetId;
    nw::eft::ResEmitterSet* emitterSet = &mEmitterSets[emitterSetId];
    s32 emitterNum = emitterSet->mEmitterNum;
    if (emitterNum > 0) {
        s32 count = emitterNum & 1;
        s32 index = 0;
        if (count == 1) {
            index = 1;
            oldDatas[0] = emitterSet->mEmitters->mData;
        }
        while (count < emitterNum) {
            count += 2;
            oldDatas[index] = emitterSet->mEmitters[index].mData;
            oldDatas[index + 1] = emitterSet->mEmitters[index + 1].mData;
            index += 2;
        }
    }
    emitterSet->mEmitters = backup->mEmitters;
    emitterSet->mEmitterNum = backup->mEmitterNum;
    emitterSet->mName = backup->mName;
    emitterSet->mUserData = backup->mUserData;
    backup->mData = NULL;
    if (isRecreated) mSystem->recreateEmitterSets((nw::eft::EmitterData**)oldDatas, emitterNum, mResourceId, backup->mEmitterSetId, false);
    if (isKilled) mSystem->recreateEmitterSets((nw::eft::EmitterData**)oldDatas, emitterNum, mResourceId, backup->mEmitterSetId, true);
}

nw::eft::Resource::Resource(sead::Heap* heap, nw::eft::ResHeader* header, s32 resourceId, nw::eft::System* system, s32 vramArea)
{
    void* freeFunc2;
    void* allocFunc;
    void* freeFunc;
    s32 area;
    void* vramData;
    void* textureData;
    mSystem = system;
    mResourceId = resourceId;
    mHeader = header;
    mNameTable = (const char*)((u8*)header + header->mNameTableOffset);
    void* textureTable = (u8*)header + header->mTextureTableOffset;
    mTextureTable = (u8*)textureTable;
    s32 textureTableSize = header->mTextureTableSize;
    if (textureTableSize != 0) flushDataCache(textureTable, textureTableSize);
    if (vramArea == 1) {
        nngxGetAllocator(&allocFunc, &freeFunc);
        area = 0x20000;
    } else {
        if (vramArea != 2) {
            textureData = textureTable;
            goto L2B;
        }
        nngxGetAllocator(&allocFunc, &freeFunc2);
        area = 0x30000;
    }
    vramData = (void*)((s32 (*)(s32, s32, s32, s32))allocFunc)(area, 0x101, 0, textureTableSize);
    textureData = vramData;
    nngxAddVramDmaCommand(textureTable, vramData, textureTableSize);
L2B:;
    mTextureTable = (u8*)textureData;
    s32 emitterSetNum = mHeader->mEmitterSetNum;
    mEmitterSets = (nw::eft::ResEmitterSet*)allocFromHeap(emitterSetNum * 0x28, heap, 4);
    s32 i = 0;
    if (mHeader->mEmitterSetNum > 0) {
        do {
            nw::eft::ResEmitterSet* emitterSet = &mEmitterSets[i];
            nw::eft::ResHeader* setHeader = &mHeader[i + 1];
            emitterSet->mData = (nw::eft::ResEmitterSetData*)setHeader;
            const char* setName = &mNameTable[setHeader->mEmitterSetNum];
            field<s32>(setHeader, 0xC) = (s32)setName;
            nw::eft::ResEmitterSetData* setData = emitterSet->mData;
            emitterSet->mName = setName;
            s32 emitterNum = setData->mEmitterNum;
            emitterSet->mEmitterNum = emitterNum;
            emitterSet->mUserData = setData->mUserData;
            field<u8>(emitterSet, 0x24) = 0;
            s32 emitterTableOffset = setData->mEmitterTableOffset;
            if (emitterTableOffset == 0) {
                emitterSet->mEmitters = NULL;
            } else {
                s32 j = 0;
                emitterSet->mEmitters = (nw::eft::ResEmitter*)((u8*)header + emitterTableOffset);
                if (emitterNum > 0) {
                    do {
                        nw::eft::ResEmitter* emitter = &emitterSet->mEmitters[j];
                        s32 dataOffset = emitter->mDataOffset;
                        if (dataOffset == 0) {
                            emitter->mData = NULL;
                        } else {
                            emitter->mData = (nw::eft::EmitterData*)((u8*)header + dataOffset);
                            field<s32>(header, dataOffset + 0x10) = (s32)&mNameTable[field<s32>(header, dataOffset + 0xC)];
                            nw::eft::EmitterData* emitterData = emitter->mData;
                            emitter->mData->mTexture = nw::eft::createTexture(heap, &mTextureTable[emitterData->mTextureOffset], &emitterData->mTextureInfo);
                            nw::eft::EmitterData* loadedData = emitter->mData;
                            if (loadedData->mCalcType == 1 && (loadedData->mChildFlags & 1) != 0) loadedData->mChildTexture = nw::eft::createTexture(heap, &mTextureTable[loadedData->mChildTextureOffset], &loadedData->mChildTextureInfo);
                        }
                        j++;
                    } while (emitterSet->mEmitterNum > j);
                }
            }
            i++;
            emitterSet->mOriginalData = emitterSet->mData;
            emitterSet->mOriginalEmitters = emitterSet->mEmitters;
            emitterSet->mOriginalEmitterNum = emitterSet->mEmitterNum;
            emitterSet->mOriginalUserData = emitterSet->mUserData;
        } while (mHeader->mEmitterSetNum > i);
    }
}

nw::eft::Resource::~Resource()
{
    void* freeFunc;
    void* allocFunc;
    s32 vramArea;
    for (s32 i = 0; mHeader->mEmitterSetNum > i; i++) {
        nw::eft::ResEmitterSet* emitterSet = &mEmitterSets[i];
        for (s32 j = 0; emitterSet->mData->mEmitterNum > j; j++) {
            nw::eft::ResEmitter* emitter = &emitterSet->mEmitters[j];
            operator delete(emitter->mData->mTexture);
            nw::eft::EmitterData* emitterData = emitter->mData;
            if (emitterData->mCalcType == 1 && (emitterData->mChildFlags & 1) != 0) operator delete(emitterData->mChildTexture);
        }
    }
    deleteArray(mEmitterSets);
    u8* textureTable = mTextureTable;
    if ((u32)nn::gxlow::getVramStartAddress(0x20000) <= (u32)(s32)textureTable && (u32)(s32)textureTable < (u32)nn::gxlow::getVramEndAddress(0x20000)) {
        vramArea = 0x20000;
    } else {
        if ((u32)nn::gxlow::getVramStartAddress(0x30000) > (u32)(s32)textureTable || (u32)(s32)textureTable >= (u32)nn::gxlow::getVramEndAddress(0x30000)) return;
        vramArea = 0x30000;
    }
    nngxGetAllocator(&allocFunc, &freeFunc);
    ((void (*)(s32, s32, s32, s32))freeFunc)(vramArea, 0x101, 0, (s32)textureTable);
}
