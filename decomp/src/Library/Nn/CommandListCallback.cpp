#include "Library/Nn/CommandListCallback.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/ExceptionGlobals.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/S_003E25B4.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Library/Sead/ThreadMgrDisposer.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003DAC6C[];
extern S_003E25B4* data_003E25B4;

sead::ThreadMgr* sead::ThreadMgr::createInstance(sead::Heap* heap)
{
    sead::ThreadMgr* threadMgr;
    sead::ThreadMgr* sThreadMgr2 = sThreadMgr;
    if (sThreadMgr2) {
        threadMgr = sThreadMgr2;
    } else {
        void* memory = allocFromHeap(0x28, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)memory + 0x4);
        if (iDisposer) {
            new (iDisposer) sead::IDisposer();
            field<s32>(iDisposer, 0x0) = (s32)data_003DAC6C;
        }
        sThreadMgrDisposer = iDisposer;
        if (memory) {
            new (memory) sead::ThreadMgr();
            threadMgr = (sead::ThreadMgr*)memory;
        } else {
            threadMgr = NULL;
        }
        sThreadMgr = threadMgr;
    }
    return threadMgr;
}

// -1 calls back after every request, any other number only after that one.
void nngxEnableCmdlistCallback(s32 id)
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    if (sBoundCommandList2) {
        if (id != -1) {
            field<u8>(sBoundCommandList2->mRequests, id * 28 - 0x1B) = 1;
            return;
        }
        sBoundCommandList2->mIsCallbackEnabled = true;
    }
}

void nngxSetCmdlistCallback(void* callback)
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    if (sBoundCommandList2) sBoundCommandList2->mCallback = callback;
}

void nngxSetCmdlistParameteri(s32 name, s32 value)
{
    nngx::CommandList* sBoundCommandList2 = sBoundCommandList;
    if (sBoundCommandList2) {
        if (name == 0x200) {
            sBoundCommandList2->mRunMode = value;
            return;
        }
        if (name - 0x200 == 0xF) sBoundCommandList2->mFlushesOnDraw = value == 0 ? value : 1;
    }
}

void nngxSetDisplayMode(s32 mode)
{
    if (sDisplayMode != mode) {
        if (mode != 0x700) {
            if (mode - 0x700 == 1) {
                sDisplayHeights[0] = 0x320;
                goto LF;
            }
            if (mode - 0x701 != 1) return;
        }
        sDisplayHeights[0] = 0x190;
    LF:;
        sDisplayMode = mode;
    }
}

void initializeMainThread()
{
    nn::os::clearTlsSlots();
    initializeExceptionGlobals();
    initializeFpu();
}

void initializeFpu()
{
    set_fpscr(0x3000000);
}

s32 nn::os::freeAutoStack(void* stack)
{
    S_003E25B4* s_003E25B4 = data_003E25B4;
    return vcall<s32>(s_003E25B4, 0x4, (s32)stack, 0);
}

void terminateProgram(s32 a0)
{
    callTerminateHandler();
}

void callTerminateHandler()
{
    ExceptionGlobals* exceptionGlobals = __cxa_get_globals();
    void* callHook = exceptionGlobals->mCallHook;
    if (!callHook) {
        ((void (*)())exceptionGlobals->mTerminateHandler)();
        abort();
        return;
    }
    exceptionGlobals->mCallHook = NULL;
    ((void (*)(s32))callHook)((s32)exceptionGlobals);
}

bool al::isValidByaml(u8* data)
{
    bool isValid;
    if (field<u16>(data, 0x0) - 0x4200 == 0x59 && field<u16>(data, 0x2) == 1) {
        s32 keyTableOffset = field<s32>(data, 0x4);
        s32 keyTableEnd = keyTableOffset;
        if (keyTableOffset != 0) {
            isValid = isValidByamlStringTable((u32*)&data[keyTableOffset]);
            if (!isValid) return isValid;
            keyTableEnd = field<s32>(data, keyTableOffset + ((u32)field<s32>(data, keyTableOffset) >> 8) * 4 + 0x4);
        }
        s32 stringTableOffset = field<s32>(data, 0x8);
        s32 stringTableEnd = stringTableOffset;
        if (stringTableOffset != 0) {
            isValid = isValidByamlStringTable((u32*)&data[stringTableOffset]);
            if (!isValid) return isValid;
            stringTableEnd = field<s32>(data, stringTableOffset + ((u32)field<s32>(data, stringTableOffset) >> 8) * 4 + 0x4);
        }
        s32 rootOffset = field<s32>(data, 0xC);
        if (rootOffset == 0) {
            if (keyTableOffset != 0 || stringTableOffset != 0) goto L31;
        } else if ((keyTableOffset != 0 && ((stringTableOffset != 0 && (u32)keyTableEnd > (u32)stringTableOffset) || (u32)keyTableEnd > (u32)rootOffset)) || (stringTableOffset != 0 && rootOffset != 0 && (u32)stringTableEnd > (u32)rootOffset)) {
            goto L31;
        }
        return true;
    }
L31:;
    isValid = false;
    return isValid;
}
