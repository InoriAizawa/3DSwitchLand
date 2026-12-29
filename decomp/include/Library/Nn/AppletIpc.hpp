#pragma once

#include "Types.hpp"

struct S_00107778;
struct S_00107D58;
struct S_00107E8C;
struct S_00107F6C;
struct S_00107F6C_;
struct S_00108088_;
struct S_00108088__;
struct S_00108088___;
struct S_001080C4_;
struct S_001080C4__;
struct S_001080C4___;
namespace nn { namespace fnd { class Date; } }
namespace nn { namespace fnd { class TimeOfDay; } }
namespace nn { namespace gxlow { class InterruptReceiver; } }

// 0x4 bytes, as far as is known
struct S_00107D58
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00107E8C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00108088_
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
class nn::fnd::Date
{
public:
    Date(s32* year, s32* month, s32* day); // 00108088

    s32 mYear; // 0
    s32 mMonth; // 4
    s32 mDay; // 8
    bool mIsValid; // C
    u8 unkD[0x3];
};

// 0x4 bytes, as far as is known
struct S_00108088__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00108088___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001080C4_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001080C4__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001080C4___
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class nn::fnd::TimeOfDay
{
public:
    TimeOfDay(s32* hour, s32* minute, s32* second); // 001080C4

    s32 mHour; // 0
    s32 mMinute; // 4
    s32 mSecond; // 8
};

// 0x4 bytes, as far as is known
struct S_00107F6C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00107F6C_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00107778
{
    S_00107778* unk0; // 0
};

namespace nn { namespace os { s32 convertSvcToLibraryPriority(s32 priority); } } // 0010766C
namespace nn { namespace dsp { void wakeUp(); } } // 0010769C
namespace nn { s32 ipcSendParameterBlock(s32* session, void* parameter); } // 00107740
void fillWords(s32* begin, s32* end, s32 value); // 00107778
namespace nn { namespace os { s64 getSystemTimeInMilliseconds(); } } // 001077B8
namespace nn { namespace gxlow { s32 initialize(); } } // 00107A24
namespace nn { namespace gxlow { void waitInterrupt(); } } // 00107ACC
namespace nn { namespace gxlow { void waitAnyInterrupt(); } } // 00107AD0
namespace nn { namespace gxlow { void writeHwRegsWithMask(u32 address, void* data, void* mask, u32 size); } } // 00107ADC
namespace nn { namespace gxlow { bool isFirstInitialized(); } } // 00107B10
namespace nn { namespace gxlow { void* setInterruptCallback(void* callback, u32 interrupt); } } // 00107B24
s32 func_00107C0C(); // 00107C0C
namespace nn { namespace gxlow { s32 ipcReleaseRight(s32* session); } } // 00107C20
namespace nn { namespace gxlow { s32 ipcRestoreVramSystemArea(s32* session); } } // 00107C48
namespace nn { namespace applet { void stopNotificationThread(); } } // 00107C70
namespace nn { namespace applet { void replySleepNotificationComplete(); } } // 00107D08
namespace nn { namespace applet { s32 ipcAppletUtility(s32 command, void* input, u32 inputSize, void* output, u32 outputSize, s32* result); } } // 00107D58
namespace nn { namespace applet { s32 ipcSendParameter(s32 senderId, s32 receiverId, s32 command, void* parameter, u32 parameterSize, s32 handle); } } // 00107DD4
namespace nn { namespace applet { s32 ipcCancelParameter(bool checksSender, s32 senderId, bool checksReceiver, s32 receiverId, bool* isCanceled); } } // 00107E2C
namespace nn { namespace applet { s32 ipcGlanceParameter(s32* senderId, s32 appletId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle); } } // 00107E8C
namespace nn { namespace applet { s32 ipcReplySleepQuery(s32 appletId, s32 reply); } } // 00107F28
namespace nn { namespace applet { s32 ipcReceiveParameter(s32* senderId, s32 appletId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle); } } // 00107F6C
namespace nn { namespace cam { s32 ipcGetSleepCamera(u8* cameras); } } // 00108008
namespace nn { namespace cam { s32 ipcGetActivatedCamera(u8* cameras); } } // 00108048

extern s8 data_003E2696;
extern s32 sCameraSession;
extern nn::gxlow::InterruptReceiver sInterruptReceiver;
