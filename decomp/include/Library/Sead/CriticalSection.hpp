#pragma once

#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_C_003D9C74_18;
namespace sead { class CriticalSection; }

// 0x4 bytes, as far as is known
struct S_C_003D9C74_18
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
class sead::CriticalSection : public sead::IDisposer
{
public:
    CriticalSection(); // 00291238
    ~CriticalSection(); // 00222DBC
    bool tryLock(); // 00223640
    void lock(); // 0028CDAC
    void unlock(); // 0028CD1C

    nn::os::CriticalSection mLock; // 10
};
