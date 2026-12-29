#include "Library/Nn/AppletCommands.hpp"

#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_00400042[];

void nn::applet::prepareToStartSystemAppletImpl()
{
    nn::applet::ipcPrepareToStartSystemApplet(sSystemAppletId);
}

void nn::applet::startSystemAppletImpl()
{
    nn::applet::ipcStartSystemApplet(sSystemAppletId, sSystemAppletParameter, sSystemAppletParameterSize, *sSystemAppletHandle);
}

void nn::applet::prepareToStartLibraryAppletImpl()
{
    nn::applet::ipcPrepareToStartLibraryApplet(sLibraryAppletId);
}

void nn::applet::startLibraryAppletImpl()
{
    nn::applet::ipcStartLibraryApplet(sLibraryAppletId, sLibraryAppletParameter, sLibraryAppletParameterSize, *sLibraryAppletHandle);
}

void nn::applet::preloadLibraryAppletImpl()
{
    nn::applet::ipcPreloadLibraryApplet(sPreloadedLibraryAppletId);
}

void nn::os::SharedMemoryBlock::attach(s32 handle, s32 size, s32 otherPermission)
{
    attachAndMap(handle, size, otherPermission, 3);
}

s32 nn::applet::wrap(void* out, void* in, s32 inSize, s32 nonceOffset, s32 nonceSize)
{
    s32 index;
    nn::Handle handle;
    s32 v12;
    s32 mutex = sAptMutex;
    if (mutex != 0) {
        handle.mValue = mutex;
        s32 waitResult = nn::svc::WaitSynchronizationN(&index, &handle, 1, false, -1, -1);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
    }
    nn::applet::openSession();
    s32 result = nn::applet::ipcWrap(out, in, inSize + 16, inSize, nonceOffset, nonceSize);
    nn::applet::closeSession();
    s32 sAptMutex3 = sAptMutex;
    if (sAptMutex3 != 0) {
        s32 releaseResult = ::svc<0x14, 0x1>(v12, sAptMutex3);
        if ((s32)((u32)releaseResult >> 0x1F) != 0) nn::err::handleFailedResult(releaseResult);
    }
    return result;
}

s32 nn::applet::ipcGetAppletInfo(s32 appletId, u64* programId, u8* mediaType, u8* isRegistered, u8* isLoaded, s32* attributes)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = 0x60040;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) {
        copy<2>(programId, (void*)(tls() + 0x88));
        *mediaType = field<u8>(tls(), 0x90);
        *isRegistered = field<u8>(tls(), 0x94);
        *isLoaded = field<u8>(tls(), 0x98);
        *attributes = field<s32>(tls(), 0x9C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::applet::ipcJumpToHomeMenu(void* parameter, s32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x84) = parameterSize;
    field<s32>(tls(), 0x88) = 0;
    field<s32>(tls(), 0x94) = (s32)parameter;
    field<s32>(tls(), 0x90) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0x8C) = handle;
    field<s32>(tls(), 0x80) = 0x2C0044;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcStartSystemApplet(s32 appletId, void* parameter, s32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x88) = parameterSize;
    field<s32>(tls(), 0x8C) = 0;
    field<s32>(tls(), 0x94) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0x98) = (s32)parameter;
    field<s32>(tls(), 0x90) = handle;
    field<s32>(tls(), 0x80) = 0x1F0084;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcStartLibraryApplet(s32 appletId, void* parameter, s32 parameterSize, s32 handle)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x88) = parameterSize;
    field<s32>(tls(), 0x8C) = 0;
    field<s32>(tls(), 0x94) = 0 | parameterSize << 0xE | 2;
    field<s32>(tls(), 0x98) = (s32)parameter;
    field<s32>(tls(), 0x90) = handle;
    field<s32>(tls(), 0x80) = 0x1E0084;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcPreloadLibraryApplet(s32 appletId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = 0x160040;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcSendCaptureBufferInfo(nn::applet::CaptureBufferInfo* info, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x8C) = (s32)info;
    field<s32>(tls(), 0x88) = 0 | size << 0xE | 2;
    field<s32>(tls(), 0x80) = (s32)data_00400042;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

void nn::applet::prepareToJumpToHomeMenuImpl()
{
    nn::applet::ipcPrepareToJumpToHomeMenu();
}

s32 nn::applet::ipcPrepareToJumpToHomeMenu()
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x2B0000;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcPrepareToStartSystemApplet(s32 appletId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = 0x190040;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcPrepareToStartLibraryApplet(s32 appletId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = 0x180040;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcWrap(void* out, void* in, s32 outSize, s32 inSize, s32 nonceOffset, s32 nonceSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x460104;
    field<s32>(tls(), 0x84) = outSize;
    field<s32>(tls(), 0x88) = inSize;
    field<s32>(tls(), 0x8C) = nonceOffset;
    field<s32>(tls(), 0x98) = (s32)in;
    field<s32>(tls(), 0xA0) = (s32)out;
    field<s32>(tls(), 0x9C) = 0xC | outSize << 4;
    field<s32>(tls(), 0x94) = 0xA | inSize << 4;
    field<s32>(tls(), 0x90) = nonceSize;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcUnwrap(void* out, void* in, s32 outSize, s32 inSize, s32 nonceOffset, s32 nonceSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x470104;
    field<s32>(tls(), 0x84) = outSize;
    field<s32>(tls(), 0x88) = inSize;
    field<s32>(tls(), 0x8C) = nonceOffset;
    field<s32>(tls(), 0x98) = (s32)in;
    field<s32>(tls(), 0xA0) = (s32)out;
    field<s32>(tls(), 0x9C) = 0xC | outSize << 4;
    field<s32>(tls(), 0x94) = 0xA | inSize << 4;
    field<s32>(tls(), 0x90) = nonceSize;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::unwrap(void* out, void* in, s32 inSize, s32 nonceOffset, s32 nonceSize)
{
    s32 index;
    nn::Handle handle;
    s32 v12;
    s32 mutex = sAptMutex;
    if (mutex != 0) {
        handle.mValue = mutex;
        s32 waitResult = nn::svc::WaitSynchronizationN(&index, &handle, 1, false, -1, -1);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
    }
    nn::applet::openSession();
    s32 result = nn::applet::ipcUnwrap(out, in, inSize - 16, inSize, nonceOffset, nonceSize);
    nn::applet::closeSession();
    s32 sAptMutex3 = sAptMutex;
    if (sAptMutex3 != 0) {
        s32 releaseResult = ::svc<0x14, 0x1>(v12, sAptMutex3);
        if ((s32)((u32)releaseResult >> 0x1F) != 0) nn::err::handleFailedResult(releaseResult);
    }
    return result;
}
