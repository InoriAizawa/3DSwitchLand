#pragma once

#include "System/Heap.hpp"

namespace sead { class ThreadMgrDisposer; }

// 0x10 bytes, as far as is known
class sead::ThreadMgrDisposer : public sead::IDisposer
{
public:
    ~ThreadMgrDisposer(); // 002F3584

};

extern sead::IDisposer* sThreadMgrDisposer;
