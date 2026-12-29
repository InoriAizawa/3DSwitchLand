#include "Library/Nw/TextureImage.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Library/Nw/GlGetFramebuffer.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void glGetRenderbufferParameteriv(s32 target, s32 pname, s32* params)
{
    s32 format2;
    nngx::RenderBuffer* boundRenderBuffer = sFrameBufferState->mBoundRenderBuffer;
    if (pname != 0x8D51) {
        if (pname > 0x8D51) {
            if (pname - 0x8D51 != 1 && pname - 0x8D51 != 2) {
                if (pname - 0x8D51 != 3 && pname - 0x8D51 != 4) return;
                s32 format = boundRenderBuffer->mImage.mFormat;
                if (format - 0x8100 != 0xA5 && format - 0x8100 != 0xA6 && format - 0x8000 != 0x8F0) goto L48;
                boundRenderBuffer = (nngx::RenderBuffer*)field<s32>(boundRenderBuffer, pname * 4 - 0x2352C);
                goto L45;
            }
        } else {
            if (pname == 0x8D43) {
                boundRenderBuffer = (nngx::RenderBuffer*)boundRenderBuffer->mImage.mHeight;
                goto L45;
            }
            if (pname <= 0x8D43) {
                if (pname - 0x6700 == 0x92) {
                    boundRenderBuffer = (nngx::RenderBuffer*)boundRenderBuffer->mImage.mAddress;
                    goto L45;
                }
                if (pname - 0x8792 != 0x5B0) return;
                boundRenderBuffer = (nngx::RenderBuffer*)boundRenderBuffer->mImage.mWidth;
                goto L45;
            }
            if (pname - 0x8D43 == 1) {
                boundRenderBuffer = (nngx::RenderBuffer*)boundRenderBuffer->mImage.mFormat;
                goto L45;
            }
            if (pname - 0x8D43 != 0xD) return;
        }
    }
    format2 = boundRenderBuffer->mImage.mFormat;
    if (format2 - 0x8000 == 0x58 || format2 - 0x8000 == 0x57 || format2 - 0x8D00 == 0x62 || format2 - 0x8000 == 0x56 || format2 - 0x1800 == 0x108 || format2 - 0x1900 == 7) {
        boundRenderBuffer = (nngx::RenderBuffer*)field<s32>(boundRenderBuffer, pname * 4 - 0x2351C);
        goto L45;
    }
L48:;
    *params = 0;
    return;
L45:;
    *params = (s32)boundRenderBuffer;
}

void glGetFramebufferAttachmentParameteriv(s32 target, s32 attachment, s32 name, s32* value)
{
    s32 v = 0;
    nngx::FrameBuffer* boundFrameBuffer = sFrameBufferState->mBoundFrameBuffer;
    if (attachment - 0x8200 != 0x1A) {
        if (attachment - 0x8C1A == 0xC6) goto LD;
        if (attachment - 0x8CE0 != 32) return;
    }
    v = 1;
LD:;
    if (name - 0x8000 == 0xCD0) {
        v = (s32)((u8*)boundFrameBuffer + v * 16);
        if (field<s32>(v, 0x4) != 0) {
            v = field<s32>(v, 0x0);
            if (v == 0) {
                v = 0x8D41;
                goto L2A;
            }
            if (v != 1) return;
            v = 0x1702;
            *value = v;
            return;
        }
    } else {
        if (name - 0x8CD0 == 1) {
            v = field<s32>(boundFrameBuffer, v * 16 + 0x4);
            goto L2A;
        }
        if (name - 0x8CD0 != 2) {
            if (name - 0x8CD0 != 3) return;
            v = (s32)((u8*)boundFrameBuffer + v * 16);
            if (field<s32>(v, 0xC) != 0 && field<s32>(v, 0x0) == 1) {
                v = field<s32>(v, 0x8);
                if (v - 0xD00 != 0xE1) goto L2A;
            }
        }
    }
    *value = 0;
    return;
L2A:;
    *value = v;
    return;
}

nw::gfx::Skeleton::~Skeleton()
{
    nw::ut::MoveArray* preCalculateCallbacks = mPreCalculateCallbacks;
    if (preCalculateCallbacks) {
        void** begin = preCalculateCallbacks->mBegin;
        void** end = preCalculateCallbacks->mEnd;
        while (begin != end) {
            void* preCallback = *begin;
            s32 v = field<s32>(preCallback, 0x4);
            if (v != 0) {
                vcall<void>(preCallback, 0x4);
                vcall<void>(v, 0xC, (s32)preCallback);
            }
            begin = &begin[1];
        }
        void** begin3 = preCalculateCallbacks->mBegin;
        preCalculateCallbacks->mEnd = begin3;
        nw::os::IAllocator* allocator = preCalculateCallbacks->mAllocator;
        if (allocator && begin3) vcall<void>(allocator, 0xC, (s32)begin3);
        nw::os::IAllocator* ownerAllocator = preCalculateCallbacks->mOwnerAllocator;
        vcall<void>(ownerAllocator, 0xC, (s32)preCalculateCallbacks);
        mPreCalculateCallbacks = NULL;
    }
    nw::ut::MoveArray* postCalculateCallbacks = mPostCalculateCallbacks;
    if (postCalculateCallbacks) {
        void** begin4 = postCalculateCallbacks->mBegin;
        void** end2 = postCalculateCallbacks->mEnd;
        while (begin4 != end2) {
            void* postCallback = *begin4;
            s32 v10 = field<s32>(postCallback, 0x4);
            if (v10 != 0) {
                vcall<void>(postCallback, 0x4);
                vcall<void>(v10, 0xC, (s32)postCallback);
            }
            begin4 = &begin4[1];
        }
        void** begin5 = postCalculateCallbacks->mBegin;
        postCalculateCallbacks->mEnd = begin5;
        nw::os::IAllocator* allocator2 = postCalculateCallbacks->mAllocator;
        if (allocator2 && begin5) vcall<void>(allocator2, 0xC, (s32)begin5);
        nw::os::IAllocator* ownerAllocator2 = postCalculateCallbacks->mOwnerAllocator;
        vcall<void>(ownerAllocator2, 0xC, (s32)postCalculateCallbacks);
        mPostCalculateCallbacks = NULL;
    }
}

void nw::gfx::getFrameBufferAddresses(s32 frameBuffer, void** colorBuffer, void** depthBuffer)
{
    s32 address;
    s32 renderBuffer;
    glBindFramebuffer(0x8D40, frameBuffer);
    s32 renderBufferTarget = 0x8D40 | 0x8D40 >> 0xF;
    if (colorBuffer) {
        glGetFramebufferAttachmentParameteriv(0x8D40, renderBufferTarget - 0x61, 0x8CD1, &renderBuffer);
        glBindRenderbuffer(renderBufferTarget, renderBuffer);
        glGetRenderbufferParameteriv(renderBufferTarget, 0x6792, &address);
        *colorBuffer = (void*)address;
    }
    if (depthBuffer) {
        glGetFramebufferAttachmentParameteriv(0x8D40, 0x8D00, 0x8CD1, &renderBuffer);
        glBindRenderbuffer(renderBufferTarget, renderBuffer);
        glGetRenderbufferParameteriv(renderBufferTarget, 0x6792, &address);
        *depthBuffer = (void*)address;
    }
}

sead::RuntimeTypeInfo::Interface* nw::gfx::Skeleton::getRuntimeTypeInfo()
{
    return (sead::RuntimeTypeInfo::Interface*)&sSkeletonTypeInfo;
}
