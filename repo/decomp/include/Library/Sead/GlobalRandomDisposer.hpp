#pragma once

#include "System/Heap.hpp"

namespace sead { class GlobalRandomDisposer; }

// 0x10 bytes, as far as is known
class sead::GlobalRandomDisposer : public sead::IDisposer
{
public:
    ~GlobalRandomDisposer(); // 002DA710

};

extern sead::GlobalRandomDisposer* sGlobalRandomDisposer;
