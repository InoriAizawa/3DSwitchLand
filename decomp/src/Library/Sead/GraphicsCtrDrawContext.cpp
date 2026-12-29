#include "Library/Sead/GraphicsCtrDrawContext.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/CommandListCacheBuffer.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/Gxlow.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_00400058[];

void nn::os::CriticalSection::enterImplWithoutBarrier()
{
    s32 v3;
    s32 v2;
    s32 v5;
    s32 v;
    for (;;) {
        if (mLock > 0) {
            for (;;) {
                v = ldrex((s32)this);
                if (v <= 0) break;
                v3 = strex(-v, (s32)this);
                if (v3 != 0) continue;
                v2 = 1;
            L10:;
                if (v2 != 0) goto L11_1;
                goto L14;
            }
            clrex();
            v2 = 0;
            goto L10;
        }
    L14:;
        s32 v4 = ::svc<0x22, 0x3f>(v5, sAddressArbiter, (s32)this, 2, 0, (s32)this, 1);
    }
L11_1:;
    mOwner = tls();
}

s32 nn::dbg::Break(s32 reason)
{
    return nn::svc::Break(reason);
}

s64 nn::svc::Break(s32 reason)
{
    s32 v2;
    s32 v = ::svc<0x3c, 0x1>(v2, reason);
    return join(v, v2);
}

al::CommandListCacheBuffer::CommandListCacheBuffer()
{
    mMemory = NULL;
    mSize = 0;
    mVideoMemory = NULL;
}

void sead::GraphicsCtr::unlockDrawContext()
{
    sThreadMgr->mThreadPtrTLS.getValue();
    s32 lockCount = mLockCount - 1;
    mLockCount = lockCount;
    if (lockCount != 0) return;
    mOwnerThread = 0;
    unlockImpl_();
    mCriticalSection.unlock();
}

void nngxGetCmdlistParameteri(s32 name, s32* value)
{
    s32 result;
    s32 runRequestNum;
    s32 runRequestNum2;
    nngx::CommandRequest* requests;
    nngx::CommandList* commandList = sBoundCommandList;
    switch (name - 0x200) {
    case 0:
        result = commandList->mRunMode;
        goto L52;
    case 1:
        if (sRunningCommandList == commandList && sIsCommandListBusy) {
            result = 1;
            goto L52;
        }
        break;
    case 2:
        result = (s32)((u8*)sCommandPointer + -(s32)commandList->mBuffer);
        commandList->mUsedBufferSize = result;
        goto L52;
    case 3:
        result = commandList->mRequestNum;
        goto L52;
    case 4:
        result = commandList->mBufferSize;
        goto L52;
    case 5:
        result = commandList->mMaxRequestNum;
        goto L52;
    case 6:
        result = (s32)commandList->mBuffer;
        goto L52;
    case 7:
        if (commandList) {
            result = commandList->mId;
            goto L52;
        }
        break;
    case 8:
        result = (s32)sCommandPointer;
        goto L52;
    case 9:
        result = commandList->mRunBufferSize;
        goto L52;
    case 10:
        result = commandList->mRunRequestNum;
        goto L52;
    case 11:
        result = (s32)commandList->mRequests;
        goto L52;
    case 12:
        runRequestNum = commandList->mRunRequestNum;
        if (commandList->mRequestNum <= runRequestNum) return;
        switch (commandList->mRequests[runRequestNum].mType) {
        case cCommandRequestType_Dma:
            result = 0x310;
            goto L52;
        case cCommandRequestType_Draw:
            result = 0x311;
            goto L52;
        case cCommandRequestType_MemoryFill:
            result = 0x312;
            goto L52;
        case cCommandRequestType_DisplayTransfer:
            result = 0x313;
            goto L52;
        case cCommandRequestType_TextureCopy:
            *value = 0x314;
            return;
        default:
            return;
        }
        break;
    case 13:
        runRequestNum2 = commandList->mRunRequestNum;
        if (commandList->mRequestNum <= runRequestNum2) return;
        requests = commandList->mRequests;
        if (requests[runRequestNum2].mType != cCommandRequestType_Draw) return;
        *value = requests[runRequestNum2].mArgs[0];
        value[1] = commandList->mRequests[commandList->mRunRequestNum].mArgs[1];
        return;
    case 14:
        nn::gxlow::readHwRegs((s32)data_00400058, value, 4);
        return;
    default:
        return;
    }
    result = 0;
L52:;
    *value = result;
    return;
}

void sead::GraphicsCtr::lockDrawContext()
{
    s32 newLockCount;
    void* thread = sThreadMgr->mThreadPtrTLS.getValue();
    if ((u32)mOwnerThread == (u32)(s32)thread) {
        s32 lockCount = mLockCount;
        if (lockCount > 0) {
            newLockCount = lockCount + 1;
            goto L16;
        }
    }
    mCriticalSection.lock();
    lockImpl_();
    newLockCount = 1;
    mOwnerThread = (s32)thread;
L16:;
    mLockCount = newLockCount;
}
