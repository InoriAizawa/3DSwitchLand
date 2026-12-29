#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class DirectoryHandle; }
namespace sead { class FileDevice; }

// 0x34 bytes, as far as is known
class sead::DirectoryHandle : public sead::IDisposer
{
public:
    ~DirectoryHandle(); // 002DDC28

    sead::FileDevice* mDevice; // 10
    u32 mHandleBuffer[8]; // 14
};
