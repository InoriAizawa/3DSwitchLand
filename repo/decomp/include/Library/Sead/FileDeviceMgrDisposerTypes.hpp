#pragma once

#include "System/Heap.hpp"

namespace sead { class FileDeviceMgrDisposer; }

// 0x10 bytes, as far as is known
class sead::FileDeviceMgrDisposer : public sead::IDisposer
{
public:
    ~FileDeviceMgrDisposer(); // 002DBD28

};
