#include "Library/Nn/GxLowCommand.hpp"

#include "Item/ItemDirectorGet.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/Command.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/GxlowCommands.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/PrintfFlag.hpp"
#include "Library/Resource/FileLoadEntry.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/ResourceFactory.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"
#include <stdarg.h>

s32 func_0010C324(s32, s32, s32);
extern nn::gxlow::Command* data_003EF680;

void _printf_str(PrintfState* state, const char* text, u32 length)
{
    u32 size = 1;
    if (length != 1) {                                                   // one is a character of %c, which may be 0
        if (state->mFlags & cPrintfFlag_Precision) length = state->mPrecision;
        for (size = 0; size < length && text[size] != '\0';) ++size;
    }
    state->mWidth -= size;
    state->mLetterNum += size;
    _printf_pre_padding(state);
    for (const char* end = text + size; text < end;) state->put(*text++);
    _printf_post_padding(state);
}

void __aeabi_memmove4(void* destination, void* source, u32 size)
{
    u8 v;
L0_0:;
    if (destination < source || size <= (u32)(s32)((u8*)destination + -(s32)source)) goto L2_1;
    goto L3;
L2_1:;
    memcpy(destination, source, size);
    return;
L3:;
    void* p = (u8*)destination + size;
    void* p2 = (u8*)source + size;
    if (((s32)p & 3) != 0) goto L6_1;
L9:;
    if (((s32)p & 3) != 0) goto L6_1;
    goto Lend;
L6_1:;
    size = (s32)size - 1;
    v = field<u8>(p2, -0x1);
    p2 = (u8*)p2 + -0x1;
    field<u8>(p, -0x1) = v;
    p = (u8*)p + -0x1;
    goto L9;
Lend:;
    copyWordsBackward(p, p2, size);
}

// The part of the C library's memmove that copies from the end to the beginning.
void copyWordsBackward(void* destinationEnd, void* sourceEnd, u32 size)
{
    s32 v = (s32)size - 16;
    while ((u32)(v + 16) >= 16) {
        s32 v4 = field<s32>(sourceEnd, -0x10);
        s32 v5 = field<s32>(sourceEnd, -0xC);
        s32 v2 = field<s32>(sourceEnd, -0x8);
        s32 v3 = field<s32>(sourceEnd, -0x4);
        sourceEnd = (u8*)sourceEnd + -0x10;
        v -= 16;
        field<s32>(destinationEnd, -0x10) = v4;
        field<s32>(destinationEnd, -0xC) = v5;
        field<s32>(destinationEnd, -0x8) = v2;
        field<s32>(destinationEnd, -0x4) = v3;
        destinationEnd = (u8*)destinationEnd + -0x10;
    }
    s32 v6 = v << 0x1D;
    s32 v7 = (u32)v >> 3 & 1;
    s32 v8 = v6;
    if (v7 != 0) {
        v6 = field<s32>(sourceEnd, -0x8);
        s32 v9 = field<s32>(sourceEnd, -0x4);
        sourceEnd = (u8*)sourceEnd + -0x8;
        field<s32>(destinationEnd, -0x8) = v6;
        field<s32>(destinationEnd, -0x4) = v9;
        destinationEnd = (u8*)destinationEnd + -0x8;
    }
    if (v8 < 0) {
        v6 = field<s32>(sourceEnd, -0x4);
        sourceEnd = (u8*)sourceEnd + -0x4;
        field<s32>(destinationEnd, -0x4) = v6;
        destinationEnd = (u8*)destinationEnd + -0x4;
    }
    if ((v & 3) == 0) return;
    s32 v11 = v << 0x1F;
    s32 v10 = (u32)v >> 1 & 1;
    s32 v12 = v11;
    if (v10 != 0) {
        v6 = field<u16>(sourceEnd, -0x2);
        sourceEnd = (u8*)sourceEnd + -0x2;
    }
    if (v12 < 0) v11 = field<u8>(sourceEnd, -0x1);
    if (v10 != 0) {
        field<u16>(destinationEnd, -0x2) = v6;
        destinationEnd = (u8*)destinationEnd + -0x2;
    }
    if (v12 < 0) field<u8>(destinationEnd, -0x1) = v11;
}

s32 _printf_n(PrintfState* state, s32 conversion, void** args)
{
    void* args2 = *args;
    u32 flags = state->mFlags;
    s32 letterNum = state->mLetterNum;
    if ((s32)(flags & 0x400) != 0) {
        field<u8>(args2, 0x0) = letterNum;
    } else if ((s32)(flags & 0x100) != 0) {
        field<u16>(args2, 0x0) = letterNum;
    } else if ((s32)(flags & 128) != 0) {
        field<s32>(args2, 0x0) = letterNum;
        field<s32>(args2, 0x4) = letterNum >> 0x1F;
    } else {
        field<s32>(args2, 0x0) = letterNum;
    }
    return 1;
}

void _snputc(s32 letter, PrintBuffer* buffer)
{
    const char* position = buffer->mPosition;
    if (position < buffer->mEnd) {
        buffer->mPosition = &position[1];
        *((char*)position) = letter;
    }
}

void _printf_wstr(PrintfState* state, const char16* text, s32 length)
{
    // The first time only counts how many characters fit, and how many bytes they are.
    char bytes[8];
    MbState shift = { 0, 0 };
    s32 size = 0;
    s32 used = 0;
    bool hasPrecision = (state->mFlags & cPrintfFlag_Precision) != 0;
    for (; (!hasPrecision || size < state->mPrecision) && (used < length || text[used] != 0); ++used) {
        u32 written = wcrtomb(bytes, text[used], &shift);
        if (written == -1) continue;
        if (hasPrecision && size + written > state->mPrecision) break;
        size += written;
    }
    state->mWidth -= size;
    _printf_pre_padding(state);
    shift.mState = shift.mState2 = 0;
    for (s32 i = 0; i < used; ++i) {
        u32 written = wcrtomb(bytes, text[i], &shift);
        if (written == -1) continue;
        for (u32 j = 0; j < written; ++j) state->put(bytes[j]);
    }
    state->mLetterNum += size;
    _printf_post_padding(state);
}

void nn::os::LightSemaphore::initialize(s16 count)
{
    s32 v2;
    s32 v4;
    do {
        s32 v = ldrex((s32)this);
        v2 = strex(count, (s32)this);
    } while (v2 != 0);
    do {
        s32 v3 = ldrexh((s32)&mWaitingNum);
        v4 = strexh((s16)0, (s32)&mWaitingNum);
    } while (v4 != 0);
    mMaxCount = 0x7FFF;
}

void* nn::fnd::ExpHeapInfo::allocUsedBlockFromFreeBlock(nn::fnd::ExpHeapInfo* info, nn::fnd::ExpMemBlock* freeBlock, void* memory, u32 size, s32 direction)
{
    nn::fnd::ExpMemBlock* usedHead;
    nn::fnd::ExpMemBlock* freeHead;
    nn::fnd::ExpMemBlock* next2;
    s32 memoryEnd = (s32)((u8*)memory + size);
    nn::fnd::ExpMemBlock* prev = freeBlock->mPrev;
    s32 regionStart = (s32)((u8*)freeBlock + -((u32)(freeBlock->mAttribute << 0x11) >> 0x19));
    nn::fnd::ExpMemBlock* next = freeBlock->mNext;
    s32 regionEnd = (s32)((u8*)freeBlock + freeBlock->mSize + 0x10);
    s32 usedStart = (s32)((u8*)memory + -0x10);
    if (!prev) {
        info->mFreeHead = next;
    } else {
        prev->mNext = next;
    }
    if (!next) {
        info->mFreeTail = prev;
    } else {
        next->mPrev = prev;
    }
    s32 usedBlock = usedStart;
    if ((u32)(usedStart - regionStart) >= 0x14 && (direction != 0 || info->mUsesMarginOfAlignment)) {
        field<u16>(regionStart, 0x0) = 0x4652;
        field<u16>(regionStart, 0x2) = 0;
        field<s32>(regionStart, 0x4) = usedStart - (regionStart + 16);
        field<s32>(regionStart, 0xC) = 0;
        field<s32>(regionStart, 0x8) = (s32)prev;
        if (!prev) {
            freeHead = info->mFreeHead;
            info->mFreeHead = (nn::fnd::ExpMemBlock*)regionStart;
        } else {
            freeHead = prev->mNext;
            prev->mNext = (nn::fnd::ExpMemBlock*)regionStart;
        }
        field<s32>(regionStart, 0xC) = (s32)freeHead;
        prev = (nn::fnd::ExpMemBlock*)regionStart;
        if (!freeHead) {
            info->mFreeTail = (nn::fnd::ExpMemBlock*)regionStart;
        } else {
            freeHead->mPrev = (nn::fnd::ExpMemBlock*)regionStart;
        }
    } else {
        usedStart = regionStart;
    }
    if ((u32)(regionEnd - memoryEnd) >= 0x14 && (direction != 1 || info->mUsesMarginOfAlignment)) {
        field<u16>(memoryEnd, 0x0) = 0x4652;
        field<u16>(memoryEnd, 0x2) = 0;
        field<s32>(memoryEnd, 0x4) = regionEnd - (memoryEnd + 16);
        field<s32>(memoryEnd, 0x8) = (s32)prev;
        field<s32>(memoryEnd, 0xC) = 0;
        if (prev) {
            next2 = prev->mNext;
            prev->mNext = (nn::fnd::ExpMemBlock*)memoryEnd;
        } else {
            next2 = info->mFreeHead;
            info->mFreeHead = (nn::fnd::ExpMemBlock*)memoryEnd;
        }
        field<s32>(memoryEnd, 0xC) = (s32)next2;
        if (!next2) {
            info->mFreeTail = (nn::fnd::ExpMemBlock*)memoryEnd;
        } else {
            next2->mPrev = (nn::fnd::ExpMemBlock*)memoryEnd;
        }
    } else {
        memoryEnd = regionEnd;
    }
    s32 usedSize = memoryEnd - usedStart;
    if ((field<s32>(info, -0x4) & 1) != 0) {
        s32 v7 = usedStart;
        if ((u32)usedSize > 3) {
            s32 v8 = v7 - 4;
            if (usedSize << 0x1D < 0) {
                field<s32>(v8, 0x4) = 0;
                v8 += 4;
            }
            s32 v9 = (u32)usedSize >> 3;
            if (v9 != 0) {
                do {
                    field<s32>(v8, 0x4) = 0;
                    v9--;
                    field<s32>(v8, 0x8) = 0;
                    v8 += 8;
                } while (v9 != 0);
            }
        }
    }
    field<u16>(usedBlock, 0x0) = 0x5544;
    field<s32>(usedBlock, 0x4) = memoryEnd - (usedBlock + 16);
    field<s32>(usedBlock, 0x8) = 0;
    field<s32>(usedBlock, 0xC) = 0;
    s32 attribute = (u16)((0 | direction << 0xF) & ~0x7F00) | (usedBlock - usedStart & 0x7F) << 8;
    field<u16>(usedBlock, 0x2) = attribute;
    field<u16>(usedBlock, 0x2) = (u16)(attribute & ~0xFF) | (u8)info->mGroupId;
    nn::fnd::ExpMemBlock* usedTail = info->mUsedTail;
    field<s32>(usedBlock, 0x8) = (s32)usedTail;
    if (!usedTail) {
        usedHead = info->mUsedHead;
        info->mUsedHead = (nn::fnd::ExpMemBlock*)usedBlock;
    } else {
        usedHead = usedTail->mNext;
        usedTail->mNext = (nn::fnd::ExpMemBlock*)usedBlock;
    }
    field<s32>(usedBlock, 0xC) = (s32)usedHead;
    if (!usedHead) {
        info->mUsedTail = (nn::fnd::ExpMemBlock*)usedBlock;
    } else {
        usedHead->mPrev = (nn::fnd::ExpMemBlock*)usedBlock;
    }
    return memory;
}

void nn::fnd::DateTime::setDate(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 millisecond)
{
    s32 days = nn::fnd::convertDateToDays(year, month, day);
    s32 dayLow = (s32)((s64)((u64)(u32)days * (u32)0x5265C00));
    s32 hourLow = (s32)((s64)((u64)(u32)hour * (u32)0x36EE80));
    s32 minuteLow = (s32)((s64)((u64)(u32)minute * (u32)0xEA60));
    s32 secondLow = (s32)((s64)((u64)(u32)second * (u32)0x3E8));
    s32 v7 = millisecond + secondLow + minuteLow;
    field<s32>(this, 0x0) = v7 + hourLow + dayLow;
    field<s32>(this, 0x4) = second * 0 + ((s16)(second >> 0x1F) * (s16)0x3E8 + (s32)(((s64)((u64)(u32)second * (u32)0x3E8)) >> 32)) + (millisecond >> 0x1F) + ((u32)(millisecond + secondLow) < (u32)secondLow) + (minute * 0 + ((minute >> 0x1F) * 0xEA60 + (s32)(((s64)((u64)(u32)minute * (u32)0xEA60)) >> 32))) + ((u32)(millisecond + secondLow + minuteLow) < (u32)minuteLow) + (hour * 0 + ((hour >> 0x1F) * 0x36EE80 + (s32)(((s64)((u64)(u32)hour * (u32)0x36EE80)) >> 32))) + ((u32)(v7 + hourLow) < (u32)hourLow) + (days * 0 + ((days >> 0x1F) * 0x5265C00 + (s32)(((s64)((u64)(u32)days * (u32)0x5265C00)) >> 32))) + ((u32)(v7 + hourLow + dayLow) < (u32)dayLow);
}

void nn::gxlow::CTR::requestDma(u32 destination, u32 source, u32 size, bool isCacheFlushed, bool isVramOnly)
{
    nn::gxlow::Command command;
    if (!isVramOnly || destination + (s32)(s32)0xE1000000 < 0x600000) {
        command.mType = 0;
        command.unk1 = 1;
        command.unk2 = 0;
        command.mArgs[1] = destination;
        command.mArgs[0] = source;
        command.unk3 = 1;
        command.mArgs[2] = size;
        command.mArgs[3] = 0;
        command.mArgs[4] = 0;
        command.mArgs[6] = isCacheFlushed;
        command.mArgs[5] = 0;
        ((nn::gxlow::CommandQueue*)&data_0041D208)->push(&command);
    }
}

void nn::gxlow::CommandQueue::initialize(s32 address)
{
    s32 v2;
    mAddress = address;
    do {
        s32 v = ldrex(mAddress);
        if ((u8)v >= 0xF) v = v & ~0xFF | 0;
        v2 = strex(((v & ~0xFF00 | 0 & 0xFF00) & ~0xFF0000 | 0 & 0xFF0000) & 0xFFFFFF | 0, mAddress);
    } while (v2 != 0);
}

void nn::gxlow::CTR::requestMemoryFill(u32 start0, u32 end0, u32 value0, u32 control0, u32 start1, u32 end1, u32 value1, u32 control1)
{
    nn::gxlow::Command command;
    nn::gxlow::Command* command2 = data_003EF680;
    copy<4>(&command, command2);
    copy<4>(&command.mArgs[3], &command2->mArgs[3]);
    command.mArgs[1] = value0;
    command.mType = 2;
    command.mArgs[0] = start0;
    field<u16>(&command, 0x1C) = control0;
    command.mArgs[3] = start1;
    command.mArgs[4] = value1;
    command.mArgs[5] = end1;
    command.mArgs[2] = end0;
    field<u16>(&command, 0x1E) = control1;
    nn::gxlow::InterruptReceiver::getInstance()->mCommandQueue.push(&command);
}

void nn::gxlow::requestCommandList(u32 address, u32 size, bool isCacheFlushed, bool isGasUpdated)
{
    nn::gxlow::Command command;
    s32 result = 0;
    nn::gxlow::Command* command2 = &command;
    if (isCacheFlushed) {
        nn::gxlow::Command* command3 = data_003EF680;
        copy<5>(command2, command3);
        copy<3>(&command2->mArgs[4], &command3->mArgs[4]);
        command.mType = 5;
        command.mArgs[0] = address;
        command.mArgs[1] = size;
        command.unk3 = 0;
        result = nn::gxlow::InterruptReceiver::getInstance()->mCommandQueue.push(&command);
    }
    if ((result >> 0x1F) + 1 != 0) {
        nn::gxlow::Command* command4 = data_003EF680;
        copy<6>(command2, command4);
        copy<2>(&command2->mArgs[5], &command4->mArgs[5]);
        command.mArgs[1] = size;
        command.mType = 1;
        command.mArgs[0] = address;
        command.mArgs[2] = isGasUpdated;
        command.mArgs[6] = 0;
        nn::gxlow::InterruptReceiver::getInstance()->mCommandQueue.push(&command);
    }
}

void nn::gxlow::CTR::requestTextureCopy(u32 source, u32 destination, u32 size, s32 sourceWidth, s32 sourceGap, s32 destinationWidth, s32 destinationGap, u32 flags)
{
    nn::gxlow::Command command;
    nn::gxlow::Command* command2 = data_003EF680;
    copy<4>(&command, command2);
    copy<4>(&command.mArgs[3], &command2->mArgs[3]);
    command.mArgs[0] = source;
    command.mArgs[3] = sourceWidth | sourceGap << 16;
    command.mType = 4;
    command.mArgs[1] = destination;
    command.mArgs[2] = size;
    command.mArgs[4] = destinationWidth | destinationGap << 16;
    command.mArgs[5] = flags;
    nn::gxlow::InterruptReceiver::getInstance()->mCommandQueue.push(&command);
}

enum {
    cResult_NoQueue = 0xD8A02BF8,
    cResult_NoInterrupt = 0x2BEF,
    cResult_InterruptsLost = 0xD8A02A02,
};

static bool tryEnterSection(nn::os::CriticalSection& section)
{
    s32 value;
    do {
        value = ldrex((s32)&section.mLock);
        if (value <= 0) {
            clrex();
            return false;
        }
    } while (strex(-value, (s32)&section.mLock) != 0);
    return true;
}

static void enterSection(nn::os::CriticalSection& section)
{
    if (tls() != section.mOwner) {
        if (tryEnterSection(section)) {
            section.mOwner = tls();
        } else {
            section.enterImplWithoutBarrier();
        }
    }
    section.mLockCount++;
}

static void leaveSection(nn::os::CriticalSection& section)
{
    enum { cArbitrationType_Signal = 0 };

    if (--section.mLockCount != 0) return;
    section.mOwner = 0;
    s32 value;
    do {
        value = -ldrex((s32)&section.mLock);
    } while (strex(value, (s32)&section.mLock) != 0);
    if (value > 1) {                                                        // others wait: wakes one
        s32 unused;
        ::svc<0x22, 0xF>(unused, sAddressArbiter, (s32)&section.mLock, cArbitrationType_Signal, 1);
    }
}

static void checkResult(s32 result)
{
    if (result < 0) nn::err::handleFailedResult(result);
}

// The memory that the system shares holds the first interrupt's place, their number, whether some were lost, and behind twelve bytes
// a ring of 52 interrupts.
static s32 popInterrupt(nn::gxlow::InterruptReceiver* receiver, u8* outInterrupt)
{
    const u8* shared = (const u8*)receiver->mQueueAddress;
    if (shared == NULL) return cResult_NoQueue;
    if (shared[1] == 0) return cResult_NoInterrupt;
    *outInterrupt = shared[12 + shared[0]];

    s32 header;
    do {
        header = ldrex(receiver->mQueueAddress);
        u8 first = ((u8)header + 1u) % 52;
        u8 num = (u8)(header >> 8) - 1;
        header = (header & ~0xFFFF) | num << 8 | first;
    } while (strex(header, receiver->mQueueAddress) != 0);
    return ((const u8*)receiver->mQueueAddress)[2] == 1 ? cResult_InterruptsLost : 0;
}

void nn::gxlow::InterruptReceiver::run()
{
    enum { cWaitState_Waiting = 1, cWaitState_Signaled = 2 };

    for (;;) {
        s32 signaledIndex;
        nn::Handle event;
        event.mValue = mEvent;
        checkResult(nn::svc::WaitSynchronizationN(&signaledIndex, &event, 1, false, -1, -1));
        s32 unused;
        checkResult(::svc<0x19, 0x1>(unused, mEvent));                         // ClearEvent
        if (mIsEnding) return;

        u8 interrupt;
        while (popInterrupt(this, &interrupt) != cResult_NoInterrupt) {
            enterSection(mLock);
            void (*handler)() = (void (*)())mHandlers[interrupt];
            if (handler != NULL) handler();
            u8 waitState = mWaitState;
            mWaitState = cWaitState_Signaled;
            if (waitState == cWaitState_Waiting) mInterruptEvent.signal();
            leaveSection(mLock);
        }
    }
}

void nn::gxlow::CTR::requestDisplayTransfer(u32 source, s32 sourceWidth, s32 sourceHeight, u32 destination, s32 destinationWidth, s32 destinationHeight, u32 flags)
{
    nn::gxlow::Command command;
    nn::gxlow::Command* command2 = data_003EF680;
    copy<5>(&command, command2);
    copy<3>(&command.mArgs[4], &command2->mArgs[4]);
    command.mArgs[0] = source;
    command.mArgs[2] = sourceWidth | sourceHeight << 16;
    command.mType = 3;
    command.mArgs[1] = destination;
    command.mArgs[3] = destinationWidth | destinationHeight << 16;
    command.mArgs[4] = flags;
    nn::gxlow::InterruptReceiver::getInstance()->mCommandQueue.push(&command);
}

s32 nn::gxlow::ipcReadHwRegs(s32* session, u32 address, void* data, u32 size)
{
    s32 v4;
    field<s32>(tls(), 0x84) = address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x80) = 0x40080;
    s32 savedDescriptor = field<s32>(tls(), 0x180);
    s32 savedBuffer = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | size << 0xE | 2;
    field<s32>(tls(), 0x184) = (s32)data;
    s32 result = ::svc<0x32, 0x1>(v4, *session);
    field<s32>(tls(), 0x180) = savedDescriptor;
    field<s32>(tls(), 0x184) = savedBuffer;
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::gxlow::ipcRegisterInterruptRelayQueue(s32* session, s32 event, u32 flags, s32* sharedMemory, s32* threadIndex)
{
    s32 v2;
    field<s32>(tls(), 0x8C) = event;
    field<s32>(tls(), 0x84) = flags;
    field<s32>(tls(), 0x88) = 0;
    field<s32>(tls(), 0x80) = 0x130042;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *threadIndex = field<s32>(tls(), 0x88);
        *sharedMemory = field<s32>(tls(), 0x90);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::gxlow::getAcquireRightFlag()
{
    return data_003E2696;
}

bool sead::ThreadMgr::isMainThread()
{
    void* value = mThreadPtrTLS.getValue();
    return (s32)mMainThread == (s32)value ? 1 : 0;
}

void nn::os::copyThreadParameter(void** source, void** destination)
{
    if (destination) *destination = *source;
}

void nn::os::invokeThreadFunction(void* function, void** parameter)
{
    ((void (*)(s32, s32))function)((s32)*parameter, (s32)parameter);
}

void nn::os::destroyThreadParameter()
{

}

void func_0010AED0()
{

}

static const u8 cPrintfFlags[] = {                                       // from ' ' to '0'
    cPrintfFlag_Space, 0, 0, cPrintfFlag_Alternate, 0, 0, 0, 0, 0, 0, 0, cPrintfFlag_Plus, 0, cPrintfFlag_Left, 0, 0, cPrintfFlag_Zero
};

s32 __printf(PrintfState* state, va_list args)
{
    state->mLetterNum = 0;
    for (;;) {
        s32 character = state->get();
        if (character == '\0') return state->mLetterNum;
        if (character != '%') {
            state->put(character);
            ++state->mLetterNum;
            continue;
        }

        u32 flags = 0;
        for (character = state->get(); character >= ' ' && character <= '0' && cPrintfFlags[character - ' '] != 0; character = state->get()) {
            flags |= cPrintfFlags[character - ' '];
        }
        if (flags & cPrintfFlag_Plus) flags &= ~cPrintfFlag_Space;

        state->mPrecision = 0;
        state->mWidth = 0;
        for (s32 i = 0; i < 2; ++i) {                                    // the width, and behind a point the precision
            s32& number = i == 0 ? state->mWidth : state->mPrecision;
            if (character == '*') {
                number = va_arg(args, s32);
                character = state->get();
                if (i == 1 && number < 0) flags &= ~cPrintfFlag_Precision;
            } else {
                for (; character >= '0' && character <= '9'; character = state->get()) number = number * 10 + character - '0';
            }
            if (i == 1 || character != '.') break;
            character = state->get();
            flags |= cPrintfFlag_Precision;
        }
        if (state->mWidth < 0) {
            state->mWidth = -state->mWidth;
            flags |= cPrintfFlag_Left;
        }
        if (flags & cPrintfFlag_Left) flags &= ~cPrintfFlag_Zero;

        switch (character) {
        case 'l':
            character = state->get();
            if (character == 'l') {
                flags |= cPrintfFlag_LongLong;
                character = state->get();
            } else {
                flags |= cPrintfFlag_Long;
            }
            break;
        case 'h':
            character = state->get();
            if (character == 'h') {
                flags |= cPrintfFlag_Char;
                character = state->get();
            } else {
                flags |= cPrintfFlag_Short;
            }
            break;
        case 'j':
            flags |= cPrintfFlag_LongLong;
            character = state->get();
            break;
        case 'L':
        case 't':
        case 'z':
            character = state->get();
            break;
        }
        if (character == '\0') return state->mLetterNum;
        if (character >= 'A' && character <= 'Z') {
            flags |= cPrintfFlag_UpperCase;
            character += 'a' - 'A';
        }
        state->mFlags = flags;

        switch (_printf_percent(state, character, *(void***)&args)) {               // how many words of the arguments it has used
        case 0:
            state->put(character);
            ++state->mLetterNum;
            break;
        case 1:
            va_arg(args, s32);
            break;
        default:
            va_arg(args, s64);
            break;
        }
    }
}

// The lower half of the result is the quotient, the upper half the remainder.
u64 __rt_udiv10(u32 dividend)
{
    s32 v = dividend - (dividend >> 2);
    s32 v2 = v + ((u32)v >> 4);
    s32 v3 = v2 + ((u32)v2 >> 8);
    s32 quotient = v3 + ((u32)v3 >> 16) >> 3;
    s32 v5 = quotient * 5;
    s32 remainder = (s32)(dividend - (v5 << 1)) - 0xA;
    if ((s32)((s32)(dividend - (v5 << 1)) - 0xA) >= 0) {
        quotient++;
    } else {
        remainder += 0xA;
    }
    return join(quotient, remainder);
}

s32 wcrtomb(const char* text, s32 letter, MbState* state)
{
    u8** locale = __rt_ctype_table();
    u8* ctypeTable = *locale;
    if (ctypeTable[257] == 1) return ((s32 (*)(s32, s32, s32))&ctypeTable[field<s32>(ctypeTable, 0x107) + 263])((s32)text, letter, (s32)state);
    if ((u32)letter > 0xFF || ctypeTable[letter] == 0) return -1;
    *((char*)text) = letter;
    return 1;
}

s32 nn::os::SharedMemoryBlock::attachAndMap(s32 handle, s32 size, bool isReadOnly)
{
    s32 v5;
    mHandle = handle;
    s32 alignedSize = (u32)(size + 0xFFF) >> 0xC << 0xC;
    if (mAddress != 0) return 0x8A01BF9;
    if (alignedSize << 0x14 != 0) return (s32)(s32)0xE0E01BF2;
    u32 mappedAddress = sMemoryBlockAddressSpace.allocate(this, alignedSize, 0x1000);
    if ((s32)mappedAddress == 0) return (s32)(s32)0xD8601837;
    mIsReadOnly = isReadOnly;
    s32 result = ::svc<0x1f, 0xf>(v5, mHandle, mappedAddress, !isReadOnly ? 3 : 1, 0x10000000);
    if ((s32)((u32)result >> 0x1F) == 0) mIsMapped = true;
    return result;
}

s32 nngxGetPhysicalAddr(void* address)
{
    return nn::gxlow::convertToPhysicalAddress((s32)address);
}

u32 nn::gxlow::convertToPhysicalAddress(u32 address)
{
    s32 physicalAddress = 0;
    if (address + (s32)(s32)0xEC000000 < 0x8000000) {
        physicalAddress = (s32)address + 0xC000000;
    } else if (address + (s32)(s32)0xE1000000 < 0x600000 || (s32)(address + (s32)(s32)0xF0000000) == 0xF600000) {
        physicalAddress = address + (s32)(s32)0xF9000000;
    }
    return physicalAddress;
}

sead::ResourceFactory* sead::ResourceMgr::findFactory(const sead::SafeString& extension)
{
    sead::ListNode* next = mFactories.mStartEnd.mNext;
    while ((s32)next != (s32)&mFactories) {
        if (((sead::SafeString*)(field<s32>(next, 0x8) + 32))->isEqual(extension)) return (sead::ResourceFactory*)field<s32>(next, 0x8);
        next = next->mNext;
    }
    return mDefaultFactory;
}

bool sead::Path::getExt(sead::BufferedSafeString* extension, const sead::SafeString& path)
{
    s32 b30[4];
    extension->trim(0);
    s32 dotIndex = sead::rfindIndex(path, ".");
    if (dotIndex >= 0) {
        const char* stringTop = path.cstr();
        s32 v3 = sead::SafeString::calcLength(stringTop);
        s32 v4 = dotIndex;
        s32 v5 = 0;
        if (v4 >= v5) {
            v4 = v3;
            v5 = dotIndex;
            if (v4 >= v5) stringTop = path.mStringTop;
        }
        bool v6 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(v4 < v5 ? (const char*)data_003F3620 : &stringTop[dotIndex]))->include(0x2F);
        s32 hasSlash = v6 ? 1 : 0;
        if (hasSlash == 0) {
            const char* stringTop2 = (const char*)path.calcLength();
            const char* p = (const char*)(dotIndex + 1);
            s32 v8 = 0;
            if ((s32)p >= v8) {
                p = stringTop2;
                v8 = dotIndex + 1;
                if ((s32)p >= v8) stringTop2 = path.mStringTop;
            }
            u8* p2 = (s32)p < v8 ? data_003F3620 : (u8*)&stringTop2[dotIndex + 1];
            if ((u32)(s32)extension != (u32)(s32)b30) {
                *((char*)extension->mStringTop) = 0;
                copyStringAt(extension, 0, sead::SafeString((const char*)p2), -1);
            }
            return true;
        }
    }
    return false;
}

struct RoundedPower {
    ExtendedFloat mNumber; // 0
    s32 mRounding;         // C  1 rounded up, -1 rounded down
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern ExtendedFloat _btod_ediv(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_0010B7C8");
VALUE_IN_REGS extern ExtendedFloat _btod_emul(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_00289388");

// 10 to the power of 1, 2, 4, 8 and 16, which are exact.
static const ExtendedFloat cSmallPowers[] = {
    { 0x4002, 0xA0000000, 0x00000000 },
    { 0x4005, 0xC8000000, 0x00000000 },
    { 0x400C, 0x9C400000, 0x00000000 },
    { 0x4019, 0xBEBC2000, 0x00000000 },
    { 0x4034, 0x8E1BC9BF, 0x04000000 },
};

// 10 to the power of 55, 110, 220 and 440.
static const RoundedPower cLargePowers[] = {
    { { 0x40B5, 0xD0CF4B50, 0xCFE20766 }, 1 },
    { { 0x416C, 0xAA51823E, 0x34A7EEDF }, 1 },
    { { 0x42D9, 0xE2A0B5DC, 0x971F303A }, -1 },
    { { 0x45B4, 0xC8A025FD, 0x4FC1A3E9 }, -1 },
};

ExtendedFloat _btod_etento(s32 exponent, s32 rounding)
{
    // The exponent is a multiple of 55 and a rest between -27 and 27.
    ExtendedFloat small = { 0x3FFF, 0x80000000, 0x00000000 };
    ExtendedFloat large = { 0x3FFF, 0x80000000, 0x00000000 };
    s32 multiple = (exponent + 128 * 55 + 27) / 55 - 128;
    s32 rest = (exponent + 128 * 55 + 27) % 55 - 27;
    bool isDivided = rest < 0;
    if (isDivided) rest = -rest;

    for (s32 i = 0; rest != 0; rest >>= 1, ++i) {
        if (rest & 1) small = _btod_emul(small, cSmallPowers[i], rounding);
    }
    for (s32 i = 0; multiple != 0; multiple >>= 1, ++i) {
        if ((multiple & 1) == 0) continue;
        ExtendedFloat power = cLargePowers[i].mNumber;
        if (cLargePowers[i].mRounding == -rounding) power.mLow += rounding;  // it was rounded the other way
        large = _btod_emul(large, power, rounding);
    }
    return isDivided ? _btod_ediv(large, small, rounding) : _btod_emul(large, small, rounding);
}

void _printf_fp_infnan(PrintfState* state, s32 conversion, s32 floatClass, s32 sign)
{
    const s32 notANumber = 7;
    const char* text;
    if (floatClass >= notANumber) {
        text = state->mFlags & cPrintfFlag_UpperCase ? "NAN" : "nan";
    } else {
        text = state->mFlags & cPrintfFlag_UpperCase ? "INF" : "inf";
    }
    state->mFlags &= ~cPrintfFlag_Zero;
    state->mWidth -= 3;
    if (sign != '\0') --state->mWidth;
    _printf_pre_padding(state);
    if (sign != '\0') {
        state->put(sign);
        ++state->mLetterNum;
    }
    state->mLetterNum += 3;
    for (s32 i = 0; i < 3; ++i) state->put(text[i]);
    _printf_post_padding(state);
}

s32 _btod_d2e(s32 high, s32 low)
{
    s32 v = (u32)high >> 0x1F & 1;
    s32 v2 = high << 1;
    if (v2 == 0) {
        v = (v != 0);
        v2 = low ^ 0;
    }
    s32 v3 = (u32)(high << 1) >> 0x14;
    if (v2 != 0) v3 += 0x7800;
    s32 v4 = high * 0x800 | (u32)low >> 0x15;
    s32 v5 = (u32)v3 >> 1 | (v != 0) << 0x1F;
    if (v2 != 0) v4 |= (s32)0x80000000;
    s32 v6 = high << 1 >> 0x15;
    if (v6 == 0) return _d2e_norm_op1(v5, v4, low << 0xB);
    if (v6 == -1) v5 |= 0x40000000;
    return v5;
}

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern ExtendedFloat _btod_ediv(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_0010B7C8");

// Brings a result to 64 digits. Of the digits behind them, lost holds the first 32 (the lowest is also set if any digit
// after those is). rounding: 0 to the nearest, -1 down, all others up.
static ExtendedFloat round(u32 sign, s32 exponent, u64 mantissa, u32 lost, s32 rounding)
{
    if (exponent < 0) {                                                  // too small: the digits move down until the exponent is 0
        s32 shift = -exponent;
        bool isInexact = lost != 0;
        if (shift > 64) {
            isInexact = isInexact || mantissa != 0;
            lost = 0;
        } else if (shift == 64) {
            isInexact = isInexact || (u32)mantissa != 0;
            lost = mantissa >> 32;
        } else {
            isInexact = isInexact || (shift > 32 && (u32)mantissa << (64 - shift) != 0);
            lost = shift > 32 ? mantissa >> (shift - 32) : (u32)mantissa << (32 - shift);
        }
        mantissa = shift < 64 ? mantissa >> shift : 0;
        lost |= isInexact;
        exponent = 0;
    }

    bool isRoundedUp = rounding != -1;
    if (rounding == 0) isRoundedUp = lost > 0x80000000 || (lost == 0x80000000 && (mantissa & 1) != 0);
    if (lost != 0 && isRoundedUp) {
        ++mantissa;
        if (mantissa == 0) {
            mantissa = 0x8000000000000000;
            ++exponent;
        }
    }
    ExtendedFloat result = { exponent | sign, (u32)(mantissa >> 32), (u32)mantissa };
    return result;
}

static bool isNormal(const ExtendedFloat& number)
{
    return (number.mHigh & 0x80000000) != 0 && (number.mExponent & 0x40000000) == 0;
}

VALUE_IN_REGS ExtendedFloat _btod_ediv(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding)
{
    if (!isNormal(a) || !isNormal(b)) return a;

    u64 divisor = (u64)b.mHigh << 32 | b.mLow;
    u64 rest = (u64)a.mHigh << 32 | a.mLow;
    s32 exponent = (a.mExponent & 0xFFFFFF) - (b.mExponent & 0xFFFFFF) + 0x3FFE;
    bool isDigit = rest >= divisor;                                      // the digit in front of the others
    if (isDigit) {
        rest -= divisor;
        ++exponent;
    }

    // Digit by digit: the 64 of the result and one more, which decides about the rounding.
    u64 mantissa = isDigit;
    for (s32 i = isDigit ? 1 : 0; i < 64; ++i) {
        bool carry = (rest >> 63) != 0;
        rest <<= 1;
        isDigit = carry || rest >= divisor;
        if (isDigit) rest -= divisor;
        mantissa = mantissa << 1 | isDigit;
    }
    bool isHalf = (rest >> 63) != 0 || rest << 1 >= divisor;
    bool isExact = rest == 0 || (isHalf && rest << 1 == divisor);
    u32 lost = (isHalf ? 0x80000000 : 0) | !isExact;
    return round((a.mExponent ^ b.mExponent) & 0x80000000, exponent, mantissa, lost, rounding);
}

void al::FileLoadEntry::setPath(const sead::SafeString& path)
{
    mName.copy(path);
}

s32 nn::gxlow::ipcTriggerCmdReqQueue(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xC0000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 __ARM_fpclassify(s32 low, s32 high)
{
    s32 floatClass = low | high * 0x1000;
    if (floatClass != 0) floatClass = 4;
    if ((s32)((u32)(high << 1) >> 0x15) != 0) floatClass |= 1;
    if (0x7FF == (s32)((u32)(high << 1) >> 0x15)) floatClass |= 2;
    if (floatClass == 1) floatClass = 5;
    return floatClass;
}

bool nn::os::BlockingQueue::tryDequeue(s32* out)
{
    s32 scopedLock[1];
    new (scopedLock) nn::os::ScopedLock(&mLock);
    if (mUsedNum <= 0) {
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
        return false;
    }
    *out = mBuffer[mFirst];
    mFirst = (u32)(mFirst + 1) % (u32)mCapacity;
    mUsedNum--;
    if (mWaitingEnqueueNum > 0) mNotFullSemaphore.release(1);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
    return true;
}

s32 nn::os::BlockingQueue::dequeue()
{
    s32 scopedLock[1];
    s32 v2;
    s32 v13;
    do {
        s32 v = ldrex((s32)&mWaitingDequeueNum);
        v2 = strex(v + 1, (s32)&mWaitingDequeueNum);
    } while (v2 != 0);
    for (;;) {
        new (scopedLock) nn::os::ScopedLock(&mLock);
        if (mUsedNum > 0) break;
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
        mNotEmptySemaphore.acquire();
    }
    s32 buffer = mBuffer[mFirst];
    mFirst = (u32)(mFirst + 1) % (u32)mCapacity;
    mUsedNum--;
    if (mWaitingEnqueueNum > 0) mNotFullSemaphore.release(1);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)scopedLock))->~ScopedLock();
    do {
        s32 v12 = ldrex((s32)&mWaitingDequeueNum);
        v13 = strex(v12 - 1, (s32)&mWaitingDequeueNum);
    } while (v13 != 0);
    return buffer;
}

s32 sead::rfindIndex(const sead::SafeString& string, const sead::SafeString& token)
{
    s32 foundIndex;
    s32 isEqual;
    s32 stringLength = string.calcLength();
    s32 v2 = token.calcLength();
    s32 v3 = stringLength - v2;
    if (v3 < 0) {
        foundIndex = -1;
    } else {
        do {
            if (((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&string.mStringTop[v3]))->isEqual(token, v2)) {
                isEqual = 1;
            } else {
                isEqual = 0;
            }
            if (isEqual != 0) break;
            v3--;
        } while (v3 >= 0);
        foundIndex = v3;
    }
    return foundIndex;
}

void __aeabi_idiv0()
{
    __rt_div0();
}

// Shifts the mantissa of a denormal number until its top bit is set.
s32 _d2e_norm_op1(s32 exponent, s32 high, s32 low)
{
    s32 shift;
    if ((high & (s32)0x80000000) == 0) return exponent;
    s32 mantissa = high & 0x7FFFFFFF;
    if (mantissa == 0) return func_0010C324(exponent, mantissa, low);
    if ((s32)((u32)mantissa >> 16) == 0) {
        mantissa <<= 16;
        shift = 16;
    } else {
        shift = 0;
    }
    if ((s32)((u32)mantissa >> 0x18) == 0) {
        mantissa <<= 8;
        shift += 8;
    }
    if ((s32)((u32)mantissa >> 0x1C) == 0) {
        mantissa <<= 4;
        shift += 4;
    }
    if ((s32)((u32)mantissa >> 0x1E) == 0) {
        mantissa <<= 2;
        shift += 2;
    }
    s32 v3 = (u32)mantissa >> 0x1E & 1;
    s32 topBit = (u32)mantissa >> 0x1F;
    if (topBit == 0) shift++;
    if (topBit == 0) {
    }
    return exponent - shift + 1;
}
