#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_001EFD44;
namespace nn { namespace os { class AddressSpaceManager; } }
namespace nn { namespace os { class Event; } }
namespace nn { namespace os { class LightSemaphore; } }
namespace nn { namespace os { class Mutex; } }
namespace nn { namespace os { class Semaphore; } }
namespace nn { namespace os { class Thread; } }

// 0x8 bytes, as far as is known
class nn::os::Thread
{
public:
    ~Thread(); // 001EFDEC
    void join(); // 0028A754
    static void yield(); // 0028BC38

    s32 mHandle; // 0
    bool mCanFinalize; // 4
    u8 unk5[0x3];
};

// 0x8 bytes, as far as is known
class nn::os::LightSemaphore
{
public:
    void initialize(s16 count); // 0010A5C8
    s32 release(s32 num); // 0028861C
    void acquire(); // 00288568
    void acquire_001EFC8C(); // 001EFC8C
    s32 release_00205E70(s32 num); // 00205E70

    s32 mCount; // 0
    s16 mWaitingNum; // 4
    s16 mMaxCount; // 6
};

// 0xc bytes, as far as is known
struct S_001EFD44
{
    s32 unk0; // 0
    s32 mHandle; // 4
    u8 unk8; // 8
    u8 unk9[0x3];
};

// A lock of the system, by its handle.
// 0x4 bytes, as far as is known
class nn::os::Mutex
{
public:
    ~Mutex(); // 001EFD9C

    s32 mHandle; // 0
};

// An event of the system, by its handle.
// 0x4 bytes, as far as is known
class nn::os::Event
{
public:
    ~Event(); // 001EFDC4

    s32 mHandle; // 0
};

// A semaphore of the system, by its handle.
// 0x4 bytes, as far as is known
class nn::os::Semaphore
{
public:
    ~Semaphore(); // 001EFE44

    s32 mHandle; // 0
};

S_001EFD44* func_001EFD44(S_001EFD44* a0); // 001EFD44

extern u8 data_003A20F4[];
extern nn::os::AddressSpaceManager sMemoryBlockAddressSpace;
