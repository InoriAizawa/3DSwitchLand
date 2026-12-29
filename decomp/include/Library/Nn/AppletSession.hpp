#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_002915DC;
struct S_002915DC_;
struct S_002915DC__;
struct S_00291E90_;
struct S_00292150;
struct S_0029223C;
namespace nn { class Handle; }
namespace nn { namespace os { class Thread; } }
namespace nn { namespace os { class ThreadArgumentInfo; } }

// 0x4 bytes, as far as is known
struct S_00292150
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002915DC_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002915DC__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002915DC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
class nn::Handle
{
public:
    s32 mValue; // 0
};

// 0x20 bytes, as far as is known
struct S_00291E90_
{
    u8 unk0[0x20];
};

// 0xc bytes, as far as is known
struct S_0029223C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// How a thread's argument gets onto its stack, to its function and away again.
// 0x10 bytes, as far as is known
class nn::os::ThreadArgumentInfo
{
public:
    u32 mSize; // 0
    void* mCopy; // 4
    void* mDestroy; // 8
    void* mInvoke; // C
};

namespace nn { namespace applet { bool isActive(); } } // 002915CC
namespace nn { namespace applet { s32 waitForStarting(s32* senderId, void* parameter, u32 parameterSize, u32* readSize, s32* handle, s32 unused, s32 timeoutLow, s32 timeoutHigh); } } // 002915DC
namespace nn { namespace svc { s32 CreateEvent(nn::Handle* event, s32 resetType); } } // 00291968
namespace nn { namespace applet { void handleFailedResult(s32 result); } } // 00291980
namespace nn { namespace applet { s32 lockAndOpenSession(); } } // 002919CC
namespace nn { namespace applet { s32 closeSession(); } } // 00291A18
namespace nn { namespace applet { s32 openSession(); } } // 00291A68
namespace nn { namespace applet { void releaseGraphicsRight(); } } // 00291AE8
namespace nn { namespace err { void throwFatalResult(s32 result); } } // 00291B38
namespace nn { namespace applet { s32 callWithSession(void* function, s32 unused, s32 timeoutLow, s32 timeoutHigh); } } // 00291B68
namespace nn { namespace applet { s32 cancelLibraryApplet(bool isApplicationEnd, u8* wakeupState); } } // 00291CC0
namespace nn { namespace err { void handleFailedResult(s32 result); } } // 00291DFC
namespace nn { namespace os { s32 startThread(nn::os::Thread* thread, nn::os::ThreadArgumentInfo* argumentInfo, void* function, void* argument, u32 stackTop, s32 priority, s32 coreNo, bool isAutoStack); } } // 00291E90
namespace nn { namespace ndm { s32 initialize(); } } // 00291F78
namespace nn { namespace applet { s32 getAppletType(); } } // 002920F0
namespace nn { namespace applet { bool isInitialized(); } } // 00292104
namespace nn { namespace srv { s32 GetServiceHandle(nn::Handle* session, const char* name, s32 nameLength, u32 flags); } } // 00292114
u32 strlen(const char* string); // 00292150
namespace nn { namespace dbg { s32 callResultPanicHandler(s32 result, const char* file, s32 line, const char* format, ...); } } // 002921B4
void initializeExceptionGlobals(); // 002921E4
namespace nn { namespace os { void clearTlsSlots(); } } // 0029223C
