#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0028D4B8;
struct S_0028D894;
struct S_0028DC38;
namespace nn { class Handle; }
namespace nn { namespace err { class FatalErrorInfo; } }
namespace nn { namespace os { class CriticalSection; } }
namespace nn { namespace os { class LightEvent; } }

// 0x4 bytes, as far as is known
struct S_0028D894
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0028DC38
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0028D4B8
{
    s32 unk0; // 0
};

namespace nn { namespace applet { s32 receiveParameter(s32* senderId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle, s32 isNoWait); } } // 0028D4B8
namespace nn { namespace cam { void suspend(); } } // 0028D5FC
namespace nn { namespace applet { void unlockTransition(s32 transition); } } // 0028D664
namespace nn { namespace dsp { void orderToWaitForFinalize(); } } // 0028D690
namespace nn { namespace applet { void assignGraphicsRight(bool isAcquired); } } // 0028D6D8
namespace nn { namespace applet { s32 waitForParameter(s32* senderId, s32* command, void* parameter, u32 parameterSize, u32* readSize, s32* handle, s32 timeoutLow, s32 timeoutHigh); } } // 0028D748
namespace nn { namespace applet { s32 callAppletUtility(s32 utility, void* input, u32 inputSize, void* output, u32 outputSize, s32* result); } } // 0028D894
namespace nn { namespace applet { s32 sendParameter(s32 receiverId, s32 command, void* parameter, u32 parameterSize, s32 handle, s32 unused, s32 timeoutLow, s32 timeoutHigh); } } // 0028D968
namespace nn { namespace applet { bool cancelParameter(bool checksSender, s32 senderId, bool checksReceiver, s32 receiverId); } } // 0028DB58
namespace nn { namespace applet { void setDspActive(bool isActive); } } // 0028DBC8
namespace nn { namespace applet { s32 getSleepNotificationState(); } } // 0028DC18
namespace nn { namespace applet { s32 getHomeButtonState(); } } // 0028DC28
namespace nn { namespace svc { s32 ConnectToPort(nn::Handle* session, const char* portName); } } // 0028DC38
namespace nn { namespace err { void reportFatalError(nn::err::FatalErrorInfo* info); } } // 0028DCB4

extern s32 cInvalidHandle;
extern s32 sPendingAptCommand;
extern nn::os::LightEvent sAptParameterReceivedEvent;
extern s32 sAppletId;
extern s32 sAptParameterEvent;
extern s32 sAptMutex;
extern s32 sAptNotificationEvent;
extern s32 sAptThreadExitEvent;
extern s32 sNoWaitLow;
extern s32 sNoWaitHigh;
extern s32 sErrorPortSession;
extern nn::os::CriticalSection sFatalErrorLock;
