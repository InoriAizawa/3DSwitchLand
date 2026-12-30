#pragma once

#include "System/Heap.hpp"

namespace sead { class HeapMgrDisposer; }

// 0x10 bytes, as far as is known
class sead::HeapMgrDisposer : public sead::IDisposer
{
public:
    ~HeapMgrDisposer(); // 002F1800

};
