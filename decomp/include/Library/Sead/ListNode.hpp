#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0028EBA0;
namespace nn { class Handle; }

// 0x4 bytes, as far as is known
struct S_0028EBA0
{
    s32 unk0; // 0
};

namespace nn { namespace applet { s32 ipcIsRegistered(s32 appletId, u8* isRegistered); } } // 0028E98C
void abort(); // 0028E9D4
namespace nn { namespace dbg { void breakAsPanic(); } } // 0028E9D8
namespace nn { namespace os { void sleep(s32 nanosecondsLow, s32 nanosecondsHigh); } } // 0028E9E0
namespace nn { namespace applet { void sendSleepQueryReply(s32 reply); } } // 0028EAF4
namespace nn { namespace gxlow { s32 releaseRight(); } } // 0028EB4C
namespace nn { namespace applet { void sleepIfShellClosed(); } } // 0028EB74
namespace nn { namespace svc { s32 WaitSynchronizationN(s32* index, nn::Handle* handles, s32 num, bool isWaitAll, s32 timeoutLow, s32 timeoutHigh); } } // 0028EBA0
namespace nn { namespace ndm { s32 suspendDaemons(u32 daemons); } } // 0028EBC4
