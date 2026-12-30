#include "Library/Sead/ResourceLoadArg.hpp"

#include "Library/Sead/Decompressor.hpp"
#include "Library/Sead/DirectResource.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileDeviceMgr.hpp"
#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceFactory.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "Types.hpp"

sead::ResourceFactory::~ResourceFactory()
{
    sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
    if (sResourceMgr2) sResourceMgr2->unregisterFactory(this);
}

void sead::ResourceMgr::unregisterFactory(sead::ResourceFactory* factory)
{
    sead::ListNode* listNode = factory ? &factory->mListNode : NULL;
    if (field<s32>(listNode, 0xC) != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        mFactories.mCount--;
    }
}

u8* sead::FileDeviceMgr::tryLoad(sead::FileLoadArg* arg)
{
    s32 pathInDevice[3];
    s32 b13c[65];
    sead::FileLoadArg deviceArg;
    field<s32>(pathInDevice, 0x4) = (s32)b13c;
    field<s32>(pathInDevice, 0x8) = 0x100;
    field<u8>(field<s32>(pathInDevice, 0x4), 0xFF) = 0;
    field<u8>(b13c, 0x0) = 0;
    field<s32>(pathInDevice, 0x0) = (s32)data_003D9CD0;
    sead::FileDevice* fileDevice = findDeviceFromPath(arg->mPath, (sead::BufferedSafeString*)pathInDevice);
    sead::FileDevice* device = fileDevice;
    if (device) {
        field<s32>(&deviceArg, 0x0) = (s32)data_003D9C3C;
        deviceArg.mPath.mStringTop = arg->mPath.mStringTop;
        deviceArg.mBuffer = arg->mBuffer;
        deviceArg.mBufferSize = arg->mBufferSize;
        deviceArg.mHeap = arg->mHeap;
        deviceArg.mAlignment = arg->mAlignment;
        deviceArg.mDivSize = arg->mDivSize;
        deviceArg.mReadSize = arg->mReadSize;
        deviceArg.mRoundupSize = arg->mRoundupSize;
        deviceArg.mNeedsUnload = arg->mNeedsUnload;
        deviceArg.mPath.mStringTop = ((sead::SafeString*)pathInDevice)->cstr();
        fileDevice = (sead::FileDevice*)device->tryLoad(&deviceArg);
        arg->mReadSize = deviceArg.mReadSize;
        arg->mRoundupSize = deviceArg.mRoundupSize;
        arg->mNeedsUnload = deviceArg.mNeedsUnload;
    }
    return (u8*)fileDevice;
}

sead::DirectResource* sead::ResourceFactory::tryCreateWithDecomp(const sead::ResourceLoadArg& arg, sead::Decompressor* decompressor)
{
    u32 dataSize;
    u32 bufferSize;
    s32 isAllocated[1];
    sead::Resource* resource = (sead::Resource*)vcall<s32>(this, 0x14, (s32)arg.mInstanceHeap, arg.mInstanceAlignment);
    if (resource) {
        dataSize = 0;
        bufferSize = 0;
        field<u8>(isAllocated, 0x0) = 0;
        u8* data = decompressor->tryDecompFromDevice(arg, resource, &dataSize, &bufferSize, (bool*)isAllocated);
        if (data) {
            s32 dataSize2 = dataSize;
            s32 bufferSize2 = bufferSize;
            sead::Heap* instanceHeap = arg.mInstanceHeap;
            s8 v5 = field<s8>(isAllocated, 0x0);
            if (field<s32>(resource, 0x20) == 0) {
                field<s32>(resource, 0x20) = (s32)data;
                field<s32>(resource, 0x24) = dataSize2;
                field<s32>(resource, 0x28) = bufferSize2;
                s32 settingFlags = field<s32>(resource, 0x2C);
                field<s32>(resource, 0x2C) = v5 != 0 ? settingFlags | 1 : settingFlags & ~1;
                vcall<void>(resource, 0x14, (s32)data, dataSize2, (s32)instanceHeap, (s32)&bufferSize, (s32)isAllocated);
            }
            return (sead::DirectResource*)resource;
        }
        delete resource;
    }
    return NULL;
}

sead::DirectResource* sead::ResourceFactory::tryCreate(const sead::ResourceLoadArg& arg)
{
    sead::FileLoadArg fileLoadArg;
    u8* data;
    s32 resource = vcall<s32>(this, 0x14, (s32)arg.mInstanceHeap, arg.mInstanceAlignment);
    if (resource != 0) {
        new (&fileLoadArg) sead::SafeString(&cEmptyString[0]);
        fileLoadArg.mBuffer = NULL;
        fileLoadArg.mBufferSize = 0;
        fileLoadArg.mHeap = NULL;
        fileLoadArg.mAlignment = 0;
        fileLoadArg.mDivSize = 0;
        fileLoadArg.mReadSize = 0;
        fileLoadArg.mRoundupSize = 0;
        fileLoadArg.mNeedsUnload = false;
        fileLoadArg.mPath.mStringTop = arg.mPath.mStringTop;
        fileLoadArg.mBuffer = arg.mLoadDataBuffer;
        fileLoadArg.mHeap = arg.mLoadDataHeap;
        fileLoadArg.mDivSize = arg.mDivSize;
        s32 loadDataAlignment = arg.mLoadDataAlignment;
        if (loadDataAlignment != 0) {
            fileLoadArg.mAlignment = loadDataAlignment;
        } else {
            s32 alignmentSign = arg.mInstanceAlignment >= 0 ? 1 : -1;
            fileLoadArg.mAlignment = alignmentSign * vcall<s32>(resource, 0x10);
        }
        sead::FileDevice* device = arg.mDevice;
        if (!device) {
            data = sFileDeviceMgr->tryLoad(&fileLoadArg);
        } else {
            data = device->tryLoad(&fileLoadArg);
        }
        u8* loadedData = data;
        if (loadedData) {
            bool needsUnload = fileLoadArg.mNeedsUnload;
            sead::Heap* instanceHeap = arg.mInstanceHeap;
            u32 readSize = fileLoadArg.mReadSize;
            f32 roundupSize = flt(fileLoadArg.mRoundupSize);
            if (field<s32>(resource, 0x20) == 0) {
                field<s32>(resource, 0x20) = (s32)loadedData;
                field<s32>(resource, 0x24) = readSize;
                field<f32>(resource, 0x28) = roundupSize;
                s32 settingFlags = field<s32>(resource, 0x2C);
                field<s32>(resource, 0x2C) = needsUnload ? settingFlags | 1 : settingFlags & ~1;
                vcall<void>(resource, 0x14, (s32)loadedData, readSize, (s32)instanceHeap);
            }
            return (sead::DirectResource*)resource;
        }
        vcall<void>(resource, 0x4);
    }
    return NULL;
}
