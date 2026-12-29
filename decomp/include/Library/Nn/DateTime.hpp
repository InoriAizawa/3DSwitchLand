#pragma once

#include "Library/Nn/FrameBufferAttachment.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ExceptionBuffer;
class ExceptionGlobals;
struct S_001061BC_0;
struct S_001072F0_C;
struct S_001072F0__0;
struct S_001072F0__10;
struct S_00107404;
struct S_0010756C;
struct S_001075A0_0;
namespace nn { class Handle; }
namespace nn { namespace fnd { class DateTime; } }
namespace nn { namespace fnd { class DateTimeParameters; } }
namespace nn { namespace os { class ThreadStart; } }
namespace nngx { class DirtyFlags; }
namespace nngx { class FrameBuffer; }
namespace nngx { class FrameBufferState; }
namespace nngx { class RenderBuffer; }

// What a new thread finds at the top of its stack: the function to run and its argument.
// 0x18 bytes, as far as is known
class nn::os::ThreadStart
{
public:
    void* mDestroyArg; // 0
    void* mInvoke; // 4
    void* mFunction; // 8
    void* mArg; // C
    void* mAutoStack; // 10
    bool mUsesAutoStack; // 14
    u8 unk15[0x3];
};

// 0x4 bytes, as far as is known
struct S_00107404
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class ExceptionBuffer
{
public:
    bool mIsUsed; // 0
    u8 unk1[0x7];
};

// 0x4 bytes, as far as is known
struct S_0010756C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001072F0_C
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
class nngx::FrameBufferState
{
public:
    nngx::FrameBuffer* mFrameBuffers; // 0
    nngx::RenderBuffer* mRenderBuffers; // 4
    nngx::FrameBuffer* mBoundFrameBuffer; // 8
    nngx::RenderBuffer* mBoundRenderBuffer; // C
};

// 0xc bytes, as far as is known
struct S_001072F0__10
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001072F0__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// A date and time as milliseconds since the beginning of 2000.
// 0x8 bytes, as far as is known
class nn::fnd::DateTime
{
public:
    DateTime() : mMilliseconds(0) {}
    s32 getYear(); // 001062AC
    s32 getMonth(); // 00106308
    s32 getDay(); // 001061E8
    s32 getHour(); // 00106244
    s32 getMinute(); // 00106364
    s32 getSecond(); // 001063D4
    static void getNow(nn::fnd::DateTime* now); // 0028CF04
    static nn::fnd::DateTime* fromParameters(nn::fnd::DateTime* dateTime, s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 millisecond); // 0028A888
    static void getParameters(nn::fnd::DateTimeParameters* parameters, nn::fnd::DateTime* dateTime); // 00281AA4
    void setDate(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second, s32 millisecond); // 0010A7F4

    s64 mMilliseconds; // 0
};

// 0x38 bytes, as far as is known
struct S_001061BC_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x28 bytes, as far as is known
class nngx::FrameBuffer
{
public:
    nngx::FrameBufferAttachment mColorAttachment; // 0
    nngx::FrameBufferAttachment mDepthAttachment; // 10
    s32 mId; // 20
    nngx::FrameBuffer* mNext; // 24
};

// 0x10 bytes, as far as is known
class nngx::DirtyFlags
{
public:
    s32 mLightingFlags; // 0
    s32 mFrameBufferFlags; // 4
    s32 mVertexFlags; // 8
    s32 mRegisterFlags; // C
};

// 0xc bytes, as far as is known
struct S_001075A0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace nngx { s32 initializeFrameBufferState(nngx::FrameBufferState* state); } // 00106444
namespace nngx { s32 initializeProgramState(void* state); } // 001064E4
namespace nngx { s32 initializeContextState(void* state); } // 00106B74
namespace nngx { s32 initializeTextureState(void* state); } // 00106FB4
namespace nngx { s32 initializeBufferState(void* state); } // 00107168
namespace nngx { s32 initializeDirtyFlags(s32* dirtyFlags); } // 001071D8
namespace nngx { void onDrawDone(); } // 00107218
namespace nngx { void onUpperVBlank(); } // 00107258
namespace nngx { void onLowerVBlank(); } // 0010729C
namespace nngx { void onDisplayTransferDone(); } // 001072E4
namespace nngx { void onMemoryFill0Done(); } // 001072E8
namespace nngx { void onMemoryFill1Done(); } // 001072EC
namespace nn { namespace os { s32 runThread(nn::os::ThreadStart* start); } } // 001073B8
namespace nn { namespace svc { s32 GetThreadPriority(s32* priority, nn::Handle thread); } } // 00107404
u8* allocateExceptionBuffer(); // 0010741C
void* takeExceptionBuffer(ExceptionBuffer* buffer, u32 size); // 00107438
void returnExceptionBuffer(u8* buffer, void* exception); // 00107464
void abortProgram(s32 code); // 00107488
ExceptionGlobals* __cxa_get_globals(); // 0010748C
namespace al { const char* getLanguageName(); } // 00107504
namespace nn { namespace fs { s32 ipcInitialize(s32* session); } } // 0010756C

extern nngx::DirtyFlags* sDirtyFlags;
extern s32 sNextTextureId;
extern s32 data_00421240[];
extern s32 data_00421258[];
extern s32 data_00421270[];
