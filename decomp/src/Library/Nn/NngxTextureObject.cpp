#include "Library/Nn/NngxTextureObject.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/Memory.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxTextureCube.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nn/VertexStateCollection.hpp"
#include "Library/Nw/GlGetFramebuffer.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void nngx::onDmaDone()
{
    nngx::onRequestDone();
}

// The interrupt of a finished request: tells the list's callback and starts what comes next.
void nngx::onRequestDone()
{
    nngx::CommandList* list = sRunningCommandList;
    s32 runRequestNum = list->mRunRequestNum;
    void* callback = list->mCallback;
    nngx::CommandRequest* commandRequest = &list->mRequests[runRequestNum];
    if (callback && (field<u8>(commandRequest, 0x1) != 0 || (runRequestNum + 1 == list->mRequestNum && list->mIsCallbackEnabled))) ((void (*)(s32))callback)(runRequestNum + 1);
    nn::gxlow::disableInterrupts();
    s32 newRunRequestNum = list->mRunRequestNum + 1;
    list->mRunRequestNum = newRunRequestNum;
    if (commandRequest->mStopsList) {
        sIsCommandListBusy = false;
        sIsCommandListRunning = false;
        sIsCommandListStopped = false;
    } else if (newRunRequestNum >= list->mRequestNum) {
        sIsCommandListBusy = false;
    } else {
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

bool nn::gxlow::isVramShared()
{
    return sIsVramShared;
}

nngx::VertexStateCollection* nngx::createVertexStateCollection()
{
    s32 memory;
    void* allocator = sNngxAllocator;
    if (!allocator) {
        memory = 0;
    } else {
        memory = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x278);
    }
    void* collection = (void*)memory;
    if (collection) {
        __aeabi_memclr(collection, 0x278);
        s32 i = 0;
        s32 zero_ = i;
        do {
            s32 attributeWords = i * 3;
            s32 attributeArray = (s32)((u8*)collection + attributeWords * 8);
            s32 attribute = (s32)((u8*)collection + i * 16);
            field<s32>(attributeArray, 0x4) = 4;
            i++;
            field<s32>(attributeArray, 0x8) = 0x1406;
            field<f32>(attribute, 0x130) = 0.0f;
            field<f32>(attribute, 0x12C) = 0.0f;
            field<f32>(attribute, 0x128) = 0.0f;
            s32 lookupTable = (s32)((u8*)collection + attributeWords * 4);
            field<f32>(attribute, 0x134) = 1.0f;
            field<s32>(lookupTable, 0x1EC) = zero_;
            field<s32>(lookupTable, 0x1E8) = 0x3F000000;
            field<s32>(lookupTable, 0x1F0) = zero_;
        } while (i < 0xC);
    }
    return (nngx::VertexStateCollection*)collection;
}

void nngx::freeTextureImage(s32 memoryFlags, nngx::TextureImage* image)
{
    u8* address;
    s32 area;
    s32 id;
    s32 allocationKind;
    void* deallocator = sNngxDeallocator;
    if (memoryFlags != 0x2010000) {
        if (memoryFlags > 0x2010000) {
            if (memoryFlags + (s32)(s32)0xFDFF0000 != 0x10000 && memoryFlags + (s32)(s32)0xFDFF0000 != 0x20000) goto L32;
            address = (u8*)image->mAddress;
            if (!address || !deallocator) goto L32;
            area = image->mArea;
            id = image->mId;
            allocationKind = 0x101;
        } else {
            if (memoryFlags + (s32)(s32)0xFF000000 == 0x10000) {
                address = image->mMainMemoryBuffer;
                if (!address || !deallocator) goto L32;
            } else {
                if (memoryFlags + (s32)(s32)0xFEFF0000 != 0x10000 && memoryFlags + (s32)(s32)0xFEFF0000 != 0x20000) goto L32;
                u32 vramAddress = image->mAddress;
                if ((s32)vramAddress != 0 && deallocator) ((void (*)(s32, s32, s32, s32))deallocator)(image->mArea, 0x101, image->mId, vramAddress);
                address = image->mMainMemoryBuffer;
                if (!address) goto L32;
                deallocator = sNngxDeallocator;
                if (!deallocator) goto L32;
            }
            id = image->mId;
            allocationKind = 0x101;
            area = 0x10000;
        }
        ((void (*)(s32, s32, s32, s32))deallocator)(area, allocationKind, id, (s32)address);
    }
L32:;
    image->mAddress = 0;
    image->mMainMemoryBuffer = NULL;
    image->mSource = NULL;
}

void nngx::detachTextureImage(nngx::TextureImage* image)
{
    if (!image) return;
    nngx::FrameBufferState* state = sFrameBufferState;
    nngx::FrameBuffer* frameBuffer = state->mFrameBuffers;
    while (frameBuffer) {
        for (s32 i = 0; i < 2; i++) {
            s32 attachment = (s32)((u8*)frameBuffer + i * 16);
            if ((u32)field<s32>(attachment, 0xC) == (u32)(s32)image) {
                if (state->mBoundFrameBuffer == frameBuffer) {
                    nngx::ContextState* contextState = sContextState;
                    contextState->mDirtyFlags |= 1;
                }
                field<s32>(attachment, 0xC) = 0;
                field<s32>(attachment, 0x0) = 0;
                field<s32>(attachment, 0x4) = 0;
                field<s32>(attachment, 0x8) = 0;
            }
        }
        frameBuffer = frameBuffer->mNext;
    }
}

nngx::TextureCube* nngx::createTextureCube(s32 id)
{
    s32 memory;
    void* allocator = sNngxAllocator;
    if (!allocator) {
        memory = 0;
    } else {
        memory = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x1CC);
    }
    void* texture = (void*)memory;
    if (texture) {
        __aeabi_memclr(texture, 0x1CC);
        field<s32>(texture, 0x4) = 0x2600;
        field<s32>(texture, 0x0) = 0x2600;
        s32 faces = (s32)((u8*)texture + 0x30);
        field<s32>(texture, 0x8) = 0x2901;
        field<s32>(texture, 0xC) = 0x2901;
        field<f32>(texture, 0x28) = 0.0f;
        field<f32>(texture, 0x24) = 0.0f;
        field<f32>(texture, 0x20) = 0.0f;
        field<f32>(texture, 0x1C) = 0.0f;
        field<f32>(texture, 0x18) = 0.0f;
        field<s32>(texture, 0x2C) = 0;
        s32 i = 3;
        field<s32>(texture, 0x14) = -0x3E8;
        do {
            field<s32>(faces, 0x44) = id;
            i--;
            field<s32>(faces, 0x88) = id;
            faces += 0x88;
        } while (i != 0);
    }
    return (nngx::TextureCube*)texture;
}

nngx::Texture2D* nngx::createTexture2D(s32 id)
{
    s32 memory;
    void* allocator = sNngxAllocator;
    if (!allocator) {
        memory = 0;
    } else {
        memory = ((s32 (*)(s32, s32, s32, s32))allocator)(0x10000, 0x100, 0, 0x78);
    }
    void* texture = (void*)memory;
    if (texture) {
        __aeabi_memclr(texture, 0x78);
        field<s32>(texture, 0x4) = 0x2600;
        field<s32>(texture, 0x0) = 0x2600;
        field<s32>(texture, 0x8) = 0x2901;
        field<s32>(texture, 0xC) = 0x2901;
        field<f32>(texture, 0x24) = 0.0f;
        field<f32>(texture, 0x20) = 0.0f;
        field<f32>(texture, 0x1C) = 0.0f;
        field<f32>(texture, 0x18) = 0.0f;
        field<f32>(texture, 0x28) = 0.0f;
        field<s32>(texture, 0x2C) = 0;
        field<s32>(texture, 0x14) = -0x3E8;
        field<s32>(texture, 0x74) = id;
    }
    return (nngx::Texture2D*)texture;
}

void func_0028B328(void* a0, s32 a1, s32 a2)
{
    s32 v = (u8)a2 | (u8)a2 << 8;
    _memset(a0, a1, v | v << 16);
}
