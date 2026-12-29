#pragma once

#include "Library/Nn/AppletSession.hpp"
#include "System/Heap.hpp"

namespace sead { class Mutex; }

// 0x14 bytes, as far as is known
class sead::Mutex : public sead::IDisposer
{
public:
    Mutex(); // 002F0434
    ~Mutex(); // 002F0484
    void unlock(); // 00221CF8
    void lock(); // 00222444

    nn::Handle mHandle; // 10
};
