#include "Library/Sead/FileDeviceMgr.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorModelParts.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/GlobalRandomDisposer.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/ResourceFactory.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003A2800[];
extern u8 data_003D9618[];
extern u8 data_003DA480[];

sead::ResourceMgr::ResourceMgr()
{
    void* defaultFactory;
    mFactories.mStartEnd.mNext = &mFactories.mStartEnd;
    mFactories.mCount = 0;
    mFactories.mStartEnd.mPrev = &mFactories.mStartEnd;
    mResources.mStartEnd.mNext = &mResources.mStartEnd;
    mResources.mCount = 0;
    mResources.mStartEnd.mPrev = &mResources.mStartEnd;
    mPostCreateResources.mStartEnd.mNext = &mPostCreateResources.mStartEnd;
    mPostCreateResources.mCount = 0;
    mPostCreateResources.mStartEnd.mPrev = &mPostCreateResources.mStartEnd;
    mDecompressors.mStartEnd.mNext = &mDecompressors.mStartEnd;
    mDecompressors.mCount = 0;
    mDecompressors.mStartEnd.mPrev = &mDecompressors.mStartEnd;
    mDefaultFactory = NULL;
    sead::HeapMgr* sHeapMgr2 = sHeapMgr;
    if (sHeapMgr2) {
        void* factory = newFromHeap(0x4C, sHeapMgr2->findContainHeap(this), 4);
        if (!factory) {
            defaultFactory = NULL;
        } else {
            field<s32>(factory, 0x10) = 0;
            field<s32>(factory, 0x14) = 0;
            field<s32>(factory, 0x18) = (s32)factory;
            field<s32>(factory, 0x1C) = 0;
            new (factory) sead::IDisposer();
            defaultFactory = factory;
            field<s32>(factory, 0x0) = (s32)data_003D9D60;
            field<s32>(factory, 0x24) = (s32)((u8*)factory + 0x2C);
            field<s32>(factory, 0x28) = 32;
            field<u8>(field<s32>(factory, 0x24), 0x1F) = 0;
            field<u8>(field<s32>(factory, 0x24), 0x0) = 0;
            field<s32>(factory, 0x20) = (s32)data_003D9CE4;
            field<s32>(defaultFactory, 0x0) = (s32)data_003DA480;
        }
        mDefaultFactory = (sead::ResourceFactory*)defaultFactory;
        registerFactory(mDefaultFactory, (const char*)data_003A2800);
    }
}

sead::Random* sead::GlobalRandom::createInstance(sead::Heap* heap)
{
    if (!sGlobalRandom) {
        void* memory = allocFromHeap(32, heap, 4);
        void* random = memory;
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)memory + 0x10);
        if (iDisposer) {
            new (iDisposer) sead::IDisposer();
            field<s32>(iDisposer, 0x0) = (s32)data_003D9618;
        }
        sGlobalRandomDisposer = (sead::GlobalRandomDisposer*)iDisposer;
        if (random) {
            ((sead::Random*)random)->init();
        } else {
            random = NULL;
        }
        sGlobalRandom = (sead::Random*)random;
    }
    return sGlobalRandom;
}

void sead::FileDeviceMgr::mount(sead::FileDevice* device, const sead::SafeString& driveName)
{
    bool v = driveName.isEqual(sEmptyString);
    if (!v) device->mDriveName.copy(driveName);
    sead::ListNode* listNode = device ? &device->mListNode : NULL;
    s32 list = field<s32>(listNode, 0xC);
    if (list != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(list, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)&mDevices;
    mDevices.mStartEnd.insertFront(listNode);
    mDevices.mCount++;
}
