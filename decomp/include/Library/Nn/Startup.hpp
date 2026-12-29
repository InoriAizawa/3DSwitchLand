#pragma once

#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001027D0_;
struct S_001027D0_20;
struct S_00102B34;
struct S_00103080;
struct S_00103080_;
struct S_001030D4;
struct S_001030D4_;
struct S_001031C4_;
struct S_001031C4__3C;
namespace nn { class Handle; }
namespace sead { class FileDeviceMgr; }

// 0x40 bytes, as far as is known
struct S_001027D0_20
{
    u8 unk0; // 0
    u8 unk1[0x3e];
    u8 unk3F; // 3F
};

// 0xc bytes, as far as is known
struct S_001027D0_
{
    u8 unk0[0xc];
};

// 0x4 bytes, as far as is known
struct S_00102B34
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00103080
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001030D4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001030D4_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00103080_
{
    s32 unk0; // 0
};

// 0x40 bytes, as far as is known
struct S_001031C4_
{
    u8 unk0[0x34];
    sead::ListNode unk34; // 34
    S_001031C4__3C* unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_001031C4__3C
{
    u8 unk0[0x4];
};

namespace nn { namespace os { void callFunction(void* function); } } // 001029A4
namespace nn { namespace cfg { u8 getLanguage(s32 a0, s32 a1, s32 a2, s32 a3); } } // 001029A8
void func_001029E0(); // 001029E0
namespace nn { namespace srv { void notificationThread(); } } // 001029E4
namespace nn { namespace srv { s32 ipcRegisterClient(); } } // 00102AF8
namespace nn { namespace srv { s32 ipcEnableNotification(nn::Handle* semaphore); } } // 00102B34
namespace nn { namespace gxlow { void setVramShared(); } } // 00102B70
namespace nn { namespace applet { void callCloseCallbacks(); } } // 00102B84
namespace nn { namespace applet { void clearCallbacks(); } } // 00102BBC
namespace nn { namespace applet { void notificationThread(); } } // 00102C50
namespace nn { namespace applet { void prepareToCloseApplicationThread(); } } // 00103058
namespace nn { namespace applet { void closeApplicationThread(); } } // 00103068
namespace nn { namespace applet { s32 ipcInitialize(s32 appletId, s32 attributes, nn::Handle* notificationEvent, nn::Handle* parameterEvent); } } // 00103080
namespace nn { namespace applet { s32 ipcGetLockHandle(nn::Handle* mutex, s32 attributes, s32* newAttributes, s32* powerButtonState); } } // 001030D4
namespace nn { namespace applet { s32 ipcEnable(s32 attributes); } } // 00103130

extern u8 data_003D5E8C[];
extern void* sAptMessageCallback;
extern void* sAptMessageCallbackArg;
extern void* sHomeButtonCallback;
extern void* sRequestCallback;
extern void* sMessageCommandCallback;
extern void* sDspSleepCallback;
extern void* sDspWakeUpCallback;
extern void* sShutdownCallback;
extern void* sPowerButtonCallback;
extern void* sCloseRequestCallback;
extern void* sHomeButtonCallbackArg;
extern void* sRequestCallbackArg;
extern void* sMessageCommandCallbackArg;
extern void* sDspSleepCallbackArg;
extern void* sDspWakeUpCallbackArg;
extern void* sShutdownCallbackArg;
extern void* sPowerButtonCallbackArg;
extern void* sCloseRequestCallbackArg;
extern bool sIsVramShared;
extern s32 sSrvSession;
extern sead::FileDeviceMgr* sFileDeviceMgrDisposer;
extern sead::SafeString sEmptyString;
