#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0023A84C;
struct S_0023AABC_0;
namespace nn { namespace fnd { class IAllocator; } }
namespace nn { namespace os { class BarrierScopedLock; } }
namespace nn { namespace os { class CriticalSection; } }
namespace nn { namespace snd { class AdpcmContext; } }

// 0x8 bytes, as far as is known
struct S_0023A84C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// A ScopedLock that also waits until all memory accesses are done, before and after: the libraries for sound and shared memory use it. The name is ours.
// 0x4 bytes, as far as is known
class nn::os::BarrierScopedLock
{
public:
    BarrierScopedLock(nn::os::CriticalSection* criticalSection); // 0023AB24
    ~BarrierScopedLock(); // 0023AABC

    nn::os::CriticalSection* mCriticalSection; // 0
};

// 0xc bytes, as far as is known
struct S_0023AABC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// Where the decoding of compressed samples stands.
// 0x6 bytes, as far as is known
class nn::snd::AdpcmContext
{
public:
    void copy(const nn::snd::AdpcmContext& other); // 0023ABA8

    u16 mPredictorScale; // 0
    s16 mPreviousSample; // 2
    s16 mSecondPreviousSample; // 4
};

namespace nn { namespace cfg { u64 getTransferableIdWithoutUniqueId(); } } // 0023AA80
namespace nn { namespace cfg { u64 getTransferableId(s32 uniqueId); } } // 0023AA88
namespace nn { namespace init { nn::fnd::IAllocator* getAllocator(); } } // 0023AAAC
namespace nn { namespace dsp { s32 convertAddressFromDsp(s32 dspAddress, s32* address); } } // 0023ABC4
namespace nn { namespace dsp { s32 readPipe(s32 pipe, s32 buffer, s32 size, u16* readSize); } } // 0023AC00
namespace nn { namespace dsp { s32 setSemaphore(u16 mask); } } // 0023AC50
namespace nn { namespace dsp { s32 writePipe(s32 pipe, s32 data, s32 size); } } // 0023AC7C
namespace nn { namespace dsp { s32 registerInterruptEvent(s32 event, s32 interrupt, s32 pipe); } } // 0023ACC0
