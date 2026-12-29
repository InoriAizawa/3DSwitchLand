#include "Library/System/SystemKit.hpp"

#include "Library/Cfl/CflManager.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/FileLoader.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Resource/RomFileDevice.hpp"
#include "Library/Resource/SoundItemEntryList.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/DefaultGfxMemoryMgrCtrTypes.hpp"
#include "Library/Sead/FrameBufferBind.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GfxMemoryMgrCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003A2218[];

al::FileLoader::FileLoader(s32 threadPriority)
{
    mThread = NULL;
    mArchiveEntries = NULL;
    mSoundItemEntries = NULL;
    mIsRequested = false;
    mFileDevice = NULL;
    mThread = new al::FileLoaderThread(threadPriority);
    mArchiveEntries = new al::ArchiveEntryList();
    mSoundItemEntries = new al::SoundItemEntryList();
    mFileDevice = new al::RomFileDevice("ctr");
}

al::MemorySystem::MemorySystem(sead::Heap* rootHeap)
{
    mStationedHeap = NULL;
    mStationed2ndHeap = NULL;
    mSequenceHeap = NULL;
    mSceneResourceHeap = NULL;
    mSceneHeap = NULL;
    mPlayerHeap = NULL;
    mCourseSelectResourceHeap = NULL;
    mCourseSelectHeap = NULL;
    field<s32>(this, 0x20) = 0;
    mGfxMemoryMgr = NULL;
    field<s32>(this, 0x28) = 0;
    mPlayerVramPosition = NULL;
    copy<2>(&mAllocFailedDelegate.mFunction, (void*)data_003A2218);
    mAllocFailedDelegate.mObject = this;
    sHeapMgr->setAllocFailedCallback(&mAllocFailedDelegate);
    sead::Heap* stationedHeap2 = create(vcall<s32>(rootHeap, 0x38, 4) - 0xA000, "StationedHeap", rootHeap, 1, false);
    mStationedHeap = stationedHeap2;
    s32 previousHeap = 1;
    al::createHeap(&mStationed2ndHeap, 0x34CCCC, "Stationed2ndHeap", stationedHeap2, false, previousHeap);
    al::createHeap(&mPlayerHeap, 0x180000, "PlayerHeap", mStationedHeap, false, previousHeap);
    sead::Heap* stationedHeap = mStationedHeap;
    if (stationedHeap) previousHeap = (s32)sHeapMgr->setCurrentHeap(stationedHeap);
    mGfxMemoryMgr = new al::GfxMemoryMgr(0xB4CCCD);
    field<s32>(this, 0x28) = (s32)new al::GfxVramPosition();
    mPlayerVramPosition = new al::GfxVramPosition();
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void al::createCategoryResourceAll(const sead::SafeString& categoryName)
{
    s32 localizedPath[35];
    s32 isLocalized[1];
    const char* archiveName;
    const char* entryCategory;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    al::ResourceSystem* resourceSystem = systemKit->mResourceSystem;
    if (resourceSystem->mCategoryTable) {
        al::findResourceCategory((al::ResourceCategoryIter*)((sead::FormatFixedSafeString<128>*)localizedPath), resourceSystem, categoryName);
        s32 categoryIndex = field<s32>(((sead::FormatFixedSafeString<128>*)localizedPath), 0x0);
        const char* categoryBuffer = ((sead::FormatFixedSafeString<128>*)localizedPath)->mStringTop;
        if (categoryIndex != resourceSystem->mCategories.mSize || (s32)categoryBuffer != (s32)resourceSystem) {
            s32 i = 0;
            if (resourceSystem->mCategoryTable->getSize() > 0) {
                do {
                    al::ByamlIter entryIter;
                    if (resourceSystem->mCategoryTable->tryGetIterByIndex(&entryIter, i)) {
                        entryCategory = NULL;
                        if (entryIter.tryGetStringByKey(&entryCategory, "Category") && al::isEqualString(entryCategory, categoryName.cstr())) {
                            al::ByamlIter archivesIter;
                            if (entryIter.tryGetIterByKey(&archivesIter, "Arcs")) {
                                field<u8>(isLocalized, 0x0) = 0;
                                entryIter.tryGetBoolByKey((bool*)isLocalized, "Localized");
                                s32 j = 0;
                                if (archivesIter.getSize() > 0) {
                                    do {
                                        archiveName = NULL;
                                        if (archivesIter.tryGetStringByIndex(&archiveName, j)) {
                                            u8 v13 = field<u8>(isLocalized, 0x0);
                                            new (((sead::FormatFixedSafeString<128>*)localizedPath)) sead::FormatFixedSafeString<128>();
                                            if (v13 != 0) {
                                                al::makeLocalizedArchivePath(((sead::FormatFixedSafeString<128>*)localizedPath), archiveName);
                                                archiveName = ((sead::FormatFixedSafeString<128>*)localizedPath)->cstr();
                                            }
                                            s32 capacity = field<s32>(categoryBuffer, 0x4);
                                            s32 bufferIndex = field<s32>(categoryBuffer, 0x8) + categoryIndex;
                                            if (capacity <= bufferIndex) bufferIndex -= capacity;
                                            resourceSystem->createResource(archiveName, (al::ResourceCategory*)field<s32>(field<s32>(categoryBuffer, 0x0), bufferIndex * 4));
                                        }
                                        j++;
                                    } while (archivesIter.getSize() > j);
                                }
                            }
                        }
                    }
                    i++;
                } while (resourceSystem->mCategoryTable->getSize() > i);
            }
        }
    }
}

al::ResourceSystem::ResourceSystem()
{
    al::ResourceCategoryIter resourceCategoryIter;
    al::Resource* resource = NULL;
    mCategories.mBuffer = (al::ResourceCategory**)resource;
    mCategories.mCapacity = (s32)resource;
    mCategories.mHead = (s32)resource;
    mCategories.mSize = (s32)resource;
    if (mCategoryStorage) {
        mCategories.mBuffer = &mCategoryStorage[0];
        mCategories.mCapacity = 16;
    }
    mCategoryTable = (al::ByamlIter*)resource;
    mCurrentCategoryName = (const char*)resource;
    addCategory("\203\212\203\134\201\133\203\130\203\126\203\130\203\145\203\200" /* リソースシステム */, 1, sead::Heap::getCurrent());
    if (al::isExistArchive("ObjectData/ResourceSystem")) {
        al::Resource* resource2 = findResourceCore("ObjectData/ResourceSystem", NULL);
        al::Resource* resource3 = resource2;
        al::ResourceSystem* resourceSystem = NULL;
        if ((s32)resource3 != (s32)resourceSystem) {
            resource = resource2;
        } else {
            al::findResourceCategory(&resourceCategoryIter, this, "\203\212\203\134\201\133\203\130\203\126\203\130\203\145\203\200" /* リソースシステム */);
            s32 index = resourceCategoryIter.mIndex;
            al::ResourceCategoryBuffer* buffer = resourceCategoryIter.mBuffer;
            if (index == mCategories.mSize) {
                resource3 = (al::Resource*)buffer;
                resourceSystem = this;
                if ((s32)resource3 == (s32)resourceSystem) goto L44;
            }
            s32 capacity = buffer->mCapacity;
            al::ResourceCategory** buffer2 = buffer->mBuffer;
            s32 bufferIndex = buffer->mHead + index;
            if (capacity <= bufferIndex) bufferIndex -= capacity;
            resource = createResource("ObjectData/ResourceSystem", buffer2[bufferIndex]);
        }
    L44:;
        al::Resource* resource4 = resource;
        if (resource4) {
            void* categoryTable = operator new(8);
            if (!categoryTable) {
                mCategoryTable = (al::ByamlIter*)categoryTable;
            } else {
                new (categoryTable) al::ByamlIter(resource4->getByml("ResourceCategoryTable"));
                mCategoryTable = (al::ByamlIter*)categoryTable;
            }
        }
    }
}

void sead::GameFrameworkCtrStereo::initializeGraphicsSystem(sead::Heap* heap, const sead::Vector2f& upperSize, const sead::Vector2f& lowerSize)
{
    sead::Vector2f vector;
    sead::Heap* previousHeap;
    f32 y;
    void* gfxMemoryMgr2;
    if (!heap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(heap);
    }
    sead::GfxMemoryMgrCtr* gfxMemoryMgr = mCreateArg.mGfxMemoryMgr;
    if (!gfxMemoryMgr) {
        u32 gfxHeapSize = mCreateArg.mGfxHeapSize;
        vector.x = 0.0f;
        sead::Heap* gfxHeap = create(gfxHeapSize, "sead::DefaultGfxMemoryMgrCtr", heap, 1, bits(vector.x));
        void* p = newFromHeap(0x24, gfxHeap, 4);
        if (!p) {
            gfxMemoryMgr2 = NULL;
        } else {
            new (p) sead::DefaultGfxMemoryMgrCtr(gfxHeap);
            gfxMemoryMgr2 = p;
        }
        field<u8>(gfxMemoryMgr2, 0x4) = 1;
        sGfxMemoryMgr = (sead::GfxMemoryMgrCtr*)gfxMemoryMgr2;
        nngxInitialize((void*)&allocGraphicsMemory, (void*)&freeGraphicsMemory);
        field<u8>(gfxMemoryMgr2, 0x4) = 0;
    } else {
        gfxMemoryMgr->mIsInitializing = true;
        sGfxMemoryMgr = mCreateArg.mGfxMemoryMgr;
        nngxInitialize((void*)&allocGraphicsMemory, (void*)&freeGraphicsMemory);
        mCreateArg.mGfxMemoryMgr->mIsInitializing = false;
    }
    s32 i = 0;
    do {
        s32 commandBufferSize = mCreateArg.mCommandBufferSize;
        s32 commandRequestNum = mCreateArg.mCommandRequestNum;
        nngxGenCmdlists(1, (s32*)&vector);
        nngxBindCmdlist(bits(vector.x));
        nngxCmdlistStorage(commandBufferSize, commandRequestNum);
        s32 v14 = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(v14, 0xE4) = bits(vector.x);
    } while (i < 2);
    for (s32 j = 0; j < 2; j++) {
        nngxBindCmdlist(mCommandLists[j]);
        nngxSetCmdlistCallback((void*)&onCmdlistDone);
        nngxEnableCmdlistCallback(-1);
    }
    nngxBindCmdlist(mCommandLists[0]);
    vector.x = flt(mCreateArg.mDisplayBufferFormat);
    vector.y = flt(mCreateArg.mUpperWidth);
    s32 displayHeight = mCreateArg.mUpperHeight;
    nngxGenDisplaybuffers(3, &mUpperLeftDisplayBuffers[0]);
    nngxActiveDisplay(0x400);
    for (s32 k = 0; (u32)k < 3; k++) {
        nngxBindDisplaybuffer(mUpperLeftDisplayBuffers[k]);
        nngxDisplaybufferStorage(bits(vector.x), bits(vector.y), displayHeight, 0x10000);
    }
    vector.x = flt(mCreateArg.mDisplayBufferFormat);
    vector.y = flt(mCreateArg.mLowerWidth);
    s32 displayHeight2 = mCreateArg.mLowerHeight;
    nngxGenDisplaybuffers(3, &mLowerDisplayBuffers[0]);
    nngxActiveDisplay(0x401);
    for (s32 m = 0; (u32)m < 3; m++) {
        nngxBindDisplaybuffer(mLowerDisplayBuffers[m]);
        nngxDisplaybufferStorage(bits(vector.x), bits(vector.y), displayHeight2, 0x10000);
    }
    nngxActiveDisplay(0x401);
    s32 n = 0;
    do {
        s32 v42 = (s32)((u8*)this + n * 4);
        nngxBindDisplaybuffer(field<s32>(v42, 0x104));
        nngxGetDisplaybufferParameteri(0x600, (s32*)&vector);
        n++;
        field<s32>(v42, 0x28) = bits(vector.x);
    } while (n < 3);
    s32 lowerWidth = mCreateArg.mLowerWidth;
    s32 upperWidth = mCreateArg.mUpperWidth;
    s32 upperHeight = mCreateArg.mUpperHeight;
    if (upperWidth <= lowerWidth) upperWidth = lowerWidth;
    s32 lowerHeight = mCreateArg.mLowerHeight;
    s32 rowSize = upperWidth << 2;
    if (upperHeight <= lowerHeight) upperHeight = lowerHeight;
    sead::GfxMemoryMgrCtr* sGfxMemoryMgr2 = sGfxMemoryMgr;
    mRenderBuffer.mColorAddress = vcall<s32>(sGfxMemoryMgr2, 0x4, 0x20000, 0x103, 0, rowSize * upperHeight);
    mRenderBuffer.mColorFormat = 0;
    mRenderBuffer.mIsBlock32 = false;
    mRenderBuffer.mColorWidth = upperWidth;
    mRenderBuffer.mColorHeight = upperHeight;
    sead::GfxMemoryMgrCtr* sGfxMemoryMgr3 = sGfxMemoryMgr;
    mRenderBuffer.mDepthAddress = vcall<s32>(sGfxMemoryMgr3, 0x4, 0x30000, 0x103, 0, rowSize * upperHeight);
    mRenderBuffer.mDepthFormat = 3;
    mRenderBuffer.mDepthWidth = upperWidth;
    mRenderBuffer.mDepthHeight = upperHeight;
    mRenderBuffer.mWidth = upperWidth;
    mRenderBuffer.mHeight = upperHeight;
    void* upperFrameBuffer = newFromHeap(0x64, heap, 4);
    void* p5 = upperFrameBuffer;
    if (p5) {
        y = upperSize.y;
        vector.y = upperSize.x;
        vector.x = y;
        new (p5) sead::FrameBufferCtr(&mRenderBuffer, &vector, p5, (f32)mCreateArg.mUpperX, (f32)mCreateArg.mUpperY, 240.0f, 400.0f);
        upperFrameBuffer = p5;
    }
    mUpperFrameBuffer = (sead::FrameBufferCtr*)upperFrameBuffer;
    void* lowerFrameBuffer = newFromHeap(0x64, heap, 4);
    if (lowerFrameBuffer) {
        void* y2 = (void*)bits(lowerSize.y);
        vector.y = lowerSize.x;
        vector.x = flt((s32)y2);
        new (lowerFrameBuffer) sead::FrameBufferCtr(&mRenderBuffer, &vector, y2, (f32)mCreateArg.mLowerX, (f32)mCreateArg.mLowerY, 240.0f, 320.0f);
    }
    mLowerFrameBuffer = (sead::FrameBufferCtr*)lowerFrameBuffer;
    sead::bindFrameBuffer(mUpperFrameBuffer);
    void* graphics = newFromHeap(0x100, heap, 4);
    if (graphics) new (graphics) sead::GraphicsCtr();
    sGraphics = (sead::GraphicsCtr*)graphics;
    ((sead::GraphicsCtr*)graphics)->initialize();
    (s32&)vector.x = 0x10000;
    s32 upperWidth2 = mCreateArg.mUpperWidth;
    s32 upperHeight2 = mCreateArg.mUpperHeight;
    s32 displayBufferFormat = mCreateArg.mDisplayBufferFormat;
    nngxGenDisplaybuffers(3, &mUpperRightDisplayBuffers[0]);
    nngxActiveDisplay(0x410);
    for (s32 v63 = 0; (u32)v63 < 3; v63++) {
        nngxBindDisplaybuffer(mUpperRightDisplayBuffers[v63]);
        nngxDisplaybufferStorage(displayBufferFormat, upperWidth2, upperHeight2, bits(vector.x));
    }
    nngxSetDisplayMode(0x702);
    sead::Heap* heap4 = previousHeap;
    if ((u32)(s32)previousHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap4);
}
