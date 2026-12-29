#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class LmsBinary;
struct S_0036E4A0_;
namespace al { class MessageSet; }

// 0x4 bytes, as far as is known
struct S_0036E4A0_
{
    u8 unk0[0x4];
};

// One message file.
// 0xc bytes, as far as is known
class al::MessageSet
{
public:
    bool init(void* data, sead::Heap* heap); // 002DDA24
    s32 getTextSize(s32 index); // 0036E4A0

    u8 unk0[0x4];
    LmsBinary* mBinary; // 4
    s32 mTextNum; // 8
};
