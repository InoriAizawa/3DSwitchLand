#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0028BBBC;
namespace nn { class Handle; }
namespace nn { namespace os { class LightEvent; } }

// 0x4 bytes, as far as is known
struct S_0028BBBC
{
    s32 unk0; // 0
};

// 0 and 1 mean signaled, -1 and -2 not; the first of both resets by itself for one waiting thread, the second stays.
// 0x4 bytes, as far as is known
class nn::os::LightEvent
{
public:
    void signal(); // 00291538
    void clearSignal(); // 002914C0
    bool tryWait(); // 0028EA5C
    s32 wait(); // 0028BB14

    s32 mState; // 0
};

namespace nn { namespace cam { s32 ipcActivate(u8 cameras); } } // 0028B930
namespace nn { namespace cam { s32 ipcSetSleepCamera(u8 cameras); } } // 0028B96C
namespace nn { namespace dsp { void sleepForApplet(); } } // 0028B9A8
namespace nn { namespace dsp { bool isComponentLoaded(); } } // 0028BA10
namespace nn { namespace gxlow { s32* getSession(); } } // 0028BA20
namespace nn { namespace gxlow { bool isInitialized(); } } // 0028BA2C
void __aeabi_memcpy(void* dst, void* src, u32 size); // 0028BA3C
s64 __aeabi_ldivmod(s32 dividendLow, s32 dividendHigh, s32 divisorLow, s32 divisorHigh); // 0028BAC4
namespace nn { namespace svc { s32 GetProcessId(u32* processId, nn::Handle process); } } // 0028BBBC
namespace nn { namespace dsp { s32 ipcLoadComponent(s32* session, s32 component, s32 size, s32 programMask, s32 dataMask, bool* outIsLoaded); } } // 0028BBD4
namespace nn { namespace svc { s32 SleepThread(s32 nanosecondsLow, s32 nanosecondsHigh); } } // 0028BC44
namespace nn { namespace err { void throwFatalError(s32 result, s32 type, u32 address); } } // 0028BC4C
namespace nn { namespace os { s32 arbitrateAddress(s32 arbiter, void* address, s32 type, s32 value); } } // 0028BC7C
