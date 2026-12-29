#pragma once

#include "System/Heap.hpp"

// 0x10 bytes, as far as is known
class PlayerConstHolderDisposer : public sead::IDisposer
{
public:
    ~PlayerConstHolderDisposer(); // 00181ED4

};

extern PlayerConstHolderDisposer* sPlayerConstHolderDisposer;
