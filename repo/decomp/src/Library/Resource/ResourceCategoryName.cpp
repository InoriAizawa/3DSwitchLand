#include "Library/Resource/ResourceCategoryName.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/MiiIconBase.hpp"
#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Library/Nw/GlGetFramebuffer.hpp"
#include "Library/Nw/GlTexParameter.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/FrameBuffer.hpp"
#include "Library/Sead/FrameBufferBind.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Library/System/SystemKit.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u8 data_003D9B6C[];
extern u8 data_003DA1A4[];

void sead::forEachStrTreeMapNode(sead::StrTreeMapNode* node, const sead::StrTreeMapNodeDelegate& delegate)
{
    sead::StrTreeMapNode* left = node->mLeft;
    if (left) sead::forEachStrTreeMapNode(left, delegate);
    void* object = delegate.mObject;
    if (object) {
        if (delegate.mFunction == 0) {
            s32 functionAdjustment = delegate.mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) goto L1A;
        }
        pcall<void>(object, &delegate.mFunction, (s32)node);
    }
L1A:;
    sead::StrTreeMapNode* right = node->mRight;
    if (right) sead::forEachStrTreeMapNode(right, delegate);
}

// The category of the resource table whose list of archives holds the path; null if there is none.
const char* al::ResourceSystem::findCategoryName(const sead::SafeString& path)
{
    const char* archivePath;
    const char* categoryName;
    s32 isLocalized[4];
    al::ByamlIter* categoryTable = mCategoryTable;
    if (categoryTable) {
        s32 categoryIndex = 0;
        if (categoryTable->getSize() > 0) {
            for (;;) {
                al::ByamlIter categoryIter;
                if (mCategoryTable->tryGetIterByIndex(&categoryIter, categoryIndex)) {
                    categoryName = NULL;
                    if (categoryIter.tryGetStringByKey(&categoryName, "Category")) {
                        al::ByamlIter archiveListIter;
                        categoryIter.tryGetIterByKey(&archiveListIter, "Arcs");
                        field<u8>(isLocalized, 0x0) = 0;
                        categoryIter.tryGetBoolByKey((bool*)isLocalized, "Localized");
                        s32 archiveIndex = 0;
                        if (archiveListIter.getSize() > 0) {
                            for (;;) {
                                archivePath = NULL;
                                if (archiveListIter.tryGetStringByIndex(&archivePath, archiveIndex)) {
                                    u8 isLocalizedPath = field<u8>(isLocalized, 0x0);
                                    sead::FormatFixedSafeString<128> localizedPath;
                                    if (isLocalizedPath != 0) {
                                        al::makeLocalizedArchivePath(&localizedPath, archivePath);
                                        archivePath = localizedPath.cstr();
                                    }
                                    if (al::isEqualString(archivePath, path.cstr())) break;
                                }
                                archiveIndex++;
                                if (archiveListIter.getSize() <= archiveIndex) goto L61;
                            }
                            categoryTable = (al::ByamlIter*)categoryName;
                            return (const char*)categoryTable;
                        }
                    }
                }
            L61:;
                categoryIndex++;
                if (mCategoryTable->getSize() <= categoryIndex) return NULL;
            }
            categoryTable = (al::ByamlIter*)categoryName;
            return (const char*)categoryTable;
        }
        return NULL;
    }
    return (const char*)categoryTable;
}

// The same code as sead::forEachStrTreeMapNode, made once more for the function that removes a category.
void sead::forEachStrTreeMapNodeToRemove(sead::StrTreeMapNode* node, const sead::StrTreeMapNodeDelegate& delegate)
{
    sead::StrTreeMapNode* left = node->mLeft;
    if (left) sead::forEachStrTreeMapNodeToRemove(left, delegate);
    void* object = delegate.mObject;
    if (object) {
        if (delegate.mFunction == 0) {
            s32 functionAdjustment = delegate.mFunctionAdjustment;
            if ((functionAdjustment & 1) == 0 || functionAdjustment == 0) goto L1A;
        }
        pcall<void>(object, &delegate.mFunction, (s32)node);
    }
L1A:;
    sead::StrTreeMapNode* right = node->mRight;
    if (right) sead::forEachStrTreeMapNodeToRemove(right, delegate);
}

void glBindRenderbuffer(s32 target, s32 renderBuffer)
{
    nngx::RenderBuffer* renderBufferObj;
    s32 id;
    void* sNngxAllocator2;
    s32 newRenderBuffer;
    nngx::FrameBufferState* sFrameBufferState3;
    nngx::RenderBuffer* previous;
    nngx::FrameBufferState* frameBufferState = sFrameBufferState;
    nngx::ContextState* context = sContextState;
    nngx::RenderBuffer* boundRenderBuffer = frameBufferState->mBoundRenderBuffer;
    if (!boundRenderBuffer || boundRenderBuffer->mImage.mId != renderBuffer) {
        if (renderBuffer != 0) {
            renderBufferObj = frameBufferState->mRenderBuffers;
            if (renderBufferObj) {
                for (;;) {
                    id = renderBufferObj->mImage.mId;
                    if ((u32)id >= (u32)renderBuffer) break;
                    renderBufferObj = renderBufferObj->mNext;
                    if (!renderBufferObj) goto L1C;
                }
                if (renderBufferObj && id == renderBuffer) goto L46;
            }
        L1C:;
            sNngxAllocator2 = sNngxAllocator;
            if (!sNngxAllocator2) {
                newRenderBuffer = 0;
            } else {
                newRenderBuffer = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x48);
            }
            renderBufferObj = (nngx::RenderBuffer*)newRenderBuffer;
            if (renderBufferObj) __aeabi_memclr(renderBufferObj, 0x48);
            renderBufferObj->mImage.mId = renderBuffer;
            sFrameBufferState3 = sFrameBufferState;
            previous = sFrameBufferState3->mRenderBuffers;
            if (!previous) {
                sFrameBufferState3->mRenderBuffers = renderBufferObj;
            } else if ((u32)previous->mImage.mId > (u32)renderBuffer) {
                renderBufferObj->mNext = previous;
                sFrameBufferState3->mRenderBuffers = renderBufferObj;
            } else {
                nngx::RenderBuffer* next = previous->mNext;
                if (next) {
                    while ((u32)next->mImage.mId <= (u32)renderBuffer) {
                        previous = next;
                        next = next->mNext;
                        if (!next) goto L45;
                    }
                    previous->mNext = renderBufferObj;
                    renderBufferObj->mNext = next;
                    if (next) goto L46;
                }
            L45:;
                previous->mNext = renderBufferObj;
            }
        L46:;
            if (renderBuffer != 0) goto L49;
        }
        renderBufferObj = NULL;
    L49:;
        sFrameBufferState->mBoundRenderBuffer = renderBufferObj;
        context->mDirtyFlags |= 1;
    }
}

void glBindFramebuffer(s32 target, s32 frameBuffer)
{
    s32 id;
    void* sNngxAllocator2;
    nngx::FrameBufferState* sFrameBufferState3;
    nngx::FrameBuffer* previous;
    nngx::ContextState* context = sContextState;
    nngx::FrameBufferState* frameBufferState = sFrameBufferState;
    if (frameBufferState->mBoundFrameBuffer->mId != frameBuffer) {
        nngx::FrameBuffer* frameBufferObj = frameBufferState->mFrameBuffers;
        if (frameBufferObj) {
            for (;;) {
                id = frameBufferObj->mId;
                if ((u32)id >= (u32)frameBuffer) break;
                frameBufferObj = frameBufferObj->mNext;
                if (!frameBufferObj) goto L18;
            }
            if (frameBufferObj && id == frameBuffer) goto L4B;
        }
    L18:;
        sNngxAllocator2 = sNngxAllocator;
        if (!sNngxAllocator2) {
            frameBufferObj = NULL;
        } else {
            frameBufferObj = (nngx::FrameBuffer*)((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x28);
        }
        if (frameBufferObj) {
            frameBufferObj->mColorAttachment.mType = 0;
            frameBufferObj->mColorAttachment.mId = 0;
            frameBufferObj->mColorAttachment.mTextureTarget = 0;
            frameBufferObj->mColorAttachment.mImage = NULL;
            frameBufferObj->mDepthAttachment.mType = 0;
            frameBufferObj->mDepthAttachment.mId = 0;
            frameBufferObj->mDepthAttachment.mTextureTarget = 0;
            frameBufferObj->mDepthAttachment.mImage = NULL;
            frameBufferObj->mId = 0;
            frameBufferObj->mNext = NULL;
            frameBufferObj->mColorAttachment.mType = 0;
            frameBufferObj->mDepthAttachment.mType = 0;
        }
        frameBufferObj->mId = frameBuffer;
        frameBufferObj->mNext = NULL;
        sFrameBufferState3 = sFrameBufferState;
        previous = sFrameBufferState3->mFrameBuffers;
        if (!previous) {
            sFrameBufferState3->mFrameBuffers = frameBufferObj;
        } else if ((u32)previous->mId > (u32)frameBuffer) {
            frameBufferObj->mNext = previous;
            sFrameBufferState3->mFrameBuffers = frameBufferObj;
        } else {
            nngx::FrameBuffer* next = previous->mNext;
            if (next) {
                while ((u32)next->mId <= (u32)frameBuffer) {
                    previous = next;
                    next = next->mNext;
                    if (!next) goto L4A;
                }
                previous->mNext = frameBufferObj;
                frameBufferObj->mNext = next;
                if (next) goto L4B;
            }
        L4A:;
            previous->mNext = frameBufferObj;
        }
    L4B:;
        sFrameBufferState->mBoundFrameBuffer = frameBufferObj;
        context->mDirtyFlags |= 1;
    }
}

u32 MiiIconDrawer::draw(MiiIcon* icon, MiiTexture* texture)
{
    s32 frameBufferCtr2[1];
    s32 oldFrameBuffer[4];
    s32 frameBufferCtr[25];
    cfl::IconDesc iconDesc;
    s32 oldRenderBuffer[3];
    u32 isDrawn = icon->isLoaded();
    if ((s32)isDrawn != 0) {
        glGetIntegerv(0x8CA6, (s32*)oldFrameBuffer);
        glGetIntegerv(0x8CA7, (s32*)oldRenderBuffer);
        s32 width = texture->mWidth;
        s32 height = texture->mHeight;
        nn::gr::RenderBuffer renderBuffer;
        renderBuffer.mColorAddress = (s32)texture->mBuffer;
        u8 format = texture->mFormat;
        renderBuffer.mColorWidth = width;
        renderBuffer.mColorHeight = height;
        renderBuffer.mColorFormat = format;
        renderBuffer.mIsBlock32 = false;
        renderBuffer.mWidth = width;
        renderBuffer.mHeight = height;
        f32 maxX = 0.0f + (f32)width;
        void* depthBuffer = mDepthBuffer;
        renderBuffer.mDepthFormat = 3;
        renderBuffer.mDepthAddress = (s32)depthBuffer;
        f32 maxY = 0.0f + (f32)height;
        field<s32>(frameBufferCtr, 0x0) = (s32)data_003DA1A4;
        renderBuffer.mDepthWidth = width;
        renderBuffer.mDepthHeight = height;
        field<f32>(frameBufferCtr, 0x4) = (f32)width;
        field<f32>(frameBufferCtr, 0x8) = (f32)height;
        if (!(maxX > 0.0f)) {
            field<f32>(frameBufferCtr, 0xC) = maxX;
            maxX = 0.0f;
        } else {
            field<f32>(frameBufferCtr, 0xC) = 0.0f;
        }
        field<f32>(frameBufferCtr, 0x14) = maxX;
        if (0.0f < maxY) {
            field<f32>(frameBufferCtr, 0x10) = 0.0f;
            field<f32>(frameBufferCtr, 0x18) = maxY;
        } else {
            field<f32>(frameBufferCtr, 0x10) = maxY;
            field<f32>(frameBufferCtr, 0x18) = 0.0f;
        }
        field<s32>(frameBufferCtr, 0x0) = (s32)data_003D9B6C;
        memcpy((void*)((s32)frameBufferCtr + 0x1C), &renderBuffer, 0x48);
        s32 colorWidth = renderBuffer.mColorWidth;
        u32 colorAddress = renderBuffer.mColorAddress;
        field<u8>(frameBufferCtr, 0x20) = format;
        field<s32>(frameBufferCtr, 0x24) = colorWidth;
        s32 colorHeight = renderBuffer.mColorHeight;
        field<s32>(frameBufferCtr, 0x1C) = colorAddress;
        field<s32>(frameBufferCtr, 0x28) = colorHeight;
        field<u8>(frameBufferCtr, 0x21) = 0;
        memcpy((void*)((s32)frameBufferCtr + 0x2C), &renderBuffer.mClearColor, 16);
        field<s32>(frameBufferCtr, 0x40) = renderBuffer.mDepthAddress;
        field<u8>(frameBufferCtr, 0x44) = renderBuffer.mDepthFormat;
        field<s32>(frameBufferCtr, 0x48) = renderBuffer.mDepthWidth;
        field<s32>(frameBufferCtr, 0x4C) = renderBuffer.mDepthHeight;
        field<s32>(frameBufferCtr, 0x50) = bits(renderBuffer.mClearDepth);
        field<u8>(frameBufferCtr, 0x54) = renderBuffer.mClearStencil;
        field<s32>(frameBufferCtr, 0x5C) = renderBuffer.mWidth;
        field<s32>(frameBufferCtr, 0x60) = renderBuffer.mHeight;
        sead::bindFrameBuffer((sead::FrameBufferCtr*)frameBufferCtr);
        u32 drawAddress = renderBuffer.mColorAddress;
        al::SystemKit* systemKit = alProjectInterface::getSystemKit();
        systemKit->mMiiShader->use();
        iconDesc.mWidth = width;
        iconDesc.mHeight = height;
        u8 textureFormat = texture->mFormat;
        iconDesc.mBackgroundType = 1;
        iconDesc.mFormat = textureFormat == 0 ? 0x8058 : (textureFormat == 2 ? 0x8057 : (textureFormat == 3 ? 0x8D62 : (textureFormat == 4 ? 0x8056 : -1)));
        u32 backgroundColor = texture->mBackgroundColor;
        field<u8>(&iconDesc, 0x10) = 1;
        iconDesc.mBackgroundColor = backgroundColor;
        iconDesc.mIsOnlyTranslucent = false;
        iconDesc.mCallback = (s32)&al::setMiiShaderCombiners;
        iconDesc.mCallbackArg = 0;
        nngxWaitCmdlistDone();
        nngxUpdateState(0x3FFF);
        al::GfxMemoryMgr::useSystemHeap();
        nngxValidateState(0x3FFF, true);
        al::GfxMemoryMgr::useSceneHeap();
        icon->draw(drawAddress, 0, &iconDesc);
        nngxUpdateState(0x3FFF);
        glBindFramebuffer(0x8D40, field<s32>(oldFrameBuffer, 0x0));
        glBindRenderbuffer(0x8D41, field<s32>(oldRenderBuffer, 0x0));
        ((sead::FrameBuffer*)frameBufferCtr2)->sead::FrameBuffer::~FrameBuffer();
        isDrawn = drawAddress;
    }
    return isDrawn;
}
