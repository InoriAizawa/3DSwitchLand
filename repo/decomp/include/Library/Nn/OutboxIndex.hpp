#pragma once

#include "Library/Nn/MessageBoxMessages.hpp"
#include "Types.hpp"

namespace nn { namespace cec { class OutboxIndex; } }

// The outbox's messages in the order in which they go out.
// 0x320 bytes, as far as is known
class nn::cec::OutboxIndex
{
public:
    u16 mMagic; // 0
    u8 unk2[0x2];
    s32 mMessageNum; // 4
    nn::cec::MessageId mMessageIds[99]; // 8
};
