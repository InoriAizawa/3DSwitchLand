#include "Library/Nw/SceneEnvironmentSettingCreate.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/LightSet.hpp"
#include "Library/Nw/LightSetCreate.hpp"
#include "Library/Nw/ResSceneEnvironmentSetting.hpp"
#include "Library/Nw/SceneBuilder.hpp"
#include "Library/Nw/SceneEnvironmentSetting.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D8474[];

void nw::gfx::SceneEnvironmentSetting::getMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResSceneEnvironmentSetting* resource)
{
    s32 lightSet;
    s32 isEnd;
    s32 alignment = calculator->mAlignment;
    s32 v = (s32)((s32)(calculator->mSize + alignment) - 1 & ~(alignment - 1)) + 0x3C;
    calculator->mSize = v;
    s32 lightSetNum = resource->mLightSetNum;
    s32 alignment2 = calculator->mAlignment;
    calculator->mSize = (v + alignment2 - 1 & ~(alignment2 - 1)) + lightSetNum * 0xC;
    s32 lightSetsOffset = resource->mLightSetsOffset;
    s32* lightSetOffsets = &resource->mLightSetsOffset;
    if (lightSetsOffset != 0) lightSetOffsets = (s32*)((u8*)lightSetOffsets + lightSetsOffset);
    s32 lightSetNum2 = resource->mLightSetNum;
    if (lightSetsOffset == 0) lightSetOffsets = NULL;
    s32* lightSetsEnd = &lightSetOffsets[lightSetNum2];
    s32 lightSetsOffset2 = resource->mLightSetsOffset;
    s32 lightSetEntry = (s32)(lightSetsOffset2 == 0 ? NULL : (u8*)resource + lightSetsOffset2 + 0x24);
    s32 isEmpty = (u32)lightSetEntry != (u32)(s32)lightSetsEnd ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            s32 lightSetOffset = field<s32>(lightSetEntry, 0x0);
            u32 size = calculator->mSize;
            if (lightSetOffset != 0) lightSet = lightSetOffset + lightSetEntry;
            s32 alignment3 = calculator->mAlignment;
            if (lightSetOffset == 0) lightSet = 0;
            lightSetEntry += 4;
            s32 v5 = (s32)((s32)(size + alignment3) - 1 & ~(alignment3 - 1)) + 128;
            calculator->mSize = v5;
            s32 alignment4 = calculator->mAlignment;
            lightSet = field<s32>(lightSet, 0x4);
            calculator->mSize = (v5 + alignment4 - 1 & ~(alignment4 - 1)) + (lightSet << 2);
            isEnd = (u32)lightSetEntry != (u32)(s32)lightSetsEnd ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    s32 alignment5 = calculator->mAlignment;
    s32 v7 = (resource->mCameraNum << 3) + ((s32)(calculator->mSize + alignment5) - 1 & ~(alignment5 - 1));
    calculator->mSize = v7;
    calculator->mSize = (alignment5 + v7 - 1 & ~(alignment5 - 1)) + (resource->mFogNum << 3);
}

void nw::gfx::SceneEnvironmentSetting::initialize(nw::os::IAllocator* allocator, nw::gfx::ResSceneEnvironmentSetting* resource)
{
    s32 newLightSet[4];
    s32 newArray[4];
    s32 v43;
    s32 isEnd;
    s32 lightSetNum = resource->mLightSetNum;
    if (lightSetNum != 0) {
        s32 newMemory = vcall<s32>(allocator, 0x8, lightSetNum * 0xC, 4);
        s32 lightSetNum2 = resource->mLightSetNum;
        field<s32>(newArray, 0x4) = newMemory;
        field<s32>(newArray, 0x8) = newMemory;
        s32 v3 = (field<s32>(newArray, 0xC) & (s32)0xC0000000 | lightSetNum2) & 0x3FFFFFFF;
        field<s32>(newArray, 0x0) = (s32)allocator;
        field<s32>(newArray, 0xC) = v3;
        if ((u32)(s32)&mLightSetAllocator != (u32)(s32)newArray) {
            s32 newLightSetsBegin = field<s32>(newArray, 0x4);
            s32 newLightSetsEnd = field<s32>(newArray, 0x8);
            field<s32>(newArray, 0x4) = (s32)mLightSetsBegin;
            s32 newLightSetCapacity = field<s32>(newArray, 0xC);
            field<s32>(newArray, 0x8) = (s32)mLightSetsEnd;
            field<s32>(newArray, 0xC) = mLightSetCapacity;
            field<s32>(newArray, 0x0) = (s32)mLightSetAllocator;
            mLightSetsBegin = (void*)newLightSetsBegin;
            mLightSetsEnd = (void*)newLightSetsEnd;
            mLightSetCapacity = newLightSetCapacity;
            mLightSetAllocator = allocator;
        }
        s32 oldLightSetsBegin = field<s32>(newArray, 0x4);
        s32 oldLightSetsEnd = field<s32>(newArray, 0x8);
        s32 oldEntry = oldLightSetsBegin;
        if (oldLightSetsBegin != oldLightSetsEnd) {
            do {
                s32 oldLightSet = field<s32>(oldEntry, 0x4);
                if (oldLightSet != 0 && field<u8>(oldEntry, 0x8) != 0) {
                    vcall<void>(oldLightSet, 0x0);
                    s32 oldLightSetAllocator = field<s32>(oldLightSet, 0x4);
                    vcall<void>(oldLightSetAllocator, 0xC, oldLightSet);
                }
                oldEntry += 0xC;
            } while (oldEntry != oldLightSetsEnd);
        }
        s32 v16 = field<s32>(newArray, 0x0);
        field<s32>(newArray, 0x8) = oldLightSetsBegin;
        if (v16 != 0) {
            s32 v17 = field<s32>(newArray, 0x4);
            if (v17 != 0) {
                s32 v18 = field<s32>(newArray, 0x0);
                vcall<void>(v18, 0xC, v17);
            }
        }
        s32 lightSetNum3 = resource->mLightSetNum;
        s32 v21 = (s32)((u8*)mLightSetsEnd + -(s32)mLightSetsBegin);
        s32 v22 = (s32)(((s64)0x2AAAAAAB * v21) >> 32);
        if ((v22 >> 1) - (v22 >> 0x1F) <= lightSetNum3) {
            if ((s32)(mLightSetCapacity & 0x3FFFFFFF) < lightSetNum3) {
                if (mLightSetAllocator && (s32)(mLightSetCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* lightSetAllocator = mLightSetAllocator;
                    s32 grownLightSets = vcall<s32>(lightSetAllocator, 0x8, lightSetNum3 * 0xC, 32);
                    void* lightSetsBegin = mLightSetsBegin;
                    void* lightSetsEnd = mLightSetsEnd;
                    s32 v25 = 0;
                    if (lightSetsBegin != lightSetsEnd) {
                        s32 grownEntry = grownLightSets;
                        do {
                            if (grownEntry != 0) {
                                field<s32>(grownEntry, 0x0) = field<s32>(lightSetsBegin, 0x0);
                                field<s32>(grownEntry, 0x4) = field<s32>(lightSetsBegin, 0x4);
                                field<u8>(grownEntry, 0x8) = field<u8>(lightSetsBegin, 0x8);
                                field<s32>(lightSetsBegin, 0x4) = v25;
                            }
                            lightSetsBegin = (u8*)lightSetsBegin + 0xC;
                            grownEntry += 0xC;
                        } while (lightSetsBegin != lightSetsEnd);
                        s32 v27 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)mLightSetsEnd + -(s32)mLightSetsBegin)) >> 32);
                        v25 = (v27 >> 1) - (v27 >> 0x1F);
                    }
                    void* lightSetsBegin2 = mLightSetsBegin;
                    if (lightSetsBegin2) {
                        nw::os::IAllocator* lightSetAllocator2 = mLightSetAllocator;
                        vcall<void>(lightSetAllocator2, 0xC, (s32)lightSetsBegin2);
                    }
                    mLightSetsBegin = (void*)grownLightSets;
                    mLightSetsEnd = (void*)(grownLightSets + v25 * 0xC);
                    mLightSetCapacity = mLightSetCapacity & (s32)0xC0000000 | lightSetNum3;
                } else {
                    lightSetNum3 = mLightSetCapacity & 0x3FFFFFFF;
                }
            }
            s32 v30 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)mLightSetsEnd + -(s32)mLightSetsBegin)) >> 32);
            s32 entryNum = (v30 >> 1) - (v30 >> 0x1F);
            while (entryNum < lightSetNum3) {
                void* lightSetsBegin3 = mLightSetsBegin;
                s32 v32 = entryNum * 3;
                entryNum++;
                s32 addedEntry = (s32)((u8*)lightSetsBegin3 + v32 * 4);
                if ((s32)((u8*)lightSetsBegin3 + v32 * 4) != 0) {
                    field<s32>(addedEntry, 0x0) = -1;
                    field<s32>(addedEntry, 0x4) = 0;
                    field<u8>(addedEntry, 0x8) = 1;
                }
            }
        } else {
            s32 v34 = (s32)(((s64)0x2AAAAAAB * v21) >> 32);
            if (lightSetNum3 < 0) lightSetNum3 = 0;
            s32 droppedIndex = lightSetNum3;
            if ((v34 >> 1) - (v34 >> 0x1F) > lightSetNum3) {
                do {
                    s32 droppedEntry = (s32)((u8*)mLightSetsBegin + droppedIndex * 12);
                    s32 droppedLightSet = field<s32>(droppedEntry, 0x4);
                    if (droppedLightSet != 0 && field<u8>(droppedEntry, 0x8) != 0) {
                        vcall<void>(droppedLightSet, 0x0);
                        s32 droppedAllocator = field<s32>(droppedLightSet, 0x4);
                        vcall<void>(droppedAllocator, 0xC, droppedLightSet);
                    }
                    droppedIndex++;
                    v43 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)mLightSetsEnd + -(s32)mLightSetsBegin)) >> 32);
                } while ((v43 >> 1) - (v43 >> 0x1F) > droppedIndex);
            }
        }
        s32 lightSetIndex = 0;
        mLightSetsEnd = (u8*)mLightSetsBegin + lightSetNum3 * 12;
        s32 lightSetsOffset = resource->mLightSetsOffset;
        s32* lightSetOffsets = &resource->mLightSetsOffset;
        if (lightSetsOffset != 0) lightSetOffsets = (s32*)((u8*)lightSetOffsets + lightSetsOffset);
        s32 lightSetNum4 = resource->mLightSetNum;
        if (lightSetsOffset == 0) lightSetOffsets = NULL;
        s32* lightSetOffsetsEnd = &lightSetOffsets[lightSetNum4];
        s32 lightSetsOffset2 = resource->mLightSetsOffset;
        s32 lightSetOffset = (s32)(lightSetsOffset2 != 0 ? (u8*)resource + lightSetsOffset2 + 0x24 : (u8*)(void*)lightSetsOffset2);
        s32 isEmpty = (u32)lightSetOffset != (u32)(s32)lightSetOffsetsEnd ? 0 : 1;
        if ((isEmpty ^ 1) != 0) {
            do {
                s32 v46 = lightSetIndex * 3;
                s32 lightSetHolder = (s32)((u8*)mLightSetsBegin + v46 * 4 + 0x4);
                nw::gfx::ResLightSet* resLightSet = (nw::gfx::ResLightSet*)field<s32>(lightSetOffset, 0x0);
                if (resLightSet) resLightSet = (nw::gfx::ResLightSet*)((u8*)resLightSet + lightSetOffset);
                field<s32>(newLightSet, 0x0) = (s32)nw::gfx::LightSet::create(resLightSet, allocator);
                field<u8>(newLightSet, 0xC) = 1;
                field<u8>(newLightSet, 0x4) = 1;
                field<s32>(newLightSet, 0x8) = 0;
                if (lightSetHolder != (s32)newLightSet) {
                    s32 createdLightSet = field<s32>(newLightSet, 0x0);
                    s32 isCreatedOwned = field<s32>(newLightSet, 0x4);
                    field<s32>(newLightSet, 0x0) = field<s32>(lightSetHolder, 0x0);
                    field<u8>(newLightSet, 0x4) = field<u8>(lightSetHolder, 0x4);
                    field<s32>(lightSetHolder, 0x0) = createdLightSet;
                    field<u8>(lightSetHolder, 0x4) = isCreatedOwned;
                }
                s32 previousLightSet = field<s32>(newLightSet, 0x0);
                if (previousLightSet != 0 && field<u8>(newLightSet, 0x4) != 0) {
                    vcall<void>(previousLightSet, 0x0);
                    s32 previousAllocator = field<s32>(previousLightSet, 0x4);
                    vcall<void>(previousAllocator, 0xC, previousLightSet);
                }
                s32 v57 = field<s32>(newLightSet, 0x8);
                if (v57 != 0 && field<u8>(newLightSet, 0xC) != 0) {
                    vcall<void>(v57, 0x0);
                    s32 v60 = field<s32>(v57, 0x4);
                    vcall<void>(v60, 0xC, v57);
                }
                lightSetOffset += 4;
                field<s32>(mLightSetsBegin, v46 * 4) = -1;
                isEnd = (u32)lightSetOffset != (u32)(s32)lightSetOffsetsEnd ? 0 : 1;
                lightSetIndex++;
            } while ((isEnd ^ 1) != 0);
        }
    }
    s32 cameraNum = resource->mCameraNum;
    if (cameraNum != 0) {
        s32 cameraMemory = vcall<s32>(allocator, 0x8, cameraNum << 3, 4);
        s32 cameraNum2 = resource->mCameraNum;
        field<s32>(newArray, 0x4) = cameraMemory;
        field<s32>(newArray, 0x8) = cameraMemory;
        s32 v66 = (field<s32>(newArray, 0xC) & (s32)0xC0000000 | cameraNum2) & 0x3FFFFFFF;
        field<s32>(newArray, 0x0) = (s32)allocator;
        field<s32>(newArray, 0xC) = v66;
        if ((u32)(s32)&mCameraAllocator != (u32)(s32)newArray) {
            s32 newCamerasBegin = field<s32>(newArray, 0x4);
            s32 newCamerasEnd = field<s32>(newArray, 0x8);
            field<s32>(newArray, 0x4) = (s32)mCamerasBegin;
            s32 newCameraCapacity = field<s32>(newArray, 0xC);
            field<s32>(newArray, 0x8) = (s32)mCamerasEnd;
            field<s32>(newArray, 0xC) = mCameraCapacity;
            field<s32>(newArray, 0x0) = (s32)mCameraAllocator;
            mCamerasBegin = (void*)newCamerasBegin;
            mCamerasEnd = (void*)newCamerasEnd;
            mCameraCapacity = newCameraCapacity;
            mCameraAllocator = allocator;
        }
        s32 v70 = field<s32>(newArray, 0x4);
        s32 j = 1;
        s32 v71 = j;
        s32 v72 = field<s32>(newArray, 0x8) - v70;
        if (j + (v72 >> 3) > 1) {
            do {
                j++;
            } while (v71 + (v72 >> 3) > j);
        }
        s32 v73 = field<s32>(newArray, 0x0);
        field<s32>(newArray, 0x8) = v70;
        if (v73 != 0) {
            s32 v74 = field<s32>(newArray, 0x4);
            if (v74 != 0) {
                s32 v75 = field<s32>(newArray, 0x0);
                vcall<void>(v75, 0xC, v74);
            }
        }
    }
    s32 fogNum = resource->mFogNum;
    if (fogNum != 0) {
        s32 fogMemory = vcall<s32>(allocator, 0x8, fogNum << 3, 4);
        s32 fogNum2 = resource->mFogNum;
        field<s32>(newArray, 0x4) = fogMemory;
        field<s32>(newArray, 0x8) = fogMemory;
        s32 v80 = (field<s32>(newArray, 0xC) & (s32)0xC0000000 | fogNum2) & 0x3FFFFFFF;
        field<s32>(newArray, 0x0) = (s32)allocator;
        field<s32>(newArray, 0xC) = v80;
        if ((u32)(s32)&mFogAllocator != (u32)(s32)newArray) {
            s32 newFogsBegin = field<s32>(newArray, 0x4);
            s32 newFogsEnd = field<s32>(newArray, 0x8);
            field<s32>(newArray, 0x4) = (s32)mFogsBegin;
            field<s32>(newArray, 0x8) = (s32)mFogsEnd;
            field<s32>(newArray, 0xC) = mFogCapacity;
            field<s32>(newArray, 0x0) = (s32)mFogAllocator;
            mFogAllocator = allocator;
            mFogsBegin = (void*)newFogsBegin;
            mFogsEnd = (void*)newFogsEnd;
            mFogCapacity = v80;
        }
        s32 k = 1;
        s32 v83 = field<s32>(newArray, 0x4);
        s32 v84 = k;
        s32 v85 = field<s32>(newArray, 0x8) - v83;
        if (k + (v85 >> 3) > 1) {
            do {
                k++;
            } while (v84 + (v85 >> 3) > k);
        }
        s32 v86 = field<s32>(newArray, 0x0);
        field<s32>(newArray, 0x8) = v83;
        if (v86 != 0) {
            s32 v87 = field<s32>(newArray, 0x4);
            if (v87 != 0) {
                s32 v88 = field<s32>(newArray, 0x0);
                vcall<void>(v88, 0xC, v87);
            }
        }
    }
}

nw::gfx::SceneEnvironmentSetting* nw::gfx::SceneEnvironmentSetting::create(nw::gfx::ResSceneEnvironmentSetting* resource, s32 unused, nw::os::IAllocator* allocator)
{
    nw::gfx::SceneEnvironmentSetting* setting;
    nw::gfx::ResSceneEnvironmentSetting* checkedResource = resource && (s32)(resource->mTypeInfo & 0x800000) != 0 ? resource : NULL;
    s32 memory = vcall<s32>(allocator, 0x8, 0x3C, 4);
    if (memory == 0) {
        setting = NULL;
    } else {
        field<s32>(memory, 0x0) = (s32)data_003D8474;
        field<s32>(memory, 0x4) = (s32)allocator;
        field<s32>(memory, 0x8) = (s32)checkedResource;
        field<s32>(memory, 0xC) = 0;
        field<s32>(memory, 0x10) = 0;
        field<s32>(memory, 0x14) = 0;
        field<s32>(memory, 0x18) = 0;
        field<s32>(memory, 0x1C) = 0;
        field<s32>(memory, 0x20) = 0;
        field<s32>(memory, 0x24) = 0;
        field<s32>(memory, 0x28) = 0;
        field<s32>(memory, 0x2C) = 0;
        field<s32>(memory, 0x30) = 0;
        field<s32>(memory, 0x34) = 0;
        setting = (nw::gfx::SceneEnvironmentSetting*)memory;
        field<s32>(memory, 0x38) = 0;
    }
    setting->initialize(allocator, checkedResource);
    return setting;
}
