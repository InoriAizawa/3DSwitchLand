#pragma once

#include "Types.hpp"
#include <stdarg.h>

struct S_00109264;
struct S_00109264_0;
struct S_001095C8;
struct S_002204F4_;

// 0xc bytes, as far as is known
struct S_00109264_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001095C8
{
    S_002204F4_* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00109264
{
    S_00109264_0* unk0; // 0
};

s32 vsnprintf(const char* buffer, u32 size, const char* format, va_list args); // 00109208
namespace nn { namespace gxlow { void readHwRegs(u32 address, void* data, u32 size); } } // 001095C8
namespace nn { namespace gxlow { s32 initializeInterruptReceiver(void* receiver); } } // 001095F4
namespace nn { namespace gxlow { s32 ipcWriteHwRegs(u32 address, void* data, u32 size); } } // 001099B0
namespace nn { namespace gxlow { s32 ipcAcquireRight(s32* session, s32 process, u32 flags); } } // 00109A1C
namespace nn { namespace gxlow { s32 ipcWriteHwRegsWithMask(s32* session, u32 address, void* data, void* mask, u32 size); } } // 00109A60
namespace nn { namespace applet { s32 ipcReplySleepNotificationComplete(s32 appletId); } } // 00109ABC
