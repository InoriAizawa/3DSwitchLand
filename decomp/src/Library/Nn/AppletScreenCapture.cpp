#include "Library/Nn/AppletScreenCapture.hpp"

#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/FrameBufferFormat.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::applet::sendScreensToLibraryApplet(s32 appletId)
{
    s32 responseHandle[17];
    s32 v22;
    nn::applet::getDisplayCaptureInfo((nn::applet::DisplayCaptureInfo*)((s32)responseHandle + 0x24));
    nn::applet::waitForRegistration(appletId, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    sCaptureBufferInfo.mUpperFormat = (FrameBufferFormat)field<s32>(responseHandle, 0x2C);
    sCaptureBufferInfo.mLowerFormat = (FrameBufferFormat)field<s32>(responseHandle, 0x3C);
    if (field<s32>(responseHandle, 0x24) != field<s32>(responseHandle, 0x28)) {
        sCaptureBufferInfo.mIs3D = true;
    } else {
        sCaptureBufferInfo.mIs3D = false;
    }
    sCaptureBufferInfo.calculateOffsets();
    field<s32>(responseHandle, 0x4) = 0;
    field<s32>(responseHandle, 0x8) = 0;
    field<s32>(responseHandle, 0xC) = 0;
    field<s32>(responseHandle, 0x10) = 0;
    field<u8>(responseHandle, 0x14) = 0;
    field<s32>(responseHandle, 0x18) = 0;
    field<u8>(responseHandle, 0x1C) = 0;
    nn::applet::sendParameter(appletId, 2, (void*)&sCaptureBufferInfo, 32, sNoHandle, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    field<s32>(responseHandle, 0x0) = 0;
    nn::applet::waitForResponse(appletId, (s32*)responseHandle);
    ((nn::os::SharedMemoryBlock*)((s32)responseHandle + 4))->attach(field<s32>(responseHandle, 0x0), sCaptureBufferInfo.mSize, 3);
    nn::applet::copyScreens(field<s32>(responseHandle, 0xC), (nn::applet::DisplayCaptureInfo*)((s32)responseHandle + 0x24), &sCaptureBufferInfo);
    ((nn::os::SharedMemoryBlock*)((s32)responseHandle + 4))->finalize();
    nn::applet::sendCaptureBufferInfo(&sCaptureBufferInfo, 32);
    ((nn::os::SharedMemoryBlock*)((s32)responseHandle + 4))->finalize();
    s32 v20 = field<s32>(responseHandle, 0x18);
    if (v20 != 0) {
        s32 v21 = ::svc<0x23, 0x1>(v22, v20);
        field<s32>(responseHandle, 0x18) = 0;
    }
    return 0;
}

bool nn::applet::getAppletInfo(s32 appletId, u64* programId, u8* mediaType, u8* isRegistered, u8* isLoaded, s32* attributes)
{
    s32 attributesValue;
    s32 b34[3];
    s32 programIdValue[3];
    s32 v8;
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcGetAppletInfo(appletId, (u64*)programIdValue, (u8*)((s32)b34 + 8), (u8*)((s32)b34 + 4), (u8*)b34, &attributesValue);
    nn::applet::closeSession();
    s32 releaseResult = ::svc<0x14, 0x1>(v8, sAptMutex);
    if ((s32)((u32)releaseResult >> 0x1F) != 0) nn::err::handleFailedResult(releaseResult);
    s32 isSuccess = (result >> 0x1F) + 1;
    if (isSuccess != 0) {
        if (programId) copy<2>(programId, programIdValue);
        if (mediaType) *mediaType = field<u8>(b34, 0x8);
        if (isRegistered) *isRegistered = field<u8>(b34, 0x4);
        if (isLoaded) *isLoaded = field<u8>(b34, 0x0);
        if (attributes) *attributes = attributesValue;
        isSuccess = 1;
    }
    return isSuccess;
}

void nn::applet::copyBlock16Bit(s32 out, s32 in, s32 stride, s32* pixelOffsets)
{
    s32 i = 4;
    do {
        s32 pixelOffset = pixelOffsets[i];
        i--;
        s32 row0 = in + (pixelOffset << 2);
        field<s32>(out, 0x0) = field<s32>(row0, 0x0);
        s32 v2 = out + 16;
        field<s32>(out, 0x4) = field<s32>(row0, stride * 4);
        s32 row2 = row0 + (stride << 3);
        s32 v4 = out + 0x1C;
        field<s32>(out, 0x8) = field<s32>(row0, 0x4);
        s32 v5 = out + 0x14;
        s32 v6 = out + 0x18;
        field<s32>(out, 0xC) = field<s32>(row0, stride * 4 + 0x4);
        out = v4 + 4;
        field<s32>(v2, 0x0) = field<s32>(row2, 0x0);
        field<s32>(v5, 0x0) = field<s32>(row2, stride * 4);
        field<s32>(v6, 0x0) = field<s32>(row2, 0x4);
        field<s32>(v4, 0x0) = field<s32>(row2, stride * 4 + 0x4);
    } while (i > 0);
}

void nn::applet::copyBlock24Bit(s32 out, s32 in, s32 stride, s32* pixelOffsets)
{
    s32 i = 4;
    do {
        s32 pixelOffset = pixelOffsets[i];
        i--;
        s32 row0 = in + (pixelOffset << 2);
        s32 row1 = row0 + (stride << 2);
        field<s32>(out, 0x0) = field<s32>(row0, 0x0);
        field<s32>(out, 0x4) = (u16)field<s32>(row0, 0x4) | field<s32>(row1, 0x0) << 16;
        field<s32>(out, 0x8) = (u32)field<s32>(row1, 0x0) >> 16 | field<s32>(row1, 0x4) << 16;
        field<s32>(out, 0xC) = (u32)field<s32>(row0, 0x4) >> 16 | field<s32>(row0, 0x8) << 16;
        field<s32>(out, 0x10) = (u16)((u32)field<s32>(row0, 0x8) >> 16) | field<s32>(row1, 0x4) & (-0x10000);
        s32 row2 = row0 + (stride << 3);
        field<s32>(out, 0x14) = field<s32>(row1, 0x8);
        s32 row3 = row2 + (stride << 2);
        field<s32>(out, 0x18) = field<s32>(row2, 0x0);
        field<s32>(out, 0x1C) = (u16)field<s32>(row2, 0x4) | field<s32>(row3, 0x0) << 16;
        field<s32>(out, 0x20) = (u32)field<s32>(row3, 0x0) >> 16 | field<s32>(row3, 0x4) << 16;
        s32 v5 = out + 0x28;
        field<s32>(out, 0x24) = (u32)field<s32>(row2, 0x4) >> 16 | field<s32>(row2, 0x8) << 16;
        field<s32>(v5, 0x0) = (u16)((u32)field<s32>(row2, 0x8) >> 16) | field<s32>(row3, 0x4) & (-0x10000);
        out = v5 + 8;
        field<s32>(v5, 0x4) = field<s32>(row3, 0x8);
    } while (i > 0);
}
