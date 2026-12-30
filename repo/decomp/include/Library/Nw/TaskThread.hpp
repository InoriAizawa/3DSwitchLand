#pragma once

#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Types.hpp"

struct S_002BE04C_10;
namespace nw { namespace snd { namespace internal { class TaskThread; } } }
namespace nw { namespace snd { namespace internal { class ThreadStack; } } }

// 0x4 bytes, as far as is known
struct S_002BE04C_10
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
class nw::snd::internal::TaskThread
{
public:
    ~TaskThread(); // 002BE34C
    bool create(s32 priority, nw::snd::internal::ThreadStack* stack); // 002BE17C
    void destroy(); // 002BE2C0
    void run(); // 002BE04C
    static nw::snd::internal::TaskThread* getInstance(); // 002521FC

    nn::os::Thread mThread; // 0
    nn::os::CriticalSection mLock; // 8
    bool mIsFinishing; // 14
    bool mIsCreated; // 15
    u8 unk16[0x2];
};
