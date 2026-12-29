#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class FileDevice; }
namespace sead { class FileHandle; }

// An open file; its device keeps what it needs for it in mHandleBuffer.
// 0x38 bytes, as far as is known
class sead::FileHandle : public sead::IDisposer
{
public:
    ~FileHandle(); // 002D9AF0
    u32 read(u8* buffer, u32 size); // 002D9AB0

    sead::FileDevice* mDevice; // 10
    u32 mHandleBuffer[8]; // 14
    s32 mDivSize; // 34
};
