#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0028B63C;
namespace nn { class Handle; }
namespace nn { namespace os { class ThreadLocalStorage; } }

// 0x4 bytes, as far as is known
class nn::os::ThreadLocalStorage
{
public:
    ThreadLocalStorage(); // 00107604
    ~ThreadLocalStorage(); // 001EFAF8
    void* getValue(); // 0028CF44
    void setValue(void* value); // 0028B5A8

    s32 mSlot; // 0
};

// 0x4 bytes, as far as is known
struct S_0028B63C
{
    s32 unk0; // 0
};

namespace nn { namespace svc { s32 GetThreadId(u32* threadId, nn::Handle thread); } } // 0028B63C
namespace nn { namespace fnd { bool isLeapYear(s32 year); } } // 0028B654
