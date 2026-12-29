#pragma once

#include "Library/Nn/MessageBoxMessages.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Sead/CalendarTime.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

class ExtendedFloat;
class MbState;
class PrintBuffer;
class PrintfState;
struct S_0010A42C;
struct S_0010A42C_0;
struct S_0010A470_0;
struct S_0010A7F4;
struct S_0010AE28;
struct S_0010AE28_;
struct S_0010AEB0;
struct S_0010AEB0_;
struct S_0010B2F8;
struct S_0010B2F8_20;
struct S_0010B2F8__14;
struct S_0010B2F8__38;
struct S_0010B39C_4;
struct S_0010B954_;
struct S_0010B954_0;
namespace nn { namespace os { class BlockingQueue; } }
namespace nn { namespace os { class SharedMemoryBlock; } }
namespace sead { class Decompressor; }

// 0x4 bytes, as far as is known
struct S_0010A42C
{
    S_0010A42C_0* unk0; // 0
};

// Where printf writes to when its text goes to memory of a limited size.
// 0x8 bytes, as far as is known
class PrintBuffer
{
public:
    const char* mPosition; // 0
    const char* mEnd; // 4
};

// 0x4 bytes, as far as is known
struct S_0010AE28_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010AE28
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010AEB0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010AEB0_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0010B2F8_20
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// A number with 64 bits of precision, which the C library uses to turn a double into decimal digits.
// 0xc bytes, as far as is known
class ExtendedFloat
{
public:
    u32 mExponent; // 0
    u32 mHigh; // 4
    u32 mLow; // 8
};

// 0x4 bytes, as far as is known
struct S_0010B954_0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010B954_
{
    s32 unk0; // 0
};

// 0x9c bytes, as far as is known
struct S_0010A7F4
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    sead::Heap unk18; // 18
    u8 unk19[0x5f];
    nn::fnd::DateTimeParameters unk78; // 78
    u8 unk84[0x8];
    s32 unk8C; // 8C
    s32 unk90; // 90
    nn::cec::MessageId unk94; // 94
};

// 0x20 bytes, as far as is known
struct S_0010B39C_4
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0x1c bytes, as far as is known
class nn::os::SharedMemoryBlock
{
public:
    ~SharedMemoryBlock(); // 001EFC60
    s32 attachAndMap(s32 handle, s32 size, bool isReadOnly); // 0010B1F4
    void initialize(s32 address, s32 size, s32 myPermission, s32 otherPermission); // 001EFB24
    nn::os::SharedMemoryBlock* destructMapped(); // 001EFACC
    s32 attachAndMap(s32 handle, s32 size, s32 otherPermission, s32 permission); // 001EFBCC
    void freeAddress(); // 001EFE18
    s32 allocateAddress(s32 size); // 001EFE28
    void attach(s32 handle, s32 size, s32 otherPermission); // 00296D68
    void finalize(); // 0023D5BC
    void finalizeMapped(); // 0023D624

    nn::os::SharedMemoryBlock* mPrev; // 0
    nn::os::SharedMemoryBlock* mNext; // 4
    s32 mAddress; // 8
    s32 mSize; // C
    bool mIsReadOnly; // 10
    u8 unk11[0x3];
    s32 mHandle; // 14
    bool mIsMapped; // 18
    u8 unk19[0x3];
};

// 0x8 bytes, as far as is known
struct S_0010A42C_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0010A470_0
{
    u8 unk0; // 0
    u8 unk1[0x3];
};

// 0xc bytes, as far as is known
struct S_0010B2F8__14
{
    u8 unk0[0x4];
    S_0010B2F8__14* unk4; // 4
    S_0010B2F8* unk8; // 8
};

// 0x28 bytes, as far as is known
struct S_0010B2F8
{
    u8 unk0[0x20];
    sead::SafeString unk20; // 20
};

// 0xc bytes, as far as is known
struct S_0010B2F8__38
{
    u8 unk0[0x4];
    S_0010B2F8__38* unk4; // 4
    sead::Decompressor* unk8; // 8
};

// Where the conversion between multibyte and wide letters stands; the game's locale has no states.
// 0x8 bytes, as far as is known
class MbState
{
public:
    u32 mState; // 0
    u32 mState2; // 4
};

// 0x34 bytes, as far as is known
class nn::os::BlockingQueue
{
public:
    ~BlockingQueue(); // 003926A8
    bool tryEnqueue(s32 data); // 00392404
    void enqueue(s32 data); // 003925E4
    bool tryJam(s32 data); // 0039254C
    void jam(s32 data); // 00392480
    void finalize(); // 0022A754
    void initialize(s32* buffer, s32 capacity); // 0010A274
    bool tryDequeue(s32* out); // 0010B954
    s32 dequeue(); // 0010B9DC
    void initialize_00392708(s32* buffer, s32 capacity); // 00392708
    bool tryDequeue_002298DC(s32* out); // 002298DC
    void enqueue_00392930(s32 data); // 00392930
    bool tryEnqueue_003927E0(s32 data); // 003927E0
    s32 dequeue_0039285C(); // 0039285C
    void finalizeLock(); // 00392A30
    void finalizeQueue(); // 002298D0

    s32* mBuffer; // 0
    nn::os::LightSemaphore mNotEmptySemaphore; // 4
    nn::os::LightSemaphore mNotFullSemaphore; // C
    nn::os::CriticalSection mLock; // 14
    s32 mCapacity; // 20
    s32 mFirst; // 24
    s32 mUsedNum; // 28
    s32 mWaitingDequeueNum; // 2C
    s32 mWaitingEnqueueNum; // 30
};

void _printf_str(PrintfState* state, const char* text, u32 length); // 0010A31C
void __aeabi_memmove4(void* destination, void* source, u32 size); // 0010A3AC
void copyWordsBackward(void* destinationEnd, void* sourceEnd, u32 size); // 0010A3D8
s32 _printf_n(PrintfState* state, s32 conversion, void** args); // 0010A42C
void _snputc(s32 letter, PrintBuffer* buffer); // 0010A470
void _printf_wstr(PrintfState* state, const char16* text, s32 length); // 0010A488
namespace nn { namespace gxlow { namespace CTR { void requestDma(u32 destination, u32 source, u32 size, bool isCacheFlushed, bool isVramOnly); } } } // 0010A8B8
namespace nn { namespace gxlow { namespace CTR { void requestMemoryFill(u32 start0, u32 end0, u32 value0, u32 control0, u32 start1, u32 end1, u32 value1, u32 control1); } } } // 0010A980
namespace nn { namespace gxlow { void requestCommandList(u32 address, u32 size, bool isCacheFlushed, bool isGasUpdated); } } // 0010AA04
namespace nn { namespace gxlow { namespace CTR { void requestTextureCopy(u32 source, u32 destination, u32 size, s32 sourceWidth, s32 sourceGap, s32 destinationWidth, s32 destinationGap, u32 flags); } } } // 0010AAC0
namespace nn { namespace gxlow { namespace CTR { void requestDisplayTransfer(u32 source, s32 sourceWidth, s32 sourceHeight, u32 destination, s32 destinationWidth, s32 destinationHeight, u32 flags); } } } // 0010AD58
namespace nn { namespace gxlow { s32 ipcReadHwRegs(s32* session, u32 address, void* data, u32 size); } } // 0010ADD4
namespace nn { namespace gxlow { s32 ipcRegisterInterruptRelayQueue(s32* session, s32 event, u32 flags, s32* sharedMemory, s32* threadIndex); } } // 0010AE28
namespace nn { namespace gxlow { s32 getAcquireRightFlag(); } } // 0010AE7C
namespace nn { namespace os { void copyThreadParameter(void** source, void** destination); } } // 0010AEB0
namespace nn { namespace os { void invokeThreadFunction(void* function, void** parameter); } } // 0010AEC0
namespace nn { namespace os { void destroyThreadParameter(); } } // 0010AECC
void func_0010AED0(); // 0010AED0
s32 __printf(PrintfState* state, va_list args); // 0010AED4
u64 __rt_udiv10(u32 dividend); // 0010B15C
s32 wcrtomb(const char* text, s32 letter, MbState* state); // 0010B188
s32 nngxGetPhysicalAddr(void* address); // 0010B2BC
namespace nn { namespace gxlow { u32 convertToPhysicalAddress(u32 address); } } // 0010B2C0
namespace sead { namespace Path { bool getExt(sead::BufferedSafeString* extension, const sead::SafeString& path); } } // 0010B39C
ExtendedFloat _btod_etento(s32 exponent, s32 rounding); // 0010B574
void _printf_fp_infnan(PrintfState* state, s32 conversion, s32 floatClass, s32 sign); // 0010B6B4
s32 _btod_d2e(s32 high, s32 low); // 0010B790
s32 _btod_ediv(ExtendedFloat* dividend, ExtendedFloat* divisor, s32 roundingMode); // 0010B7C8
namespace nn { namespace gxlow { s32 ipcTriggerCmdReqQueue(s32* session); } } // 0010B8EC
s32 __ARM_fpclassify(s32 low, s32 high); // 0010B914
namespace sead { s32 rfindIndex(const sead::SafeString& string, const sead::SafeString& token); } // 0010BAA4
void __aeabi_idiv0(); // 0010BC30
s32 _d2e_norm_op1(s32 exponent, s32 high, s32 low); // 0010BC34

extern u8* data_003F3620;
