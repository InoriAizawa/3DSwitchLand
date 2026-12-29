#include "Library/Resource/Resource.hpp"

#include "Enemy/EnemyStateBlowDownParts.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflManager.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CfgCommands.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/FsRegisterArchive.hpp"
#include "Library/Nn/Gxlow.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Library/Nn/ServerFile.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nn/Ubl.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Resource/ArchiveLoad.hpp"
#include "Library/Resource/S_003F9428.hpp"
#include "Library/Sead/ArchiveFileDevice.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/NarcArchiveRes.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "System/Application.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003A2784;
extern u8 data_003B0040[];

void al::Resource::setGraphicsInfo(const al::ByamlIter& iter)
{
    mGraphicsInfoIter = new al::ByamlIter(iter);
}

al::Resource::Resource(const sead::SafeString& path)
    : mPath(path)
{
    mArchive = NULL;
    mDevice = NULL;
    mHeap = sead::Heap::getCurrent();
    mGraphicsFile = NULL;
    mMemoryArea = 0x10000;
    mGraphicsInfoIter = NULL;
    mArchive = (sead::NarcArchiveRes*)al::loadArchive(path);
    mDevice = new sead::ArchiveFileDevice(mArchive);
}

void nn::fs::setSession(s32 session)
{
    s32 sessionCopy;
    sFsSession = session;
    sessionCopy = session;
    nn::fs::ipcInitialize(&sessionCopy);
    sIsLatencyEmulationEnabled = false;
}

enum { cResult_OutOfMemory = 0xD8604659 };

// One byte, whatever it holds.
struct EmptyPath
{
    EmptyPath() : mData(this), mSize(1) {}

    const void* mData;
    u32 mSize;
};

static nn::fs::RomFsArchive* makeRomFsArchive()
{
    nn::fs::RomFsArchive* memory = nn::fs::RomFsArchive::allocate();
    if (memory == NULL) return NULL;
    __aeabi_memclr(memory, sizeof(nn::fs::RomFsArchive));
    return new (memory) nn::fs::RomFsArchive();
}

static nn::fs::ServerFile* makeServerFile(s32 handle)
{
    nn::fs::ServerFile* file = new (sServerFileHeap.alloc()) nn::fs::ServerFile;
    if (file != NULL) {
        file->mHandle = handle;
    } else {
        s32 unused;
        ::svc<0x23, 0x1>(unused, handle);                                      // CloseHandle
    }
    return file;
}

// Opens the game's own files.
static s32 initializeFromRom(nn::fs::RomFsArchive* archive, s32 maxFile, s32 maxDirectory, void* buffer, u32 bufferSize, bool usesCache)
{
    enum { cArchive_Rom = 3 };
    enum { cPath_Empty = 1, cPath_Binary = 2 };
    enum { cOpenMode_Read = 1 };

    EmptyPath archivePath;
    const s32 filePath[3] = { 0, 0, 0 };
    s32 session = sFsSession;
    s32 handle = 0;
    s32 result = nn::fs::ipcOpenFileDirectly(&session, &handle, 0, cArchive_Rom, cPath_Empty, (void*)archivePath.mData, archivePath.mSize, cPath_Binary, (void*)filePath, sizeof(filePath), cOpenMode_Read, 0);
    if (result < 0) return result;

    nn::fs::ServerFile* file = makeServerFile(handle);
    if (file == NULL) return cResult_OutOfMemory;
    result = archive->initialize(file, maxFile, maxDirectory, buffer, bufferSize, usesCache);
    if (result < 0) {
        file->destroy();
        return result;
    }
    return 0;
}

s32 nn::fs::openRomArchive(nn::fs::RomFsArchive** outArchive, s32 maxFile, s32 maxDirectory, void* buffer, u32 bufferSize, bool usesCache)
{
    nn::fs::RomFsArchive* archive = makeRomFsArchive();
    if (archive == NULL) return cResult_OutOfMemory;
    s32 result = initializeFromRom(archive, maxFile, maxDirectory, buffer, bufferSize, usesCache);
    if (result < 0) {
        archive->destroy();
        return result;
    }
    *outArchive = archive;
    return 0;
}

void nn::fs::setFileServer(s32* session)
{
    sFileServer = (s32)session;
}

void constructFlag14(u8* object)
{
    *object = 0;
}

void constructWord70(s32* object)
{
    *object = 0;
}

void constructNothing()
{

}

s32 nn::cfg::ipcGetConfigInfoBlk2(void* data, u32 size, u32 blockId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x88) = blockId;
    field<s32>(tls(), 0x90) = (s32)data;
    field<s32>(tls(), 0x8C) = 0xC | size << 4;
    field<s32>(tls(), 0x80) = 0x10082;
    s32 result = ::svc<0x32, 0x1>(v2, sCfgSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

void nn::dsp::wakeUpIfPending()
{
    s32 result;
    if (sIsDspWakeUpPending) {
        sIsDspWakeUpPending = false;
        if (sIsDspSleeping) {
            void* sDspComponent2 = sDspComponent;
            s32 sDspComponentData2 = sDspComponentData;
            s32 sDspComponentSize2 = sDspComponentSize;
            u16 sDspProgramMask2 = sDspProgramMask;
            u16 sDspDataMask2 = sDspDataMask;
            if (!sDspComponent2 || sIsDspComponentLoaded) {
                result = (s32)(s32)0xC8A0A7FC;
            } else {
                result = nn::dsp::ipcLoadComponent((s32*)sDspComponent2, sDspComponentData2, sDspComponentSize2, sDspProgramMask2, sDspDataMask2, &sIsDspComponentLoaded);
            }
            if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
            for (s32 i = 0; i < 8; i++) {
                s32 sDspWakeUpCallbacks2 = sDspWakeUpCallbacks[i];
                if (sDspWakeUpCallbacks2 != 0) ((void (*)())sDspWakeUpCallbacks2)();
            }
            sIsDspSleeping = false;
        }
    }
}

s32 nn::srv::ipcGetServiceHandle(s32* service, const char* name, s32 nameLength, u32 flags)
{
    s32 v4;
    field<s32>(tls(), 0x80) = 0x50100;
    memcpy((void*)(tls() + 0x84), (void*)name, 8);
    field<s32>(tls(), 0x90) = flags;
    field<s32>(tls(), 0x8C) = nameLength;
    s32 result = ::svc<0x32, 0x1>(v4, sSrvSession);
    if ((result & (s32)0x80000000) >= 0) {
        *service = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::gxlow::acquireRight()
{
    if (!nn::gxlow::isInitialized()) return 0x202BF8;
    s32 process = data_003A2784;
    return nn::gxlow::ipcAcquireRight(nn::gxlow::getSession(), process, 0);
}

s32 nn::gxlow::restoreVramSystemArea()
{
    if (!nn::gxlow::isInitialized()) return 0x202BF8;
    return nn::gxlow::ipcRestoreVramSystemArea(nn::gxlow::getSession());
}

bool nn::applet::isShutdownNotified()
{
    return sIsShutdownNotified;
}

void nn::applet::clearShutdownNotified()
{
    sIsShutdownNotified = false;
}

bool nn::applet::isPowerButtonNotified()
{
    return sIsPowerButtonNotified;
}

void nn::applet::handleSleepAccepted()
{
    s32 lock[1];
    s32 lockState;
    s32 storeResult;
    sSleepReplyState = 4;
    if (sSleepAcceptedCallback && !nn::applet::isExpectedToCloseApplication() && !nn::applet::isOrderedToClose()) ((void (*)(s32))sSleepAcceptedCallback)((s32)sSleepAcceptedCallbackArg);
    field<s32>(lock, 0x0) = (s32)&sSleepHandlerLock;
    if (tls() != sSleepHandlerLock.mOwner) {
        s32 isAcquired = 0;
        for (;;) {
            lockState = ldrex((s32)&sSleepHandlerLock);
            if (lockState <= 0) break;
            storeResult = strex(-lockState, (s32)&sSleepHandlerLock);
            if (storeResult != 0) continue;
            isAcquired = 1;
        L20:;
            if (isAcquired != 0) {
                sSleepHandlerLock.mOwner = tls();
                goto L26;
            }
            sSleepHandlerLock.enterImplWithoutBarrier();
            goto L26;
        }
        clrex();
        goto L20;
    }
L26:;
    data_003F9428 = (S_003F9428*)((u8*)data_003F9428 + 0x1);
    nn::applet::SleepHandler* sFirstSleepHandler2 = sFirstSleepHandler;
    while (sFirstSleepHandler2) {
        s32 callback = sFirstSleepHandler2->mCallback;
        if (callback != 0) ((void (*)(s32))callback)(sFirstSleepHandler2->mCallbackArg);
        sFirstSleepHandler2 = sFirstSleepHandler2->mNext;
    }
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    nn::applet::replySleepNotificationComplete();
}

void nn::applet::clearPowerButtonNotified()
{
    sIsPowerButtonNotified = false;
}

void nn::applet::clearSleepNotificationState()
{
    sSleepNotificationState = 0;
}

void nn::applet::clearHomeButtonState()
{
    sHomeButtonState = 0;
}

s32 nn::applet::ipcNotifyToWait(s32 appletId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = (s32)&sEnemyStateBlowDownParamDefault;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcCancelLibraryApplet(bool isApplicationEnd)
{
    s32 v2;
    field<s32>(tls(), 0x80) = (s32)data_003B0040;
    field<u8>(tls(), 0x84) = isApplicationEnd;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::glanceParameter(s32* senderId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle)
{
    s32 receivedHandle;
    s32 unusedReadSize[1];
    s32 unusedParameter[1];
    s32 unusedCommand[1];
    s32 unusedSenderId[1];
    s32 v6;
    s32 v7;
    s32 v11;
    s32* commandOutput = command;
    void* buffer = parameter;
    u32 bufferSize = parameterSize;
    nn::applet::lockAndOpenSession();
    if (!commandOutput) commandOutput = (s32*)unusedCommand;
    if (!buffer || (s32)bufferSize == 0) {
        buffer = unusedParameter;
        bufferSize = 0;
    }
    receivedHandle = 0;
    s32 result = nn::applet::ipcGlanceParameter(!senderId ? (s32*)unusedSenderId : senderId, sAppletId, commandOutput, buffer, bufferSize, !readSize ? (u32*)unusedReadSize : readSize, !handle ? &receivedHandle : handle);
    s32 receivedHandle2 = receivedHandle;
    if (receivedHandle2 != 0) v6 = ::svc<0x23, 0x1>(v7, receivedHandle2);
    nn::applet::closeSession();
    s32 releaseResult = ::svc<0x14, 0x1>(v11, sAptMutex);
    if ((s32)((u32)releaseResult >> 0x1F) != 0) nn::err::handleFailedResult(releaseResult);
    return result;
}

void nn::cam::setApplicationActive(bool isActive)
{
    if (!isActive) {
        nn::cam::suspend();
        return;
    }
    if (!sIsCameraInitialized || nn::cam::ipcActivate(sSuspendedCameras) != (s32)(s32)0xC9405001) return;
    nn::cam::ipcSetSleepCamera(sSuspendedCameras);
}
