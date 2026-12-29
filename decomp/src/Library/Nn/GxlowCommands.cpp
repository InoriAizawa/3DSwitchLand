#include "Library/Nn/GxlowCommands.hpp"

#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/FrameBufferFormat.hpp"
#include "Library/Nn/GxlowDisplayCapture.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nn::gxlow::InterruptReceiver::~InterruptReceiver()
{
    s32 v8;
    s32 v10;
    s32 v12;
    s32 v4;
    mThread.join();
    s32 handle = mThread.mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mThread.mHandle = 0;
    }
    mSharedMemory.finalizeMapped();
    s32 handle2 = mSharedMemory.mHandle;
    if (handle2 != 0) {
        s32 v7 = ::svc<0x23, 0x1>(v8, handle2);
        mSharedMemory.mHandle = 0;
    }
    s32 queueEvent = mQueueEvent;
    if (queueEvent != 0) {
        s32 v9 = ::svc<0x23, 0x1>(v10, queueEvent);
        mQueueEvent = 0;
    }
    s32 event = mEvent;
    if (event != 0) {
        s32 v11 = ::svc<0x23, 0x1>(v12, event);
        mEvent = 0;
    }
}

void nn::gxlow::getDisplayCaptureInfo(nn::applet::DisplayCaptureInfo* info)
{
    nn::gxlow::ipcImportDisplayCaptureInfo(nn::gxlow::getSession(), info);
    FrameBufferFormat upperFormat = info->mUpperFormat;
    if ((upperFormat & 0x70) == 0) {
        info->mUpperFormat = cFrameBufferFormat_None;
    } else {
        if ((upperFormat & 32) == 0) info->mUpperRightAddress = info->mUpperLeftAddress;
        info->mUpperFormat = (FrameBufferFormat)(upperFormat & 7);
    }
    info->mLowerFormat = (FrameBufferFormat)(info->mLowerFormat & 7);
    if (info->mUpperLeftAddress == 0) info->mUpperFormat = cFrameBufferFormat_None;
    if (info->mUpperRightAddress == 0) info->mUpperFormat = cFrameBufferFormat_None;
    s32 lowerLeftAddress = info->mLowerLeftAddress;
    if (lowerLeftAddress == 0) info->mLowerFormat = cFrameBufferFormat_None;
    info->mLowerRightAddress = lowerLeftAddress;
}

s32 nn::gxlow::ipcFlushDataCache(s32* session, s32 process, void* address, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x90) = process;
    field<s32>(tls(), 0x84) = (s32)address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0;
    field<s32>(tls(), 0x80) = 0x80082;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::gxlow::ipcSaveVramSystemArea(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x190000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::gxlow::ipcSetLcdForceBlack(s32* session, bool isForceBlack)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xB0040;
    field<u8>(tls(), 0x84) = isForceBlack;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
