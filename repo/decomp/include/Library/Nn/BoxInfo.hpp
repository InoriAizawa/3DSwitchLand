#pragma once

#include "Types.hpp"

namespace nn { namespace cec { class BoxInfo; } }

// The head of an inbox or outbox file; the headers of its messages follow.
// 0x20 bytes, as far as is known
class nn::cec::BoxInfo
{
public:
    u16 mMagic; // 0
    u8 unk2[0x2];
    s32 mInfoSize; // 4
    s32 mBoxSizeMax; // 8
    s32 mBoxSize; // C
    s32 mMessageNumMax; // 10
    s32 mMessageNum; // 14
    s32 mBatchNumMax; // 18
    s32 mMessageSizeMax; // 1C
};
